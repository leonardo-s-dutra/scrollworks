#include "core/KeyItem.h"

#include <utility>

namespace sw {

KeyItem::KeyItem(QString id, QString name, QString description, QString keyId)
    : Item(std::move(id), std::move(name), std::move(description))
    , m_keyId(keyId.isEmpty() ? Entity::id() : std::move(keyId))
{
}

bool KeyItem::fits(const QString& lockKeyId) const
{
    return !lockKeyId.isEmpty() && lockKeyId == m_keyId;
}

ActionResult KeyItem::use()
{
    return ActionResult::fail(
        QStringLiteral("What do you want to use %1 on? (e.g. use %2 on door)").arg(definite(), name()));
}

} // namespace sw
