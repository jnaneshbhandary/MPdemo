#pragma once
#include <Arduino.h>
#include "../config.h"
namespace NeuroBridge { class Screen { public: virtual ~Screen()=default; virtual void render(class Display&,const RuntimeState&)=0; }; class Display { public: bool begin(); void splash(uint8_t); void clear(); void line(uint8_t,const String&); void render(const RuntimeState&); void setScreen(Screen*); private: Screen* screen_=nullptr; }; }
