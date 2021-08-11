#pragma once

#include <proxies/hwui/Layout.h>

class SplashScreenLayout : public Layout
{
 private:
  typedef Layout super;

 public:
  typedef std::chrono::steady_clock tClock;
  SplashScreenLayout();
  ~SplashScreenLayout() override;

  std::chrono::milliseconds getAge() const;

 private:
  std::chrono::steady_clock::time_point m_dateOfBirth;
};
