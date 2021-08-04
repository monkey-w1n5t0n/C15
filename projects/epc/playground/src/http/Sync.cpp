#include "Sync.h"
#include <nltools/messaging/WebSocketJsonAPI.h>

Sync::Sync()
    : m_api(std::make_unique<nltools::msg::WebSocketJsonAPI>(9999, [this](auto in) { return api(in); }))
{
}

Sync::~Sync() = default;

void Sync::update(const std::string &table, const std::string &id, const sigc::slot<nlohmann::json()> &c)
{
  m_pending[table][id] = c;

  // spaeter:
  for(const auto &a : m_pending)
  {
    for(const auto &b : a.second)
    {
      if(!b.second.empty())
      {
        auto v = b.second();

        if(m_db[a.first][b.first] != v)
        {
          m_db[a.first][b.first] = v;
          m_api->sendAll({ a.first, { b.first, v } });
        }
      }
    }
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
