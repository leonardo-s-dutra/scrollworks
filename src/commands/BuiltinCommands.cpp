#include "commands/BuiltinCommands.h"

#include "commands/CommandRegistry.h"
#include "commands/DoorCommands.h"
#include "commands/ItemCommands.h"
#include "commands/MovementCommands.h"
#include "commands/ObservationCommands.h"
#include "commands/SocialCommands.h"
#include "commands/SystemCommands.h"

namespace sw {

void registerBuiltinCommands(CommandRegistry& registry)
{
    // Registration order is the order shown in the help.
    registry.add(std::make_unique<LookCommand>());
    registry.add(std::make_unique<GoCommand>());
    registry.add(std::make_unique<TakeCommand>());
    registry.add(std::make_unique<DropCommand>());
    registry.add(std::make_unique<InventoryCommand>());
    registry.add(std::make_unique<UseCommand>());
    registry.add(std::make_unique<LightCommand>());
    registry.add(std::make_unique<ExtinguishCommand>());
    registry.add(std::make_unique<OpenCommand>());
    registry.add(std::make_unique<CloseCommand>());
    registry.add(std::make_unique<TalkCommand>());
    registry.add(std::make_unique<HelpCommand>(registry));
    registry.add(std::make_unique<QuitCommand>());
}

} // namespace sw
