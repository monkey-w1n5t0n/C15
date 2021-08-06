#pragma once
#include <proxies/hwui/UsageMode.h>

class SplashScreenUsageMode : public UsageMode
{
 public:
  SplashScreenUsageMode();
  void setup() override;
  bool onButtonPressed(Buttons buttonID, ButtonModifiers modifiers, bool state) override;

 private:
  static std::optional<int> getIndexForButton(Buttons b);
  std::array<bool, 4> m_buttonStates;
  void checkAffengriff();
};