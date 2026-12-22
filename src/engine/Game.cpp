#include "engine/Game.h"

#include "commands/BuiltinCommands.h"
#include "engine/RoomPresenter.h"
#include "io/Console.h"

#include <stdexcept>

namespace sw {

Game::Game(std::unique_ptr<World> world, IConsole& console)
    : m_world(std::move(world))
    , m_console(console)
    , m_context(*m_world, m_player, console)
{
    if (!m_world || !m_world->startRoom())
        throw std::invalid_argument("Game requires a World with a valid start room");

    m_player.moveTo(*m_world->startRoom());
    registerBuiltinCommands(m_commands);
}

int Game::run()
{
    showIntro();

    while (!m_context.quitRequested()) {
        m_console.println();
        const auto line = m_console.readLine(QStringLiteral("> "));
        if (!line)
            break; // end of input
        dispatch(*line);
    }

    m_console.println();
    m_console.println(QStringLiteral("Farewell, adventurer!"));
    return 0;
}

void Game::showIntro()
{
    if (!m_world->title().isEmpty()) {
        const QString bar(m_world->title().size() + 8, QLatin1Char('='));
        m_console.println(bar);
        m_console.println(QStringLiteral("    %1").arg(m_world->title()));
        m_console.println(bar);
    }
    if (!m_world->intro().isEmpty()) {
        m_console.println();
        m_console.println(m_world->intro());
    }
    m_console.println();
    m_console.println(QStringLiteral("(Type 'help' to see the available commands.)"));
    m_console.println();
    m_console.println(RoomPresenter::describe(*m_player.location(), m_player));
}

void Game::dispatch(const QString& line)
{
    ParsedCommand parsed = m_parser.parse(line);
    if (parsed.isEmpty())
        return;

    Command* command = m_commands.find(parsed.verb);

    // Shortcut: "north" / "n" on their own mean "go north".
    if (!command && parsed.directObject.isEmpty() && parseDirection(parsed.verb)) {
        parsed.directObject = parsed.verb;
        command = m_commands.find(QStringLiteral("go"));
    }

    if (!command) {
        m_console.println(QStringLiteral("I don't understand \"%1\". Type 'help' to see the commands.").arg(parsed.verb));
        return;
    }

    // Detect lighting changes caused by the command (lighting, extinguishing,
    // dropping the torch...) without every command having to care about it.
    const Room* roomBefore = m_player.location();
    const bool couldSee = m_player.canSee();

    command->execute(m_context, parsed);

    if (m_player.location() == roomBefore && m_player.canSee() != couldSee) {
        m_console.println();
        if (m_player.canSee()) {
            m_console.println(QStringLiteral("The light reveals what the darkness was hiding."));
            m_console.println(RoomPresenter::describe(*m_player.location(), m_player));
        } else {
            m_console.println(QStringLiteral("Everything plunges into darkness."));
        }
    }
}

} // namespace sw
