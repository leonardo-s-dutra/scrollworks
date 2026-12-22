#include "commands/MovementCommands.h"

#include "core/Player.h"
#include "core/Room.h"
#include "engine/GameContext.h"
#include "engine/RoomPresenter.h"
#include "io/Console.h"

namespace sw {

GoCommand::GoCommand()
    : Command({QStringLiteral("go"), QStringLiteral("walk"), QStringLiteral("move")},
              QStringLiteral("go <direction>"),
              QStringLiteral("Moves to another room (north, south, east, west, up, down)."))
{
}

void GoCommand::execute(GameContext& context, const ParsedCommand& command)
{
    IConsole& console = context.console();

    if (command.directObject.isEmpty()) {
        console.println(QStringLiteral("Go where?"));
        return;
    }

    const auto direction = parseDirection(command.directObject);
    if (!direction) {
        console.println(QStringLiteral("\"%1\" isn't a direction I know.").arg(command.directObject));
        return;
    }

    Player& player = context.player();
    const Exit* exit = player.location()->exit(*direction);
    if (!exit) {
        console.println(QStringLiteral("You can't go that way."));
        return;
    }
    if (exit->isBlocked()) {
        console.println(QStringLiteral("%1 is closed.").arg(exit->door->definite(true)));
        return;
    }

    player.moveTo(*exit->target);
    console.println(RoomPresenter::describe(*player.location(), player));
}

} // namespace sw
