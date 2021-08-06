#include "ButtonColumn.h"

#ifdef _DEVELOPMENT_PC

ButtonColumn::ButtonColumn(int firstButtonId)
{

  for(int i = 0; i < 4; i++)
    m_buttons[i] = new Button(firstButtonId + i);

  for(auto &m_button : m_buttons)
    add(*m_button);
}

ButtonColumn::~ButtonColumn()
{
  for(auto &b : m_buttons)
    delete b;
}

void ButtonColumn::setLed(int idx, bool state)
{
  for(auto &p : m_buttons)
    p->setLed(idx, state);
}

std::optional<bool> ButtonColumn::getButtonState(int buttonId)
{
  for(auto& b: m_buttons) {
    auto res = b->pollState(buttonId);
    if(res.has_value())
      return res.value();
  }
  return std::nullopt;
}

#endif
