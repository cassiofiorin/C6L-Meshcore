// C6L-specific repeater UITask for the 64x48 SSD1306 display.
//
// The generic UI in helpers/ui/server/ draws three prefixed lines
// ("FREQ: ... SF8", "BW: ... CR: ...") and leaves the bottom 14 px of the
// 48 px panel unused, which drops the supply state and the build stamp.
// This variant keeps the tighter five-line layout and reuses the shared,
// unit-tested marquee arithmetic from helpers/ui/Marquee.
#pragma once

#include <helpers/ui/BaseUITask.h>
#include <helpers/CommonCLI.h>

class UITask : public BaseUITask {
  unsigned long _next_read;
  unsigned long _started_at;
  NodePrefs* _node_prefs;
  char _version_info[32];

  void drawScrollLine(int x, int y, int avail, const char* text, unsigned long elapsed);

protected:
  long renderCurrScreen() override;

public:
  UITask(mesh::MainBoard* board, DisplayDriver* display)
      : BaseUITask(board, display), _next_read(0), _started_at(0), _node_prefs(nullptr) {
    _version_info[0] = '\0';
  }

  void begin(NodePrefs* node_prefs, const char* build_date, const char* firmware_version, const char* role_lbl);

  void loop() override;
};
