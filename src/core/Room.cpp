#include "core/Room.h"

#include "core/Npc.h"
#include "util/TextUtils.h"

namespace sw {

QString Room::darkDescription() const
{
    return m_darkDescription.isEmpty()
               ? QStringLiteral("It is pitch black. You can't see a thing.")
               : m_darkDescription;
}

bool Room::isLit(const ItemContainer& carried) const
{
    return !m_dark || m_items.hasLitLight() || carried.hasLitLight();
}

bool Room::addExit(const Exit& exit)
{
    return m_exits.emplace(exit.direction, exit).second;
}

const Exit* Room::exit(Direction direction) const
{
    const auto it = m_exits.find(direction);
    return it == m_exits.end() ? nullptr : &it->second;
}

Door* Room::findDoor(const QString& query) const
{
    // "east" -> the door on the east exit
    if (const auto direction = parseDirection(query)) {
        const Exit* e = exit(*direction);
        return e ? e->door : nullptr;
    }

    // "door east" -> name + direction
    QStringList tokens = text::tokenize(query);
    if (tokens.size() > 1) {
        if (const auto direction = parseDirection(tokens.last())) {
            tokens.removeLast();
            const Exit* e = exit(*direction);
            if (e && e->door && e->door->matches(tokens.join(QLatin1Char(' '))))
                return e->door;
        }
    }

    // "iron door" / "door"
    for (const auto& [direction, e] : m_exits) {
        if (e.door && e.door->matches(query))
            return e.door;
    }
    return nullptr;
}

void Room::addNpc(Npc* npc)
{
    if (npc && !m_npcs.contains(npc))
        m_npcs.append(npc);
}

bool Room::removeNpc(Npc* npc)
{
    return m_npcs.removeOne(npc);
}

Npc* Room::findNpc(const QString& query) const
{
    for (Npc* npc : m_npcs) {
        if (npc->matches(query))
            return npc;
    }
    return nullptr;
}

} // namespace sw
