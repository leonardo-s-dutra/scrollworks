#pragma once

#include <QString>

namespace sw {

class Player;
class Room;

/// Turns a room's state into text for the player.
/// Kept separate from Room so the model doesn't know how it is displayed.
class RoomPresenter
{
public:
    static QString describe(const Room& room, const Player& observer);
};

} // namespace sw
