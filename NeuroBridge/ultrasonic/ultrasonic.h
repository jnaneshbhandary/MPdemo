#pragma once
#include <Arduino.h>
#include "../config.h"
namespace NeuroBridge { class Ultrasonic { public: bool begin(); bool update(SensorSnapshot&); }; }
