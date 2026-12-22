#include "commands/ItemCommands.h"

#include "core/LightSource.h"
#include "core/Player.h"
#include "core/Room.h"
#include "engine/GameContext.h"
#include "io/Console.h"

namespace sw {

// --- take -----------------------------------------------------------------

TakeCommand::TakeCommand()
    : Command({QStringLiteral("take"), QStringLiteral("get"), QStringLiteral("grab")},
              QStringLiteral("take <item>"),
              QStringLiteral("Puts an item in your inventory."))
{
}

void TakeCommand::execute(GameContext& context, const ParsedCommand& command)
{
    IConsole& console = context.console();
    if (command.directObject.isEmpty()) {
        console.println(QStringLiteral("Take what?"));
        return;
    }

    const Scope scope = context.scope();
    if (scope.findCarried(command.directObject)) {
        console.println(QStringLiteral("You're already carrying that."));
        return;
    }

    Item* item = scope.findInRoom(command.directObject);
    if (!item) {
        reportNotFound(context, command.directObject);
        return;
    }
    if (!item->isTakeable()) {
        console.println(QStringLiteral("You can't take %1.").arg(item->definite()));
        return;
    }

    Player& player = context.player();
    player.inventory().add(player.location()->items().take(*item));
    console.println(QStringLiteral("You take %1.").arg(item->definite()));
}

// --- drop -----------------------------------------------------------------

DropCommand::DropCommand()
    : Command({QStringLiteral("drop"), QStringLiteral("discard")},
              QStringLiteral("drop <item>"),
              QStringLiteral("Leaves an item from your inventory in the room."))
{
}

void DropCommand::execute(GameContext& context, const ParsedCommand& command)
{
    IConsole& console = context.console();
    if (command.directObject.isEmpty()) {
        console.println(QStringLiteral("Drop what?"));
        return;
    }

    Item* item = context.scope().findCarried(command.directObject);
    if (!item) {
        console.println(QStringLiteral("You aren't carrying \"%1\".").arg(command.directObject));
        return;
    }

    Player& player = context.player();
    player.location()->items().add(player.inventory().take(*item));
    console.println(QStringLiteral("You drop %1.").arg(item->definite()));
}

// --- use ------------------------------------------------------------------

UseCommand::UseCommand()
    : Command({QStringLiteral("use")},
              QStringLiteral("use <item> [on <target>]"),
              QStringLiteral("Uses an item, alone or on something (e.g. use key on door)."))
{
}

void UseCommand::execute(GameContext& context, const ParsedCommand& command)
{
    IConsole& console = context.console();
    if (command.directObject.isEmpty()) {
        console.println(QStringLiteral("Use what?"));
        return;
    }

    const Scope scope = context.scope();
    Item* item = scope.findItem(command.directObject);
    if (!item) {
        reportNotFound(context, command.directObject);
        return;
    }

    if (command.indirectObject.isEmpty()) {
        console.println(item->use().message);
        return;
    }

    Entity* target = scope.findAny(command.indirectObject);
    if (!target) {
        reportNotFound(context, command.indirectObject);
        return;
    }
    if (target == item) {
        console.println(QStringLiteral("You can't use something on itself."));
        return;
    }

    console.println(target->onItemUsed(*item).message);
}

// --- light ----------------------------------------------------------------

namespace {

/// Finds a LightSource within reach, or explains why it can't.
LightSource* findLight(GameContext& context, const QString& query, bool& notFound)
{
    notFound = false;
    Item* item = context.scope().findItem(query);
    if (!item) {
        notFound = true;
        return nullptr;
    }
    auto* light = dynamic_cast<LightSource*>(item);
    if (!light)
        context.console().println(QStringLiteral("You can't light or extinguish %1.").arg(item->definite()));
    return light;
}

} // namespace

LightCommand::LightCommand()
    : Command({QStringLiteral("light"), QStringLiteral("ignite"), QStringLiteral("burn")},
              QStringLiteral("light <item> [with <fire>]"),
              QStringLiteral("Lights a torch, candle, candelabra..."))
{
}

void LightCommand::execute(GameContext& context, const ParsedCommand& command)
{
    IConsole& console = context.console();
    if (command.directObject.isEmpty()) {
        console.println(QStringLiteral("Light what?"));
        return;
    }

    bool notFound = false;
    LightSource* light = findLight(context, command.directObject, notFound);
    if (notFound)
        reportNotFound(context, command.directObject);
    if (!light)
        return;

    if (command.indirectObject.isEmpty()) {
        console.println(light->ignite().message);
        return;
    }

    Item* source = context.scope().findItem(command.indirectObject);
    if (!source) {
        reportNotFound(context, command.indirectObject);
        return;
    }
    console.println(light->igniteWith(*source).message);
}

// --- extinguish -----------------------------------------------------------

ExtinguishCommand::ExtinguishCommand()
    : Command({QStringLiteral("extinguish"), QStringLiteral("snuff"), QStringLiteral("douse")},
              QStringLiteral("extinguish <item>"),
              QStringLiteral("Puts out a light source."))
{
}

void ExtinguishCommand::execute(GameContext& context, const ParsedCommand& command)
{
    if (command.directObject.isEmpty()) {
        context.console().println(QStringLiteral("Extinguish what?"));
        return;
    }

    bool notFound = false;
    LightSource* light = findLight(context, command.directObject, notFound);
    if (notFound)
        reportNotFound(context, command.directObject);
    if (light)
        context.console().println(light->extinguish().message);
}

} // namespace sw
