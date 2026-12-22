#pragma once

#include "commands/CommandParser.h"
#include "commands/CommandRegistry.h"
#include "core/Player.h"
#include "core/World.h"
#include "engine/GameContext.h"

#include <memory>

namespace sw {

class IConsole;

/// Orchestrates a play session: the read -> parse -> execute -> show loop.
///
/// Game doesn't know any specific command; it only uses the parser and the
/// registry. Adding a new verb = writing a Command subclass and registering
/// it (see commands/BuiltinCommands.cpp).
class Game
{
public:
    Game(std::unique_ptr<World> world, IConsole& console);

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    /// Runs until the player quits or input ends. Returns the exit code.
    int run();

    CommandRegistry& commands() { return m_commands; }

private:
    void showIntro();
    void dispatch(const QString& line);

    // Declaration order matters: m_context references the members above it.
    std::unique_ptr<World> m_world;
    Player m_player;
    IConsole& m_console;
    CommandParser m_parser;
    CommandRegistry m_commands;
    GameContext m_context;
};

} // namespace sw
