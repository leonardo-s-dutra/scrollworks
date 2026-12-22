#include "loader/JsonHelpers.h"

#include "core/Entity.h"

#include <QJsonArray>

namespace sw::json {

void fail(const QString& message)
{
    throw LoadError{message};
}

QString requireString(const QJsonObject& object, const QString& key, const QString& context)
{
    const QString value = object.value(key).toString();
    if (value.trimmed().isEmpty())
        fail(QStringLiteral("%1: required field \"%2\" is missing or empty.").arg(context, key));
    return value;
}

void applyEntityFields(Entity& entity, const QJsonObject& object)
{
    const QJsonArray aliases = object.value(QStringLiteral("aliases")).toArray();
    for (const QJsonValue& alias : aliases)
        entity.addAlias(alias.toString());

    entity.setIndefiniteArticle(object.value(QStringLiteral("article")).toString());
}

} // namespace sw::json
