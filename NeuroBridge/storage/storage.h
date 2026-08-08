#pragma once
#include <Arduino.h>
#include <Preferences.h>
namespace NeuroBridge { struct Settings { uint8_t brightness=70, motorSpeed=65, sensitivity=1; uint16_t obstacleCm=40; bool buzzer=true; }; struct CalibrationData { float offset=2048, gain=1, baseline=0, noise=10; bool valid=false; }; class Storage { public: bool begin(); Settings loadSettings(); CalibrationData loadCalibration(); bool saveSettings(const Settings&); bool saveCalibration(const CalibrationData&); void resetCalibration(); void factoryReset(); private: Preferences prefs_; }; }
