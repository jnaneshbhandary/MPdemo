#pragma once
#include "../display/display.h"
#include "../buttons/buttons.h"
#include "../storage/storage.h"
namespace NeuroBridge { class Menu : public Screen { public: void begin(Display&,RuntimeState&); void input(const ButtonEvent&,RuntimeState&); void render(Display&,const RuntimeState&) override; private: uint8_t selected_=0; static constexpr uint8_t kCount=7; const char* items_[kCount]={"Start Control","Manual Control","Calibration","Diagnostics","Settings","Developer","About"}; }; }
