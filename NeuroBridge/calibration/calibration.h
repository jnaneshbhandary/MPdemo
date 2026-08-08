#pragma once
#include "../display/display.h"
#include "../storage/storage.h"
#include "../buttons/buttons.h"
namespace NeuroBridge { class Calibration : public Screen { public: void begin(Display&,Storage&,RuntimeState&); void input(const ButtonEvent&,RuntimeState&); void render(Display&,const RuntimeState&) override; bool active()const{return active_;} private: bool active_=false; uint8_t step_=0; uint32_t started_=0; Storage*storage_=nullptr; CalibrationData data_; }; }
