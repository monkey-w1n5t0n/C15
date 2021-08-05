#pragma once

#include <tools/Uuid.h>
#include <nltools/nlohmann/json.hpp>
#include <memory>
#include <optional>

class SyncMaster;

class SyncedItem
{
 public:
  SyncedItem(SyncMaster &master, const char *table);
  SyncedItem(SyncMaster &master, const char *table, const Uuid &uuid);
  virtual ~SyncedItem();

  void setUuid(const Uuid &uuid);
  const Uuid &getUuid() const;
  const char *getTable() const;

  const nlohmann::json &getState() const;
  bool updateState();
  bool isDirty() const;
  void setDirty();
  void resetDirty();

 protected:
  virtual nlohmann::json serialize() const = 0;

 private:
  SyncMaster &m_master;
  const char *m_table;
  Uuid m_uuid;
  nlohmann::json m_state;
  bool m_dirty = false;
};
