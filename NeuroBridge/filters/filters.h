#pragma once
#include <Arduino.h>
namespace NeuroBridge { class EmgFilter { public: float update(float sample); void reset(); private: float dc_=0, envelope_=0; }; }
