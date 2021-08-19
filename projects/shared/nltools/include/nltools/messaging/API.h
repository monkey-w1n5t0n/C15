#pragma once
#include <nltools/nlohmann/json.hpp>

namespace nltools
{
  namespace msg
  {
    class API
    {
     public:
      enum class Backend
      {
        Websocket,
        Mock
      };

      class ClientConnection
      {
      };

      virtual void send(ClientConnection *c, const nlohmann::json &msg) = 0;
      virtual void sendAll(const nlohmann::json &msg) = 0;
      virtual void sendAllUpdating(const nlohmann::json &msg) = 0;
      [[nodiscard]] virtual bool hasClients() const = 0;
    };
  }
}