#pragma once
#include <Arduino.h>
#include "../config.h"
namespace NeuroBridge { class Imu { public: bool begin(); bool update(SensorSnapshot&); bool healthy()const{return healthy_;} private: bool healthy_=false; }; }
