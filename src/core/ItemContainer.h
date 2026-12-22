#pragma once

#include "core/Item.h"

#include <QList>
#include <memory>
#include <vector>

namespace sw {

/// A collection that OWNS items (std::unique_ptr). Used by rooms, the
/// player's inventory and NPC inventories. Moving an item somewhere else
/// means transferring ownership:
///
///     player.inventory().add(room.items().take(*item));
class ItemContainer
{
public:
    void add(std::unique_ptr<Item> item);

    /// Removes the item and returns ownership of it (nullptr if not here).
    std::unique_ptr<Item> take(const Item& item);

    /// First item matching the player's text (see Entity::matches).
    Item* find(const QString& query) const;
    Item* findById(const QString& id) const;
    bool contains(const Item& item) const;

    bool isEmpty() const { return m_items.empty(); }
    int size() const { return static_cast<int>(m_items.size()); }

    /// Is any item here giving off light?
    bool hasLitLight() const;

    /// Non-owning view of the items.
    QList<Item*> items() const;

private:
    std::vector<std::unique_ptr<Item>> m_items;
};

} // namespace sw
