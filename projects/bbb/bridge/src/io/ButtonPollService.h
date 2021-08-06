#pragma once
#include <nltools/messaging/Message.h>

class ButtonPollService
{
 public:
  ButtonPollService();
  void receivedPoll(const nltools::msg::ButtonPollRequest& req);

};
