#include "engine/Scope.h"

#include "core/Npc.h"
#include "core/Player.h"
#include "core/Room.h"

namespace sw {

Scope::Scope(Player& player)
    : m_player(player)
{
}

Item* Scope::findCarried(const QString& query) const
{
    return m_player.inventory().find(query);
}

Item* Scope::findInRoom(const QString& query) const
{
    Room* room = m_player.location();
    if (!room || !m_player.canSee())
        return nullptr;
    return room->items().find(query);
}

Item* Scope::findItem(const QString& query) const
{
    if (Item* item = findCarried(query))
        return item;
    return findInRoom(query);
}

Door* Scope::findDoor(const QString& query) const
{
    // Doors can be found even in the dark: you can feel your way to them.
    Room* room = m_player.location();
    return room ? room->findDoor(query) : nullptr;
}

Npc* Scope::findNpc(const QString& query) const
{
    Room* room = m_player.location();
    if (!room || !m_player.canSee())
        return nullptr;
    return room->findNpc(query);
}

Entity* Scope::findAny(const QString& query) const
{
    if (Item* item = findItem(query))
        return item;
    if (Npc* npc = findNpc(query))
        return npc;
    return findDoor(query);
}

} // namespace sw
