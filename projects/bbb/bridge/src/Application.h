#pragma once

#include "bbbb.h"
#include <memory>
#include <glibmm/ustring.h>
#include <io/UpdateService.h>
#include <io/ButtonPollService.h>

class BBBBOptions;
class Bridges;
class WiFiManager;
class USBManager;
class FileSystemSync;

#ifdef _DEVELOPMENT_PC
class Window;
#endif

class Application
{
 public:
  Application(int numArgs, char **argv);
  virtual ~Application();

  Glib::ustring getSelfPath() const;

  static Application &get();

  void run();

  BBBBOptions *getOptions();
  Bridges *getBridges();

 private:
  static char *initStatic(Application *app, char *argv);

  static Application *theApp;

  std::unique_ptr<BBBBOptions> m_options;
  Glib::ustring m_selfPath;
  std::unique_ptr<Bridges> m_bridges;
  std::unique_ptr<WiFiManager> m_wifiManager;
  std::unique_ptr<USBManager> m_usbManager;
  std::unique_ptr<FileSystemSync> m_fsSync;
  std::unique_ptr<UpdateService> m_epcUpdateService;
  std::unique_ptr<ButtonPollService> m_buttonPollService;

#ifdef _DEVELOPMENT_PC
  Window* m_window;
 public:
  Window* getWindow();
#endif
};
