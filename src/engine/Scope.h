#pragma once

#include <QString>

namespace sw {

class Door;
class Entity;
class Item;
class Npc;
class Player;

/// Resolves the player's text into entities within reach, following the
/// visibility rules (in the dark you can't see what's in the room, but what
/// you carry is still reachable by touch).
class Scope
{
public:
    explicit Scope(Player& player);

    Item* findCarried(const QString& query) const;
    Item* findInRoom(const QString& query) const;
    /// Inventory first, then the room.
    Item* findItem(const QString& query) const;
    Door* findDoor(const QString& query) const;
    Npc* findNpc(const QString& query) const;
    /// Anything: item, NPC or door.
    Entity* findAny(const QString& query) const;

private:
    Player& m_player;
};

} // namespace sw
