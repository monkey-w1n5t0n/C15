#include "Sync.h"
#include <nltools/messaging/WebSocketJsonAPI.h>

Sync::Sync()
    : m_api(std::make_unique<nltools::msg::WebSocketJsonAPI>(999, [this](auto in) { return api(in); }))
{
}

Sync::~Sync() = default;

void Sync::update(const std::string &id, const nlohmann::json &c)
{
  if(m_db[id] != c)
  {
    m_db[id] = c;
    m_api->sendAll({ id, c });
  }
}

nlohmann::json Sync::api(const nlohmann::json &in)
{
  if(in.is_object())
  {
    auto obj = in.get<nlohmann::json::object_t>();
    auto it = obj.begin();
    auto name = it->first;
    auto args = it->second;

    if(name == "sync")
      return m_db;
  }
  return {};
}
