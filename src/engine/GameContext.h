#pragma once

#include "engine/Scope.h"

namespace sw {

class IConsole;
class Player;
class World;

/// What a command needs in order to act: the world, the player and output.
/// Passed by reference to Command::execute, avoiding global state.
class GameContext
{
public:
    GameContext(World& world, Player& player, IConsole& console);

    World& world() const { return m_world; }
    Player& player() const { return m_player; }
    IConsole& console() const { return m_console; }
    Scope scope() const { return Scope(m_player); }

    void requestQuit() { m_quitRequested = true; }
    bool quitRequested() const { return m_quitRequested; }

private:
    World& m_world;
    Player& m_player;
    IConsole& m_console;
    bool m_quitRequested = false;
};

} // namespace sw
