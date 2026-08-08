#pragma once
#include "../display/display.h"
#include "../buttons/buttons.h"
namespace NeuroBridge { class Diagnostics : public Screen { public: void begin(Display&,RuntimeState&); void input(const ButtonEvent&,RuntimeState&); void render(Display&,const RuntimeState&) override; private: uint8_t page_=0; }; }
