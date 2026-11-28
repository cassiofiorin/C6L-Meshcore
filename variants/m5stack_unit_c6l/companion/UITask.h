#pragma once

#include <MeshCore.h>
#include <helpers/ui/DisplayDriver.h>
#include <helpers/SensorManager.h>
#include <helpers/MultiSerialInterface.h>
#include <Arduino.h>

#include "AbstractUITask.h"
#include "NodePrefs.h"

// Minimal companion UI for the 64x48 SSD1306 (M5Stack Unit C6L).
class UITask : public AbstractUITask {
  DisplayDriver* _display;
  SensorManager* _sensors;
  NodePrefs* _node_prefs;
  unsigned long _next_refresh, _auto_off, _started_at, _alert_expiry;
  int _msgcount;
  char _alert[64];

  void renderCurrScreen();

public:
  UITask(mesh::MainBoard* board, MultiSerialInterface* serial) : AbstractUITask(board, serial) {
    _display = NULL;
    _sensors = NULL;
    _node_prefs = NULL;
    _next_refresh = _auto_off = _started_at = _alert_expiry = 0;
    _msgcount = 0;
    _alert[0] = 0;
  }

  void begin(DisplayDriver* display, SensorManager* sensors, NodePrefs* node_prefs);

  // MyMesh::Listener
  void onMessageRecv(mesh::Packet *pkt, const ContactInfo &from, uint8_t txt_type, uint32_t sender_timestamp, const char* text) override;
  void onChannelMessageRecv(mesh::Packet *pkt, ChannelDetails& channel_details, const char* text) override;
  void onQueueSizeChanged(int offline_queue_size) override;

  // from AbstractUITask
  void notify(UIEventType t = UIEventType::none) override;
  void loop() override;
};
