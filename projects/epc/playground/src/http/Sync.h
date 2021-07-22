#pragma once

#include <playground.h>
#include <nltools/nlohmann/json.hpp>
#include <tools/Uuid.h>

namespace nltools::msg
{
  class WebSocketJsonAPI;
}

class Sync
{
 public:
  Sync();
  ~Sync();
  void update(const std::string &id, const nlohmann::json &c);

 private:
  nlohmann::json api(const nlohmann::json &);

  std::map<std::string, nlohmann::json> m_db;
  std::unique_ptr<nltools::msg::WebSocketJsonAPI> m_api;
};
