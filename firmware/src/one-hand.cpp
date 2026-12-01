#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <ESP32Servo.h>
#include <esp_arduino_version.h>

#include "config.h"

WiFiUDP udp;
Servo steering;

char packet[64];
String serialBuf;

uint32_t lastPacketMs = 0;
bool motorsEnabled = false;
bool lastWasUdp = false;

static int clampServo(int angle)
{
    if (angle < SERVO_MIN) return SERVO_MIN;
    if (angle > SERVO_MAX) return SERVO_MAX;
    return angle;
}

static void motorPwmWrite(int enPin, int duty)
{
#if defined(ESP_ARDUINO_VERSION) && \
    ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3,0,0)

    ledcWrite(enPin, (uint32_t)duty);

#else

    const int ch =
        (enPin == PIN_ENA)
            ? MOTOR_PWM_CH_A
            : MOTOR_PWM_CH_B;

    ledcWrite(ch, (uint32_t)duty);

#endif
}

static void motorPwmInit()
{
#if defined(ESP_ARDUINO_VERSION) && \
    ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3,0,0)

    ledcAttach(PIN_ENA,
               MOTOR_PWM_FREQ_HZ,
               MOTOR_PWM_RES_BITS);

    ledcAttach(PIN_ENB,
               MOTOR_PWM_FREQ_HZ,
               MOTOR_PWM_RES_BITS);

#else

    ledcSetup(
        MOTOR_PWM_CH_A,
        MOTOR_PWM_FREQ_HZ,
        MOTOR_PWM_RES_BITS);

    ledcAttachPin(
        PIN_ENA,
        MOTOR_PWM_CH_A);

    ledcSetup(
        MOTOR_PWM_CH_B,
        MOTOR_PWM_FREQ_HZ,
        MOTOR_PWM_RES_BITS);

    ledcAttachPin(
        PIN_ENB,
        MOTOR_PWM_CH_B);

#endif

    motorPwmWrite(PIN_ENA, 0);
    motorPwmWrite(PIN_ENB, 0);
}

static void setMotor(int inA, int inB, int en, int pwm, bool forward)
{
    pwm = constrain(pwm, 0, PWM_MAX);

    if (pwm == 0)
    {
        digitalWrite(inA, LOW);
        digitalWrite(inB, LOW);
        motorPwmWrite(en, 0);
        return;
    }

    digitalWrite(
        inA,
        forward ? HIGH : LOW);

    digitalWrite(
        inB,
        forward ? LOW : HIGH);

    motorPwmWrite(en, pwm);
}

static void stopMotors()
{
    setMotor(
        PIN_IN1,
        PIN_IN2,
        PIN_ENA,
        0,
        true);

    setMotor(
        PIN_IN3,
        PIN_IN4,
        PIN_ENB,
        0,
        true);

    steering.write(SERVO_CENTER);

    motorsEnabled = false;
}

static void applyDrive(
    int speed,
    int angle)
{
    speed = constrain(
        speed,
        -PWM_MAX,
        PWM_MAX);

    angle = clampServo(angle);

    steering.write(angle);

    bool forward =
        speed >= 0;

    int pwm =
        abs(speed);

    setMotor(
        PIN_IN1,
        PIN_IN2,
        PIN_ENA,
        pwm,
        forward);

    setMotor(
        PIN_IN3,
        PIN_IN4,
        PIN_ENB,
        pwm,
        forward);

    motorsEnabled = (pwm > 0);

    lastPacketMs = millis();
}

static bool handleCommand(String cmd)
{
    cmd.trim();

    if (cmd.length() == 0)
        return true;

    if (cmd.startsWith("STOP"))
    {
        stopMotors();
        Serial.println("STOP");
        lastPacketMs = millis();
        return true;
    }

    if (cmd.startsWith("SERVO"))
    {
        int p = cmd.indexOf(' ');

        int angle =
            (p > 0)
                ? cmd.substring(p + 1).toInt()
                : SERVO_CENTER;

        angle = clampServo(angle);
        steering.write(angle);
        lastPacketMs = millis();
        Serial.printf("SERVO %d\n", angle);
        return true;
    }

    if (cmd.startsWith("DRIVE"))
    {
        int p1 = cmd.indexOf(' ');
        int p2 = cmd.indexOf(' ', p1 + 1);

        if (p1 > 0 && p2 > p1)
        {
            int speed = cmd.substring(p1 + 1, p2).toInt();
            int angle = cmd.substring(p2 + 1).toInt();

            applyDrive(speed, angle);
            Serial.printf("DRIVE speed=%d angle=%d\n", speed, angle);
            return true;
        }
    }

    return false;
}

void setup()
{
    Serial.begin(SERIAL_BAUD);

    pinMode(PIN_IN1, OUTPUT);
    pinMode(PIN_IN2, OUTPUT);
    pinMode(PIN_IN3, OUTPUT);
    pinMode(PIN_IN4, OUTPUT);
    motorPwmInit();

    steering.setPeriodHertz(50);
    steering.attach(PIN_SERVO, 500, 2500);

    stopMotors();

    WiFi.mode(WIFI_AP);
    WiFi.softAP(WIFI_SSID, WIFI_PASSWORD, 1, 0, 1);
    udp.begin(UDP_PORT);

    lastPacketMs = millis();

    Serial.print("SoftAP ");
    Serial.print(WIFI_SSID);
    Serial.print(" IP ");
    Serial.println(WiFi.softAPIP());
    Serial.printf("UDP %d\n", UDP_PORT);
}

void loop()
{
    int n = udp.parsePacket();

    if (n > 0)
    {
        int len =
            udp.read(packet, sizeof(packet) - 1);

        if (len > 0)
        {
            packet[len] = 0;
            lastWasUdp = true;
            handleCommand(String(packet));
        }
    }

    while (Serial.available())
    {
        char c = Serial.read();

        if (c == '\n' || c == '\r')
        {
            if (serialBuf.length())
            {
                lastWasUdp = false;
                handleCommand(serialBuf);
                serialBuf = "";
            }
        }
        else if (serialBuf.length() < 60)
        {
            serialBuf += c;
        }
    }

    if (lastWasUdp && WiFi.softAPgetStationNum() == 0 && motorsEnabled)
    {
        stopMotors();
        Serial.println("WIFI DROP STOP");
        lastWasUdp = false;
    }

    if (millis() - lastPacketMs >= COMMAND_TIMEOUT_MS)
    {
        if (motorsEnabled)
        {
            stopMotors();
            Serial.println("TIMEOUT STOP");
        }
    }
}