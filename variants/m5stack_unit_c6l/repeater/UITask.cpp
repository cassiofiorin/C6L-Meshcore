#include "UITask.h"
#include <Arduino.h>
#include <helpers/CommonCLI.h>
#include <helpers/ui/Marquee.h>
#include <target.h>

#define AUTO_OFF_MILLIS      20000  // 20 seconds
#define BOOT_SCREEN_MILLIS   3000   // 3 seconds
#define REFRESH_MILLIS       80     // frame interval while the screen is on
#define BTN_POLL_MILLIS      200    // button is on the I2C expander, no IRQ

void UITask::begin(NodePrefs* node_prefs, const char* build_date, const char* firmware_version, const char* role_lbl) {
  (void)role_lbl;   // this file is the repeater layout only
  _auto_off = millis() + AUTO_OFF_MILLIS;
  _started_at = millis();
  _node_prefs = node_prefs;
  _display->turnOn();

  // strip off dash and commit hash by changing dash to null terminator
  // e.g: v1.2.3-abcdef -> v1.2.3
  char version[16];
  strncpy(version, firmware_version, sizeof(version) - 1);
  version[sizeof(version) - 1] = '\0';
  char* dash = strchr(version, '-');
  if (dash) *dash = '\0';

  // v1.2.3 (1 Jan 2025)
  snprintf(_version_info, sizeof(_version_info), "%s (%s)", version, build_date);
}

// Draw a single line at (x,y); if it is wider than `avail` it scrolls.
// `elapsed` is shared by all lines so the marquees move together.
void UITask::drawScrollLine(int x, int y, int avail, const char* text, unsigned long elapsed) {
  const int tw = _display->getTextWidth(text);
  const int off = ui::marqueeOffset(tw, avail, elapsed);
  _display->setCursor(x - off, y);
  _display->print(text);
}

long UITask::renderCurrScreen() {
  char tmp[80];
  const int w = _display->width();

  if (millis() < _started_at + BOOT_SCREEN_MILLIS) {  // boot screen
    _display->setColor(UIColor::primary_txt);
    _display->setTextSize(1);
    _display->drawTextCentered(w / 2, 4, "MeshCore");

    char short_ver[16];
    strncpy(short_ver, _version_info, sizeof(short_ver) - 1);
    short_ver[sizeof(short_ver) - 1] = '\0';
    char* paren = strchr(short_ver, ' ');
    if (paren) *paren = '\0';
    _display->drawTextCentered(w / 2, 18, short_ver);
    _display->drawTextCentered(w / 2, 32, "Repeater");
    return REFRESH_MILLIS;
  }

  _display->setTextSize(1);
  _display->setColor(UIColor::primary_txt);

  const unsigned long elapsed = millis() - _started_at;

  // Line 1: node name (y=0) - usually too long, scrolls
  drawScrollLine(0, 0, w, _node_prefs->node_name, elapsed);

  // Line 2: frequency (y=10), e.g. "923.125"
  snprintf(tmp, sizeof(tmp), "%.3f", _node_prefs->freq);
  drawScrollLine(0, 10, w, tmp, elapsed);

  // Line 3: SF and BW (y=20), e.g. "SF8 BW62.5"
  snprintf(tmp, sizeof(tmp), "SF%d BW%.1f", _node_prefs->sf, _node_prefs->bw);
  drawScrollLine(0, 20, w, tmp, elapsed);

  // Line 4: CR and battery (y=30), e.g. "CR8 3.9V" (no ADC on this unit -> "USB")
  const uint16_t mv = _board->getBattMilliVolts();
  if (mv > 0) {
    snprintf(tmp, sizeof(tmp), "CR%d %.1fV", _node_prefs->cr, mv / 1000.0f);
  } else {
    snprintf(tmp, sizeof(tmp), "CR%d USB", _node_prefs->cr);
  }
  drawScrollLine(0, 30, w, tmp, elapsed);

  // Line 5: firmware version + build date (y=40) - scrolls
  drawScrollLine(0, 40, w, _version_info, elapsed);

  return REFRESH_MILLIS;
}

void UITask::loop() {
  // C6L button is on the I2C expander (PI4IO P0), not a GPIO pin
  if (millis() >= _next_read) {
    if (_board->isButtonPressed()) {
      if (!_display->isOn()) {
        _display->turnOn();
        _started_at = millis();   // restart the marquee from the beginning
      }
      _auto_off = millis() + AUTO_OFF_MILLIS;
    }
    _next_read = millis() + BTN_POLL_MILLIS;
  }

  BaseUITask::loop();
}
