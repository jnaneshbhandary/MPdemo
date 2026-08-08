#pragma once
#include <Arduino.h>
#include "../config.h"
namespace NeuroBridge { class Battery { public: bool begin(); void update(SensorSnapshot&); }; }
