#pragma once

#include "commands/Command.h"

namespace sw {

/// Walks along an edge of the graph: "go north" (or just "north" / "n").
class GoCommand final : public Command
{
public:
    GoCommand();
    void execute(GameContext& context, const ParsedCommand& command) override;
};

} // namespace sw
