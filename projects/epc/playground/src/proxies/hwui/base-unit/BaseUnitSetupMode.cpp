#include "BaseUnitSetupMode.h"
#include <Application.h>
#include <proxies/hwui/HWUI.h>
#include <proxies/hwui/base-unit/BaseUnit.h>
#include <proxies/hwui/base-unit/soled/SOLED.h>
#include <proxies/hwui/base-unit/soled/SoledSetupLayout.h>

static SoledSetupLayout* sLayout;

BaseUnitSetupMode::~BaseUnitSetupMode()
{
  sLayout = nullptr;
}

void BaseUnitSetupMode::setup()
{
  auto& soled = Application::get().getHWUI()->getBaseUnit().getPlayPanel().getSOLED();
  sLayout = dynamic_cast<SoledSetupLayout*>(soled.getLayout().get());
}

bool BaseUnitSetupMode::onButtonPressed(Buttons buttonID, ButtonModifiers modifiers, bool state)
{
  if(sLayout)
  {
    return sLayout->onButton(buttonID, state, modifiers);
  }

  return UsageMode::onButtonPressed(buttonID, modifiers, state);
}
