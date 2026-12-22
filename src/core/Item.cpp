#include "core/Item.h"

#include <utility>

namespace sw {

Item::Item(QString id, QString name, QString description, bool takeable)
    : Entity(std::move(id), std::move(name), std::move(description))
    , m_takeable(takeable)
{
}

ActionResult Item::use()
{
    return ActionResult::fail(QStringLiteral("You don't know how to use %1 like that.").arg(definite()));
}

} // namespace sw
