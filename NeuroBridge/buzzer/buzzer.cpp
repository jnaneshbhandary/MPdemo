#include "buzzer.h"
#include "../pins.h"
namespace NeuroBridge { bool Buzzer::begin(){pinMode(Pins::kBuzzer,OUTPUT);digitalWrite(Pins::kBuzzer,LOW);return true;} void Buzzer::beep(uint16_t ms){digitalWrite(Pins::kBuzzer,HIGH);offAt_=millis()+ms;} void Buzzer::update(){if(offAt_&&millis()>=offAt_){digitalWrite(Pins::kBuzzer,LOW);offAt_=0;}} }
