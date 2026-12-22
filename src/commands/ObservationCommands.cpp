#include "commands/ObservationCommands.h"

#include "core/Player.h"
#include "core/Room.h"
#include "engine/GameContext.h"
#include "engine/RoomPresenter.h"
#include "io/Console.h"
#include "util/TextUtils.h"

namespace sw {

LookCommand::LookCommand()
    : Command({QStringLiteral("look"), QStringLiteral("l"), QStringLiteral("examine"),
               QStringLiteral("x"), QStringLiteral("inspect")},
              QStringLiteral("look [something]"),
              QStringLiteral("Describes your surroundings or examines something."))
{
}

void LookCommand::execute(GameContext& context, const ParsedCommand& command)
{
    Player& player = context.player();

    if (command.directObject.isEmpty()) {
        context.console().println(RoomPresenter::describe(*player.location(), player));
        return;
    }

    const Entity* target = context.scope().findAny(command.directObject);
    if (!target) {
        reportNotFound(context, command.directObject);
        return;
    }
    context.console().println(target->examine());
}

InventoryCommand::InventoryCommand()
    : Command({QStringLiteral("inventory"), QStringLiteral("inv"), QStringLiteral("i")},
              QStringLiteral("inventory"),
              QStringLiteral("Lists what you are carrying."))
{
}

void InventoryCommand::execute(GameContext& context, const ParsedCommand& /*command*/)
{
    const ItemContainer& inventory = context.player().inventory();
    if (inventory.isEmpty()) {
        context.console().println(QStringLiteral("You aren't carrying anything."));
        return;
    }

    QStringList names;
    for (const Item* item : inventory.items())
        names << item->indefinite();
    context.console().println(QStringLiteral("You are carrying: %1.").arg(text::joinNatural(names)));
}

} // namespace sw
