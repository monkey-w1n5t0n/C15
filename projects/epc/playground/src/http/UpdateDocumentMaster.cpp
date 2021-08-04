#include "UpdateDocumentMaster.h"
#include "libundo/undo/ContinuousTransaction.h"
#include "Sync.h"

UpdateDocumentMaster::UpdateDocumentMaster()
    : UpdateDocumentContributor(nullptr)
{
}

void UpdateDocumentMaster::enableSync()
{
  m_sync = std::make_unique<Sync>();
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

void UpdateDocumentMaster::sync(const std::string &table, const std::string &id, const sigc::slot<nlohmann::json()> &c)
{
  if(m_sync)
    m_sync->update(table, id, c);
}
