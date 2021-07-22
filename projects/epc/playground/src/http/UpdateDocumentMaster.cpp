#include "UpdateDocumentMaster.h"
#include "libundo/undo/ContinuousTransaction.h"
#include "Sync.h"

UpdateDocumentMaster::UpdateDocumentMaster()
    : UpdateDocumentContributor(nullptr)
    , m_sync(std::make_unique<Sync>())
{
}

UpdateDocumentMaster::~UpdateDocumentMaster() = default;

UpdateDocumentMaster::tUpdateID UpdateDocumentMaster::onChange(uint64_t flags)
{
  m_flags |= flags;
  incUpdateID();
  return getUpdateIDOfLastChange();
}

uint64_t UpdateDocumentMaster::getAndResetFlags()
{
  return std::exchange(m_flags, 0);
}

void UpdateDocumentMaster::sync(const std::string &id, const nlohmann::json &c)
{
  m_sync->update(id, c);
}

void UpdateDocumentMaster::sync(const std::string &type, const Uuid &uuid, const nlohmann::json &c)
{
  sync(type + "_" + uuid.raw(), c);
}
