#pragma once

#include "core/Door.h"
#include "core/Npc.h"
#include "core/Room.h"
#include "dialogue/Dialogue.h"

#include <QString>
#include <memory>
#include <unordered_map>

namespace sw {

/// The game graph, and owner of everything that isn't an item: rooms, doors,
/// NPCs and dialogues. Other objects refer to these through non-owning
/// pointers, which stay valid for as long as the World exists.
class World
{
public:
    World() = default;
    World(const World&) = delete;
    World& operator=(const World&) = delete;

    const QString& title() const { return m_title; }
    void setTitle(const QString& title) { m_title = title; }
    const QString& intro() const { return m_intro; }
    void setIntro(const QString& intro) { m_intro = intro; }

    /// The add* methods return nullptr if an object with the same id exists.
    Room* addRoom(std::unique_ptr<Room> room);
    Door* addDoor(std::unique_ptr<Door> door);
    Npc* addNpc(std::unique_ptr<Npc> npc);
    DialogueTree* addDialogue(std::unique_ptr<DialogueTree> dialogue);

    Room* room(const QString& id) const { return lookup(m_rooms, id); }
    Door* door(const QString& id) const { return lookup(m_doors, id); }
    Npc* npc(const QString& id) const { return lookup(m_npcs, id); }
    const DialogueTree* dialogue(const QString& id) const { return lookup(m_dialogues, id); }

    void setStartRoomId(const QString& id) { m_startRoomId = id; }
    Room* startRoom() const { return room(m_startRoomId); }

private:
    template <typename T>
    using Registry = std::unordered_map<QString, std::unique_ptr<T>>;

    template <typename T>
    static T* insert(Registry<T>& registry, const QString& id, std::unique_ptr<T> object)
    {
        if (!object || registry.count(id) > 0)
            return nullptr;
        T* raw = object.get();
        registry.emplace(id, std::move(object));
        return raw;
    }

    template <typename T>
    static T* lookup(const Registry<T>& registry, const QString& id)
    {
        const auto it = registry.find(id);
        return it == registry.end() ? nullptr : it->second.get();
    }

    QString m_title;
    QString m_intro;
    QString m_startRoomId;
    Registry<Room> m_rooms;
    Registry<Door> m_doors;
    Registry<Npc> m_npcs;
    Registry<DialogueTree> m_dialogues;
};

} // namespace sw
