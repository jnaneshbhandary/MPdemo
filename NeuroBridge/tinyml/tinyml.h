#pragma once
#include <Arduino.h>
#include "../config.h"
namespace NeuroBridge { class TinyMl { public: bool begin(); InferenceResult infer(const float* samples,size_t count); bool modelLoaded()const{return modelLoaded_;} private: bool modelLoaded_=false; }; }
