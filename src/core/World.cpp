#include "core/World.h"

namespace sw {

Room* World::addRoom(std::unique_ptr<Room> room)
{
    const QString id = room ? room->id() : QString();
    return insert(m_rooms, id, std::move(room));
}

Door* World::addDoor(std::unique_ptr<Door> door)
{
    const QString id = door ? door->id() : QString();
    return insert(m_doors, id, std::move(door));
}

Npc* World::addNpc(std::unique_ptr<Npc> npc)
{
    const QString id = npc ? npc->id() : QString();
    return insert(m_npcs, id, std::move(npc));
}

DialogueTree* World::addDialogue(std::unique_ptr<DialogueTree> dialogue)
{
    const QString id = dialogue ? dialogue->id() : QString();
    return insert(m_dialogues, id, std::move(dialogue));
}

} // namespace sw
