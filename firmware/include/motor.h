#pragma once

#include <Arduino.h>
#include <ESP32Servo.h>
#include <esp_arduino_version.h>

#include "config.h"

extern Servo steering;
extern String lastCommand; 
extern uint32_t lastPacketMs;
extern bool motorsEnabled;
extern bool lastWasUdp;

void motorPwmInit();
void stopMotors();
void applyCommand(const String &cmd);
void applyLine(const String &raw);