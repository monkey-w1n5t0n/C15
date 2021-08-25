#include "Setting.h"
#include "Settings.h"
#include <xml/Writer.h>
#include <xml/Attribute.h>
#include <http/UpdateDocumentMaster.h>
#include <sync/JsonAdlSerializers.h>

Setting::Setting(UpdateDocumentContributor &parent)
    : super(&parent)
    , SyncedItem(parent.getRoot()->getSyncMaster())
{
}

Setting::~Setting() = default;

void Setting::init()
{
}

bool Setting::persistent() const
{
  return true;
}

void Setting::setName(const Glib::ustring &name)
{
  SyncedItem::setTopic("/settings/" + name);
}

nlohmann::json Setting::serialize() const
{
  return { { "value", save() } };
}

sigc::connection Setting::onChange(sigc::slot<void, const Setting *> slot)
{
  return m_signal.connectAndInit(slot, this);
}

void Setting::notify()
{
  m_signal.send(this);
  super::onChange();

  if(static_cast<Settings *>(getParent())->isLoading())
    syncExternals(SendReason::SettingsLoaded);
  else
    syncExternals(SendReason::SettingChanged);
}

UpdateDocumentContributor::tUpdateID Setting::onChange(uint64_t flags)
{
  SyncedItem::setDirty();
  return super::onChange(flags);
}

void Setting::writeDocument(Writer &writer, tUpdateID knownRevision) const
{
  bool changed = knownRevision < getUpdateIDOfLastChange();
  writer.writeTextElement("value", save(), Attribute("changed", changed));
}

void Setting::syncExternals(SendReason reason) const
{
}

void Setting::setSetting(Initiator initiator, const Glib::ustring &text)
{
  load(text, initiator);
}
