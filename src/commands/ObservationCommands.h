#pragma once

#include "commands/Command.h"

namespace sw {

/// "look" describes the room; "look <something>" examines it.
class LookCommand final : public Command
{
public:
    LookCommand();
    void execute(GameContext& context, const ParsedCommand& command) override;
};

class InventoryCommand final : public Command
{
public:
    InventoryCommand();
    void execute(GameContext& context, const ParsedCommand& command) override;
};

} // namespace sw
