#include "Arduino.h"
#include "udp_client.h"
#include "softap.h"

#include "motor.h"
#include "config.h"

char packet[64];
String serialBuf;
bool lastWasUdp = false;

void setup(void)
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

    softap_init();          // Init Wifi Access Point
    udp_client_init();      // Init UDP client
}

void loop(void)
{
    while (Serial.available()) {
        char c = Serial.read();
        if (c == '\n' || c == '\r') {
        if (serialBuf.length()) {
            lastWasUdp = false;
            applyLine(serialBuf);
            serialBuf = "";
        }
        } else if (serialBuf.length() < 48) {
            serialBuf += c;
        }
    } 
    delay(1);
}
