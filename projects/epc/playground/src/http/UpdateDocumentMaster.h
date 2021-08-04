#pragma once

#include "UpdateDocumentContributor.h"
#include <nltools/nlohmann/json.hpp>
#include <sigc++/slot.h>

class Sync;
class Uuid;

class UpdateDocumentMaster : public UpdateDocumentContributor
{
 public:
  UpdateDocumentMaster();
  ~UpdateDocumentMaster() override;

  void enableSync();

  tUpdateID onChange(uint64_t flags = UpdateDocumentContributor::ChangeFlags::Generic) override;
  uint64_t getAndResetFlags();

  void sync(const std::string &table, const std::string &id, const sigc::slot<nlohmann::json()> &c);

 private:
  uint64_t m_flags = 0;
  std::unique_ptr<Sync> m_sync;
};
