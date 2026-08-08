#pragma once
#include <Arduino.h>
namespace NeuroBridge { enum class Button:uint8_t{Up,Down,Select}; struct ButtonEvent{Button button;bool pressed;bool held;}; class Buttons { public: bool begin(); bool poll(ButtonEvent&); private: struct State{uint8_t pin;bool down;bool heldSent;uint32_t at;}; State states_[3]; }; }
