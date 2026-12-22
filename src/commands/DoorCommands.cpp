#include "commands/DoorCommands.h"

#include "core/Door.h"
#include "engine/GameContext.h"
#include "io/Console.h"

namespace sw {

OpenCommand::OpenCommand()
    : Command({QStringLiteral("open")},
              QStringLiteral("open <door>"),
              QStringLiteral("Opens a door (by name or direction)."))
{
}

void OpenCommand::execute(GameContext& context, const ParsedCommand& command)
{
    if (command.directObject.isEmpty()) {
        context.console().println(QStringLiteral("Open what?"));
        return;
    }

    Door* door = context.scope().findDoor(command.directObject);
    if (!door) {
        // Future: containers (chests, drawers) will be openable too.
        reportNotFound(context, command.directObject);
        return;
    }
    context.console().println(door->open().message);
}

CloseCommand::CloseCommand()
    : Command({QStringLiteral("close"), QStringLiteral("shut")},
              QStringLiteral("close <door>"),
              QStringLiteral("Closes a door."))
{
}

void CloseCommand::execute(GameContext& context, const ParsedCommand& command)
{
    if (command.directObject.isEmpty()) {
        context.console().println(QStringLiteral("Close what?"));
        return;
    }

    Door* door = context.scope().findDoor(command.directObject);
    if (!door) {
        reportNotFound(context, command.directObject);
        return;
    }
    context.console().println(door->close().message);
}

} // namespace sw
