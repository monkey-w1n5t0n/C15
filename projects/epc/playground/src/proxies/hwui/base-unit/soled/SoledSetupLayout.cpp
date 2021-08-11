#include <Application.h>
#include <proxies/hwui/HWUI.h>
#include <proxies/hwui/base-unit/soled/SOLED.h>
#include <proxies/hwui/base-unit/soled/controls/ShortenLabel.h>
#include <proxies/hwui/controls/DottedLine.h>
#include <device-settings/Settings.h>
#include <device-settings/BaseUnitUIMode.h>
#include <use-cases/SettingsUseCases.h>
#include "SoledSetupLayout.h"
#include "SoledHeader.h"

SoledSetupLayout::SoledSetupLayout()
    : Layout(Application::get().getHWUI()->getBaseUnit().getPlayPanel().getSOLED())
{
  const auto headlineHeight = 16;

  addControl(new SoledHeader("Setup", Rect(0, 0, 31, headlineHeight + 1)));
  m_actionLabel = addControl(new LabelRegular8("", Rect(32, 1, 96, headlineHeight - 1)));
  m_actionLabel->setJustification(Font::Justification::Center);
  addControl(new DottedLine(Rect(31, headlineHeight, 96, 1)));
  addControl(new LabelRegular8("-/+", Rect(0, 17, 16, headlineHeight - 1)));
  m_selectionLabel = addControl(new LabelRegular8("", Rect(16, 17, 64, headlineHeight - 1)));
  m_selectionLabel->setJustification(Font::Justification::Center);
  addControl(new LabelRegular8("< / OK", Rect(128 - 16, 17, 16, headlineHeight - 1)));
  updateLabels();
}

bool SoledSetupLayout::onButton(Buttons i, bool down, ::ButtonModifiers modifiers)
{
  if(down)
  {
    if(i == Buttons::BUTTON_PLUS)
    {
      step(1);
      return true;
    }
    else if(i == Buttons::BUTTON_MINUS)
    {
      step(-1);
      return true;
    }
    else if(i == Buttons::BUTTON_MODE)
    {
      commit();
      return true;
    }
    else if(i == Buttons::BUTTON_FUNCTION)
    {
      //TODO
      return true;
    }
  }

  return Layout::onButton(i, down, modifiers);
}

const Glib::ustring& SoledSetupLayout::entryToText(SoledSetupLayout::SetupEntries e)
{
  static std::vector<Glib::ustring> sString = { "WiFi PWD Reset", "Exit" };
  static Glib::ustring sErr = "";
  auto idx = static_cast<size_t>(e);
  if(sString.size() > idx)
    return sString[idx];
  return sErr;
}

void SoledSetupLayout::step(int incDec)
{
  constexpr auto LEN = static_cast<int>(SetupEntries::LENGTH);
  static_assert(static_cast<int>(SetupEntries::RESET_WIFI_PASSWORD) == 0);
  static_assert(LEN == 2);

  auto newIndex = static_cast<int>(m_currentEntry) + incDec;

  if(newIndex >= LEN)
  {
    newIndex = LEN - 1;
  }
  else if(newIndex < 0)
  {
    newIndex = 0;
  }

  m_currentEntry = static_cast<SetupEntries>(newIndex);
  updateLabels();
}

void SoledSetupLayout::updateLabels()
{
  m_actionLabel->setText({ entryToText(m_currentEntry) });

  const auto sel = static_cast<int>(m_currentEntry) + 1;
  constexpr auto len = static_cast<int>(SetupEntries::LENGTH);
  m_selectionLabel->setText({ std::to_string(sel) + "/" + std::to_string(len) });
}

void SoledSetupLayout::commit()
{
  switch(m_currentEntry)
  {
    case SetupEntries::RESET_WIFI_PASSWORD:
      resetWifiPassword();
      break;
    case SetupEntries::EXIT:
      exitThisSetup();
      break;
    case SetupEntries::LENGTH:
      break;
  }
}

void SoledSetupLayout::resetWifiPassword()
{
  if(Application::exists())
  {
    SettingsUseCases useCases(Application::get().getSettings());
    //useCases.defaultPassphrase() TODO Use the methods added in #2765
  }
}

void SoledSetupLayout::exitThisSetup()
{
  if(Application::exists())
  {
    auto settings = Application::get().getSettings();
    if(auto uiMode = settings->getSetting<BaseUnitUIMode>())
    {
      uiMode->set(BaseUnitUIModes::Play);
    }
  }
}
