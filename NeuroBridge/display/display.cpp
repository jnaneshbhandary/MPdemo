#include "display.h"
#include "../pins.h"
#include <Wire.h>
#include <U8g2lib.h>

namespace NeuroBridge {
  // SSH1106 128x64 OLED display
  static U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE, /* clock=*/ Pins::kI2cScl, /* data=*/ Pins::kI2cSda);
  
  bool Display::begin() {
    u8g2.begin();
    u8g2.setFont(u8g2_font_6x10_tf);
    u8g2.setDrawColor(1);
    clear();
    return true;
  }
  
  void Display::splash(uint8_t p) {
    clear();
    u8g2.setFont(u8g2_font_unifont_t_chinese2);
    u8g2.drawStr(18, 18, "NEURO");
    u8g2.drawStr(18, 36, "BRIDGE");
    u8g2.setFont(u8g2_font_6x10_tf);
    u8g2.drawBox(8, 50, 112, 8);
    u8g2.setDrawColor(0);
    u8g2.drawBox(10, 52, 112, 4);
    u8g2.setDrawColor(1);
    u8g2.drawBox(10, 52, constrain(p * 112 / 100, 0, 112), 4);
    u8g2.sendBuffer();
  }
  
  void Display::clear() {
    u8g2.clearBuffer();
  }
  
  void Display::line(uint8_t y, const String& s) {
    u8g2.drawStr(0, (y + 1) * 8, s.c_str());
  }
  
  void Display::render(const RuntimeState& s) {
    clear();
    if (screen_) screen_->render(*this, s);
    u8g2.sendBuffer();
  }
  
  void Display::setScreen(Screen* x) {
    screen_ = x;
  }
}
