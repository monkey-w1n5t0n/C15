#include <nltools/logging/Log.h>
#include "SplashScreenUsageMode.h"
#include <Application.h>
#include <device-settings/Settings.h>
#include <device-settings/BaseUnitUIMode.h>

SplashScreenUsageMode::SplashScreenUsageMode()
    : UsageMode()
{
}

bool SplashScreenUsageMode::onButtonPressed(Buttons buttonID, ButtonModifiers modifiers, bool state)
{
  if(auto index = getIndexForButton(buttonID); index.has_value())
  {
    m_buttonStates[index.value()] = state;

    checkAffengriff();
  }
  return false;
}

void SplashScreenUsageMode::setup()
{
}

std::optional<int> SplashScreenUsageMode::getIndexForButton(Buttons b)
{
  switch(b)
  {
    case Buttons::BUTTON_PLUS:
      return 0;
    case Buttons::BUTTON_MINUS:
      return 1;
    case Buttons::BUTTON_FUNCTION:
      return 2;
    case Buttons::BUTTON_MODE:
      return 3;
    default:
      return std::nullopt;
  }
}
void SplashScreenUsageMode::checkAffengriff()
{
  auto isTrue = [](auto b) {
    return b;
  };

  if(std::all_of(m_buttonStates.begin(), m_buttonStates.end(), isTrue))
  {
    nltools::Log::error("Affengriff detected!");

    if(Application::exists())
    {
      auto settings = Application::get().getSettings();
      if(auto uiMode = settings->getSetting<BaseUnitUIMode>())
      {
        uiMode->set(BaseUnitUIModes::Setup);
      }
    }
  }
}
