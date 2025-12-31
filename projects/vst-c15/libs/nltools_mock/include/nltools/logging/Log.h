#pragma once

#include <iostream>
#include <sstream>

namespace nltools
{
  class Log
  {
   public:
    enum Level { Debug, Info, Warning, Error, Notify, Silent };

    static void setLevel(Level l) {}

    template <typename... Args>
    static void debug(const Args &... args) { output("Debug: ", args...); }

    template <typename... Args>
    static void info(const Args &... args) { output("Info: ", args...); }

    template <typename... Args>
    static void warning(const Args &... args) { output("Warning: ", args...); }

    template <typename... Args>
    static void error(const Args &... args) { output("Error: ", args...); }

    template <typename... Args>
    static void notify(const Args &... args) { output("Notify: ", args...); }

   private:
    template <typename... Args>
    static void output(const Args &... args) {
        std::stringstream ss;
        (ss << ... << args);
        std::cout << ss.str() << std::endl;
    }
  };
}
