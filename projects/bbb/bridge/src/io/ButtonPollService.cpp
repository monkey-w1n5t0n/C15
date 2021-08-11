#include "ButtonPollService.h"

ButtonPollService::ButtonPollService()
{
  using namespace nltools::msg;
  typedef nltools::msg::ButtonPollRequest tMSG;
  receive<tMSG>(EndPoint::BeagleBone, sigc::mem_fun(this, &ButtonPollService::receivedPoll));
}

void ButtonPollService::receivedPoll(const nltools::msg::ButtonPollRequest& request)
{
#ifdef _DEVELOPMENT_PC

#else

#endif
}
