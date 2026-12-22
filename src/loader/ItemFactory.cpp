#include "loader/ItemFactory.h"

#include "core/KeyItem.h"
#include "core/LightSource.h"
#include "loader/JsonHelpers.h"

namespace sw {

ItemFactory::ItemFactory()
{
    registerType(QStringLiteral("item"), [](const ItemSpec& s) {
        return std::make_unique<Item>(s.id, s.name, s.description);
    });

    registerType(QStringLiteral("key"), [](const ItemSpec& s) {
        return std::make_unique<KeyItem>(s.id, s.name, s.description,
                                         s.raw.value(QStringLiteral("keyId")).toString());
    });

    registerType(QStringLiteral("light"), [](const ItemSpec& s) {
        return std::make_unique<LightSource>(s.id, s.name, s.description,
                                             s.raw.value(QStringLiteral("lit")).toBool(false),
                                             s.raw.value(QStringLiteral("needsIgniter")).toBool(false));
    });
}

void ItemFactory::registerType(const QString& type, Creator creator)
{
    m_creators.insert(type, std::move(creator));
}

std::unique_ptr<Item> ItemFactory::create(const QJsonObject& object) const
{
    const QString id = json::requireString(object, QStringLiteral("id"), QStringLiteral("Item"));
    const QString context = QStringLiteral("Item \"%1\"").arg(id);

    ItemSpec spec{id,
                  json::requireString(object, QStringLiteral("name"), context),
                  object.value(QStringLiteral("description")).toString(),
                  object};

    const QString type = object.value(QStringLiteral("type")).toString(QStringLiteral("item"));
    const auto it = m_creators.constFind(type);
    if (it == m_creators.constEnd())
        json::fail(QStringLiteral("%1: unknown type \"%2\".").arg(context, type));

    std::unique_ptr<Item> item = it.value()(spec);
    if (!item)
        json::fail(QStringLiteral("%1: the creator for type \"%2\" did not produce an item.").arg(context, type));

    json::applyEntityFields(*item, object);
    item->setTakeable(object.value(QStringLiteral("takeable")).toBool(true));
    item->setScenery(object.value(QStringLiteral("scenery")).toBool(false));
    return item;
}

} // namespace sw
