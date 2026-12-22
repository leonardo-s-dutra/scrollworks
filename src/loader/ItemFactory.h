#pragma once

#include "core/Item.h"

#include <QHash>
#include <QJsonObject>
#include <functional>
#include <memory>

namespace sw {

/// Basic fields already extracted from JSON, handed to every creator.
struct ItemSpec
{
    QString id;
    QString name;
    QString description;
    QJsonObject raw; ///< the full object, for type-specific fields
};

/// Creates items based on the JSON "type" field.
///
/// Open for extension: a new item type doesn't require touching the loader,
/// just register a creator:
///
///     factory.registerType("potion", [](const ItemSpec& s) {
///         return std::make_unique<Potion>(s.id, s.name, s.description, ...);
///     });
class ItemFactory
{
public:
    using Creator = std::function<std::unique_ptr<Item>(const ItemSpec&)>;

    /// Registers the built-in types: "item", "key" and "light".
    ItemFactory();

    void registerType(const QString& type, Creator creator);
    bool hasType(const QString& type) const { return m_creators.contains(type); }

    /// Throws json::LoadError if the object is invalid.
    std::unique_ptr<Item> create(const QJsonObject& object) const;

private:
    QHash<QString, Creator> m_creators;
};

} // namespace sw
