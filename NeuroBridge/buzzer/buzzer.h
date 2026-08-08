#pragma once
#include <Arduino.h>
namespace NeuroBridge { class Buzzer { public: bool begin(); void beep(uint16_t=80); void update(); private: uint32_t offAt_=0; }; }
