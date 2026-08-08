#pragma once
#include <Arduino.h>
#include "../config.h"
#include "../filters/filters.h"
namespace NeuroBridge { class Emg { public: bool begin(); void setCalibration(float offset,float gain); EmgSample sample(); float envelope()const{return lastEnvelope_;} int16_t raw()const{return lastRaw_;} private: EmgFilter filter_; int16_t lastRaw_=0; float offset_=2048,gain_=1,lastEnvelope_=0; }; }
