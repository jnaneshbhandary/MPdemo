#pragma once
#include <Arduino.h>
#include "../config.h"
namespace NeuroBridge { class MotorDriver { public: bool begin(); void apply(const MotorCommand&); void stop(); bool healthy()const{return healthy_;} private: bool healthy_=false; }; }
