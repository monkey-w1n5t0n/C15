#pragma once

#include <playground.h>
#include <nltools/nlohmann/json.hpp>
#include <tools/Uuid.h>
#include <sigc++/sigc++.h>

namespace nltools::msg
{
  class WebSocketJsonAPI;
}

// todo better name
class JsonUpdateDocumentContributor : public UpdateDocumentContributor
{
  JsonUpdateDocumentContributor()
  {
    registerAtSync();
  }
  ~JsonUpdateDocumentContributor()
  {
    unregisterAtSync();
  }

  bool dirty;
  virtual Json toJson() const = 0;
};

class Sync
{
 public:
  using Slot = sigc::slot<nlohmann::json()>;

  Sync();
  ~Sync();
  void update(const std::string &table, const std::string &id, const Slot &c);

 private:
  nlohmann::json api(const nlohmann::json &);

  std::map<std::string, std::map<std::string, nlohmann::json>> m_db;
  std::map<std::string, std::map<std::string, Slot>> m_pending;
  std::unique_ptr<nltools::msg::WebSocketJsonAPI> m_api;

  std::vector<JsonUpdateDocumentContributor> dirtyContributors;
};
