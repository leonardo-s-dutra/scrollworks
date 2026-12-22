#include "core/Door.h"

#include "core/KeyItem.h"

#include <utility>

namespace sw {

Door::Door(QString id, QString name, QString description, QString keyId)
    : Entity(std::move(id), std::move(name), std::move(description))
    , m_keyId(std::move(keyId))
{
}

ActionResult Door::open()
{
    if (m_open)
        return ActionResult::fail(QStringLiteral("%1 is already open.").arg(definite(true)));
    if (m_locked)
        return ActionResult::fail(QStringLiteral("%1 is locked.").arg(definite(true)));
    m_open = true;
    return ActionResult::ok(QStringLiteral("You open %1.").arg(definite()));
}

ActionResult Door::close()
{
    if (!m_open)
        return ActionResult::fail(QStringLiteral("%1 is already closed.").arg(definite(true)));
    m_open = false;
    return ActionResult::ok(QStringLiteral("You close %1.").arg(definite()));
}

ActionResult Door::onItemUsed(Item& item)
{
    const auto* key = dynamic_cast<const KeyItem*>(&item);
    if (!key)
        return Entity::onItemUsed(item);

    if (m_keyId.isEmpty())
        return ActionResult::fail(QStringLiteral("%1 has no lock.").arg(definite(true)));
    if (!key->fits(m_keyId))
        return ActionResult::fail(QStringLiteral("%1 doesn't fit %2.").arg(key->definite(true), definite()));

    if (m_locked) {
        m_locked = false;
        return ActionResult::ok(QStringLiteral("Click! You unlock %1 with %2.").arg(definite(), key->definite()));
    }
    if (m_open)
        return ActionResult::fail(QStringLiteral("Close %1 before locking it.").arg(definite()));
    m_locked = true;
    return ActionResult::ok(QStringLiteral("You lock %1 with %2.").arg(definite(), key->definite()));
}

QString Door::examine() const
{
    return QStringLiteral("%1 It is %2.").arg(Entity::examine(), m_open ? QStringLiteral("open")
                                                                        : QStringLiteral("closed"));
}

} // namespace sw
