#pragma once
#include <proxies/hwui/Layout.h>

class Label;

class SoledSetupLayout : public Layout
{
 public:
  enum class SetupEntries {
    RESET_WIFI_PASSWORD = 0,
    EXIT = 1,
    LENGTH
  };

  SoledSetupLayout();
  bool onButton(Buttons i, bool down, ::ButtonModifiers modifiers) override;

 private:
  static const Glib::ustring& entryToText(SetupEntries);
  void step(int incDec);
  void commit();
  void updateLabels();

  SetupEntries m_currentEntry = SetupEntries::RESET_WIFI_PASSWORD;
  Label* m_actionLabel;
  Label* m_selectionLabel;
  static void resetWifiPassword();
  static void exitThisSetup();
};
