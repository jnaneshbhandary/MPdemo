#pragma once
#include "../config.h"
namespace NeuroBridge { struct SafetyStatus { bool emergency=false, obstacle=false, lowBattery=false, sensorFailure=false, emgLoss=false, timeout=false; }; class Safety { public: void begin(float obstacleCm); SafetyStatus evaluate(const RuntimeState&); private: float obstacleCm_=40; uint32_t lastGoodEmg_=0, started_=0; }; }
