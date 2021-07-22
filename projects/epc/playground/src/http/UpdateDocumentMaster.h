#pragma once

#include "UpdateDocumentContributor.h"
#include <nltools/nlohmann/json.hpp>

class Sync;
class Uuid;

class UpdateDocumentMaster : public UpdateDocumentContributor
{
 public:
  UpdateDocumentMaster();
  ~UpdateDocumentMaster() override;

  tUpdateID onChange(uint64_t flags = UpdateDocumentContributor::ChangeFlags::Generic) override;
  uint64_t getAndResetFlags();

  void sync(const std::string &id, const nlohmann::json &c);
  void sync(const std::string &type, const Uuid &uuid, const nlohmann::json &c);

 private:
  uint64_t m_flags = 0;
  std::unique_ptr<Sync> m_sync;
};
