#pragma once

#include "core/Entity.h"

namespace sw {

/// A door between two rooms. The same Door is shared by the exits on both
/// sides, so opening it from one side opens it from the other as well.
class Door : public Entity
{
public:
    /// Empty keyId = a door with no lock.
    Door(QString id, QString name, QString description, QString keyId = {});

    bool isOpen() const { return m_open; }
    bool isLocked() const { return m_locked; }
    const QString& keyId() const { return m_keyId; }

    void setOpen(bool open) { m_open = open; }
    void setLocked(bool locked) { m_locked = locked; }

    ActionResult open();
    ActionResult close();

    /// "use key on door": locks/unlocks it if the key fits.
    ActionResult onItemUsed(Item& item) override;
    QString examine() const override;

private:
    QString m_keyId;
    bool m_open = false;
    bool m_locked = false;
};

} // namespace sw
