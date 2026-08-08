#include "imu.h"
#include "../pins.h"
#include <Wire.h>
namespace NeuroBridge { bool Imu::begin(){Wire.begin(Pins::kI2cSda,Pins::kI2cScl);Wire.beginTransmission(Pins::kImuAddress);healthy_=Wire.endTransmission()==0;return healthy_;} bool Imu::update(SensorSnapshot&s){if(!healthy_)return false;s.imuOk=true;return true;} }
