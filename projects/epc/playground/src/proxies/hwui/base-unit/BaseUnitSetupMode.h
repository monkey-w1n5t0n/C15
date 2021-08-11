#pragma once
#include <proxies/hwui/UsageMode.h>

class BaseUnitSetupMode : public UsageMode
{
 public:
  using UsageMode::UsageMode;
  void setup() override;
  bool onButtonPressed(Buttons buttonID, ButtonModifiers modifiers, bool state) override;
  ~BaseUnitSetupMode() override;
};
