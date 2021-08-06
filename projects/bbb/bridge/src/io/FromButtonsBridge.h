#pragma once

#include <io/Bridge.h>

class FromButtonsBridge : public Bridge
{
 public:
  FromButtonsBridge();
  void sendKey(int8_t key, bool down);
  void pollKey(int8_t key);
  void transmit(const Receiver::tMessage &msg) override;
};
