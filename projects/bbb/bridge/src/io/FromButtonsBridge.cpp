#include <io/files/FileIOReceiver.h>
#include <io/FromButtonsBridge.h>
#include <nltools/messaging/Message.h>
#include <io/files/FileIOSender.h>

#ifdef _DEVELOPMENT_PC
#include <Application.h>
#include <ui/Window.h>
#include <ui/Button.h>
#endif

FromButtonsBridge::FromButtonsBridge()
    : Bridge(new FileIOSender("/dev/espi_buttons"), new FileIOReceiver("/dev/espi_buttons", 1))
{
}

void FromButtonsBridge::sendKey(int8_t key, bool down)
{
  nltools::msg::ButtonChangedMessage msg {};
  msg.buttonId = key;
  msg.pressed = down;
  nltools::msg::send(nltools::msg::EndPoint::Playground, msg);
}

void FromButtonsBridge::pollKey(int8_t key)
{
  nltools::msg::ButtonChangedMessage msg {};
  msg.buttonId = key;

#ifdef _DEVELOPMENT_PC
  msg.pressed = Application::get().getWindow()->pollButtonState(key);
#endif

  //m_sender->send
  nltools::msg::send(nltools::msg::EndPoint::Playground, msg);
}

void FromButtonsBridge::transmit(const Receiver::tMessage &msg)
{
  gsize numBytes = 0;
  auto buffer = (const char *) msg->get_data(numBytes);

  if(numBytes > 0)
    sendKey(buffer[0] & 0x7F, buffer[0] & 0x80);
}
