#pragma once

#include "core/Direction.h"
#include "core/Door.h"

namespace sw {

class Room;

/// A (directed) edge of the room graph.
/// The pointers are non-owning: rooms and doors belong to the World.
struct Exit
{
    Direction direction = Direction::North;
    Room* target = nullptr;
    Door* door = nullptr; ///< optional

    bool isBlocked() const { return door && !door->isOpen(); }
};

} // namespace sw
