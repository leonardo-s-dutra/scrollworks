#pragma once

namespace sw {

class CommandRegistry;

/// Registers all of the engine's built-in commands.
void registerBuiltinCommands(CommandRegistry& registry);

} // namespace sw
