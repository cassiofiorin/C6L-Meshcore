// C6L companion UI for the 64x48 SSD1306 display.

#include "UITask.h"
#include <Arduino.h>
#include <target.h>

#define AUTO_OFF_MILLIS      30000  // 30 seconds
#define BOOT_SCREEN_MILLIS   2500   // 2.5 seconds

void UITask::begin(DisplayDriver* display, SensorManager* sensors, NodePrefs* node_prefs) {
  _display = display;
  _sensors = sensors;
  _node_prefs = node_prefs;
  _started_at = millis();
  _auto_off = millis() + AUTO_OFF_MILLIS;
  _next_refresh = 0;
  if (_display != NULL) {
    _display->turnOn();
  }
}

void UITask::renderCurrScreen() {
  char tmp[64];
  int w = _display->width();

  if (millis() < _started_at + BOOT_SCREEN_MILLIS) {
    _display->setColor(UIColor::primary_txt);
    _display->setTextSize(1);
    _display->drawTextCentered(w / 2, 4, "MeshCore");
    _display->drawTextCentered(w / 2, 18, "Companion");
    _display->drawTextCentered(w / 2, 32, "v1.18.0");
    return;
  }

  _display->setTextSize(1);
  _display->setColor(UIColor::primary_txt);

  // Line 1: node name
  _display->drawTextEllipsized(0, 0, w, _node_prefs->node_name);

  // Line 2: frequency + SF
  snprintf(tmp, sizeof(tmp), "%.3f SF%d", _node_prefs->freq, _node_prefs->sf);
  _display->setCursor(0, 10);
  _display->print(tmp);

  // Line 3: BW + CR
  snprintf(tmp, sizeof(tmp), "BW%.1f CR%d", _node_prefs->bw, _node_prefs->cr);
  _display->setCursor(0, 20);
  _display->print(tmp);

  // Line 4: transport + battery
  const char* link = hasConnection() ? (isBluetoothEnabled() ? "BLE" : "USB") : "----";
  snprintf(tmp, sizeof(tmp), "%s %.2fV", link, getBattMilliVolts() / 1000.0f);
  _display->setCursor(0, 30);
  _display->print(tmp);

  // Line 5: alert or message count
  if (_alert[0] != 0 && millis() < _alert_expiry) {
    _display->drawTextEllipsized(0, 40, w, _alert);
  } else {
    snprintf(tmp, sizeof(tmp), "Msg: %d", _msgcount);
    _display->setCursor(0, 40);
    _display->print(tmp);
  }
}

void UITask::onMessageRecv(mesh::Packet *pkt, const ContactInfo &from, uint8_t txt_type, uint32_t sender_timestamp, const char* text) {
  _msgcount++;
  snprintf(_alert, sizeof(_alert), "%.20s", from.name);
  _alert_expiry = millis() + 4000;
  if (_display != NULL) {
    _display->turnOn();
  }
  _auto_off = millis() + AUTO_OFF_MILLIS;
}

void UITask::onChannelMessageRecv(mesh::Packet *pkt, ChannelDetails& channel_details, const char* text) {
  _msgcount++;
  snprintf(_alert, sizeof(_alert), "#%s", channel_details.name);
  _alert_expiry = millis() + 4000;
  if (_display != NULL) {
    _display->turnOn();
  }
  _auto_off = millis() + AUTO_OFF_MILLIS;
}

void UITask::onQueueSizeChanged(int offline_queue_size) {
  _msgcount = offline_queue_size;
}

void UITask::notify(UIEventType t) {
  _auto_off = millis() + AUTO_OFF_MILLIS;
}

void UITask::loop() {
  if (_display == NULL || _node_prefs == NULL) return;

  // C6L button is on the I2C expander (PI4IO P0)
  static unsigned long next_btn_check = 0;
  if (millis() >= next_btn_check) {
    if (board.isButtonPressed()) {
      if (!_display->isOn()) {
        _display->turnOn();
      }
      _auto_off = millis() + AUTO_OFF_MILLIS;
    }
    next_btn_check = millis() + 200;
  }

  if (_display->isOn()) {
    if (millis() >= _next_refresh) {
      _display->startFrame();
      renderCurrScreen();
      _display->endFrame();
      _next_refresh = millis() + 250;
    }
    if (millis() > _auto_off) {
      _display->turnOff();
    }
  }
}
