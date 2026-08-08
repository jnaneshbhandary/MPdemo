#include "battery.h"
#include "../pins.h"
namespace NeuroBridge { bool Battery::begin(){pinMode(Pins::kBatteryAdc,INPUT);return true;} void Battery::update(SensorSnapshot&s){float adc=analogRead(Pins::kBatteryAdc);s.batteryVolts=adc*3.3f/4095.0f*8.0f;s.batteryPercent=constrain((s.batteryVolts-18.0f)/6.0f*100.0f,0,100);s.batteryOk=true;} }
