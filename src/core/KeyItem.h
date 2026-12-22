#pragma once

#include "core/Item.h"

namespace sw {

/// An item that opens locks. A door accepts the key whose keyId matches its
/// own (several doors may share the same key).
class KeyItem : public Item
{
public:
    /// If keyId is empty, the item's own id is used.
    KeyItem(QString id, QString name, QString description, QString keyId = {});

    const QString& keyId() const { return m_keyId; }
    bool fits(const QString& lockKeyId) const;

    ActionResult use() override;

private:
    QString m_keyId;
};

} // namespace sw
