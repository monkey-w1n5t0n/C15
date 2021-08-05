#include "SyncedItem.h"
#include "SyncMaster.h"

SyncedItem::SyncedItem(SyncMaster &master, const char *table)
    : m_master(master)
    , m_table(table)
{
  m_master.add(this);
}

SyncedItem::SyncedItem(SyncMaster &master, const char *table, const Uuid &uuid)
    : m_master(master)
    , m_table(table)
    , m_uuid(uuid)
{
  m_master.add(this);
}

SyncedItem::~SyncedItem()
{
  m_master.remove(this);
}

void SyncedItem::setUuid(const Uuid &uuid)
{
  m_master.remove(this);
  m_uuid = uuid;
  m_master.add(this);
}

const Uuid &SyncedItem::getUuid() const
{
  return m_uuid;
}

const char *SyncedItem::getTable() const
{
  return m_table;
}

const nlohmann::json &SyncedItem::getState() const
{
  return m_state;
}

bool SyncedItem::updateState()
{
  if(std::exchange(m_dirty, false))
  {
    auto newState = serialize();

    if(newState != getState())
    {
      m_state = std::move(newState);
      return true;
    }
  }
  return false;
}

bool SyncedItem::isDirty() const
{
  return m_dirty;
}

void SyncedItem::setDirty()
{
  if(!std::exchange(m_dirty, true))
    m_master.addDirty(this);
}

void SyncedItem::resetDirty()
{
  if(std::exchange(m_dirty, false))
    m_master.removeDirty(this);
}
