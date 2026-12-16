#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <ESP32Servo.h>
#include <esp_arduino_version.h>

#include "config.h"
#include "motor.h"

WiFiUDP udp;
char packet[64];
String serialBuf;
bool lastWasUdp = false;

void setup() {
  Serial.begin(SERIAL_BAUD);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_IN3, OUTPUT);
  pinMode(PIN_IN4, OUTPUT);
  motorPwmInit();
  steering.setPeriodHertz(50);
  steering.attach(PIN_SERVO, 500, 2500);
  stopMotors();
  lastPacketMs = millis();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);
  udp.begin(UDP_PORT);
  Serial.print("SoftAP ");
  Serial.print(WIFI_SSID);
  Serial.print(" ");
  Serial.println(WiFi.softAPIP());
  Serial.println("UDP 8888  serial 115200  default STOP");
}

void loop() {
  int n = udp.parsePacket();
  if (n > 0) {
    int len = udp.read(packet, sizeof(packet) - 1);
    if (len > 0) {
      packet[len] = 0;
      lastWasUdp = true;
      applyLine(String(packet));
    }
  }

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

  if (lastWasUdp && WiFi.softAPgetStationNum() == 0 && motorsEnabled) {
    stopMotors();
    lastCommand = "STOP";
    lastWasUdp = false;
    Serial.println("WIFI DROP STOP");
  }

  if (millis() - lastPacketMs >= COMMAND_TIMEOUT_MS && lastCommand != "STOP") {
    applyCommand("STOP");
    Serial.println("TIMEOUT STOP");
  }
}
