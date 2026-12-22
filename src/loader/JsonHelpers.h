#pragma once

#include <QJsonObject>
#include <QString>

namespace sw {
class Entity;
}

/// Helpers shared by the JSON world loading code.
namespace sw::json {

/// Loading error. Thrown internally by the loader/factory and turned into a
/// message by WorldLoader (it never escapes the loader layer).
struct LoadError
{
    QString message;
};

[[noreturn]] void fail(const QString& message);

/// Reads a required string; throws LoadError with context if it's missing.
QString requireString(const QJsonObject& object, const QString& key, const QString& context);

/// Fields common to every Entity: "aliases" (array) and "article" (string).
void applyEntityFields(Entity& entity, const QJsonObject& object);

} // namespace sw::json
