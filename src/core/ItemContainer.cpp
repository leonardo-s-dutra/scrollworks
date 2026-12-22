#include "core/ItemContainer.h"

#include <algorithm>

namespace sw {

void ItemContainer::add(std::unique_ptr<Item> item)
{
    if (item)
        m_items.push_back(std::move(item));
}

std::unique_ptr<Item> ItemContainer::take(const Item& item)
{
    const auto it = std::find_if(m_items.begin(), m_items.end(),
                                 [&item](const auto& owned) { return owned.get() == &item; });
    if (it == m_items.end())
        return nullptr;

    std::unique_ptr<Item> result = std::move(*it);
    m_items.erase(it);
    return result;
}

Item* ItemContainer::find(const QString& query) const
{
    for (const auto& item : m_items) {
        if (item->matches(query))
            return item.get();
    }
    return nullptr;
}

Item* ItemContainer::findById(const QString& id) const
{
    for (const auto& item : m_items) {
        if (item->id() == id)
            return item.get();
    }
    return nullptr;
}

bool ItemContainer::contains(const Item& item) const
{
    return std::any_of(m_items.cbegin(), m_items.cend(),
                       [&item](const auto& owned) { return owned.get() == &item; });
}

bool ItemContainer::hasLitLight() const
{
    return std::any_of(m_items.cbegin(), m_items.cend(),
                       [](const auto& item) { return item->emitsLight(); });
}

QList<Item*> ItemContainer::items() const
{
    QList<Item*> result;
    result.reserve(size());
    for (const auto& item : m_items)
        result.append(item.get());
    return result;
}

} // namespace sw
