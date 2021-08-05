#pragma once

#include "UpdateDocumentContributor.h"
#include <nltools/nlohmann/json.hpp>
#include <sigc++/slot.h>

class SyncMaster;
class Uuid;

class UpdateDocumentMaster : public UpdateDocumentContributor
{
 public:
  UpdateDocumentMaster();
  ~UpdateDocumentMaster() override;

  void enableSync();
  SyncMaster &getSyncMaster() const;

  tUpdateID onChange(uint64_t flags = UpdateDocumentContributor::ChangeFlags::Generic) override;
  uint64_t getAndResetFlags();

 private:
  uint64_t m_flags = 0;
  std::unique_ptr<SyncMaster> m_sync;
};
