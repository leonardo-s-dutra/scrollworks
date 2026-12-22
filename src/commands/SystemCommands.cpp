#include "commands/SystemCommands.h"

#include "commands/CommandRegistry.h"
#include "engine/GameContext.h"
#include "io/Console.h"

namespace sw {

HelpCommand::HelpCommand(const CommandRegistry& registry)
    : Command({QStringLiteral("help"), QStringLiteral("commands"), QStringLiteral("?")},
              QStringLiteral("help"),
              QStringLiteral("Shows this list."))
    , m_registry(registry)
{
}

void HelpCommand::execute(GameContext& context, const ParsedCommand& /*command*/)
{
    IConsole& console = context.console();
    console.println(QStringLiteral("Available commands:"));

    for (const auto& command : m_registry.commands()) {
        console.println(QStringLiteral("  %1 %2").arg(command->usage(), -28).arg(command->summary()));
        const QStringList synonyms = command->verbs().mid(1);
        if (!synonyms.isEmpty())
            console.println(QStringLiteral("  %1 (also: %2)").arg(QString(), -28).arg(synonyms.join(QStringLiteral(", "))));
    }

    console.println();
    console.println(QStringLiteral("Directions can be typed on their own: north (n), south (s), east (e), "
                                   "west (w), up (u), down (d)."));
}

QuitCommand::QuitCommand()
    : Command({QStringLiteral("quit"), QStringLiteral("exit"), QStringLiteral("q")},
              QStringLiteral("quit"),
              QStringLiteral("Ends the game."))
{
}

void QuitCommand::execute(GameContext& context, const ParsedCommand& /*command*/)
{
    context.requestQuit();
}

} // namespace sw
