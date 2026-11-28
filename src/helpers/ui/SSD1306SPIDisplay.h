#pragma once

#include "DisplayDriver.h"
#include <SPI.h>
#include <Adafruit_GFX.h>
#define SSD1306_NO_SPLASH
#include <Adafruit_SSD1306.h>

// SSD1306 over a SPI bus that is shared with another device (the SX1262 on the
// M5Stack Unit C6L). The display must NOT call spi.begin() - whoever owns the
// bus does. Init is therefore deferred until the first use after the bus is up:
// pass a pointer to a flag the owner sets, and lazyInit() waits for it.
class SSD1306SPIDisplay : public DisplayDriver {
  Adafruit_SSD1306 display;
  const bool* _busReady;
  bool _isOn;
  bool _initialized;
  uint8_t _color;

  bool lazyInit();

public:
  SSD1306SPIDisplay(SPIClass* spi, int16_t w, int16_t h, int8_t dc, int8_t rst, int8_t cs,
                    const bool* busReady = nullptr)
    : DisplayDriver(w, h), display(w, h, spi, dc, rst, cs), _busReady(busReady) {
    _isOn = false; _initialized = false;
  }

  bool begin();

  bool isOn() override { return _isOn; }
  void turnOn() override;
  void turnOff() override;
  void clear() override;
  void startFrame(ColorVal bkg = UIColor::window_bkg) override;
  void setTextSize(int sz) override;
  void setColor(ColorVal c) override;
  void setCursor(int x, int y) override;
  void print(const char* str) override;
  void fillRect(int x, int y, int w, int h) override;
  void drawRect(int x, int y, int w, int h) override;
  void drawXbm(int x, int y, const uint8_t* bits, int w, int h) override;
  uint16_t getTextWidth(const char* str) override;
  void endFrame() override;
};
