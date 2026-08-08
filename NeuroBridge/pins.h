#pragma once
#include <Arduino.h>

namespace NeuroBridge::Pins {
constexpr uint8_t kEmgAdc = 34;
constexpr uint8_t kButtonUp = 25, kButtonDown = 26, kButtonSelect = 27;
constexpr uint8_t kI2cSda = 21, kI2cScl = 22;
constexpr uint8_t kMotorLeftPwm = 18, kMotorLeftDir = 19;
constexpr uint8_t kMotorRightPwm = 23, kMotorRightDir = 5;
constexpr uint8_t kBatteryAdc = 35, kBuzzer = 4;
constexpr uint8_t kImuAddress = 0x68;
constexpr uint8_t kUltrasonicTrig = 13, kUltrasonicFrontEcho = 14;
constexpr uint8_t kUltrasonicLeftEcho = 32, kUltrasonicRightEcho = 33;
}
