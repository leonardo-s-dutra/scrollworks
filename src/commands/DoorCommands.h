#pragma once

#include "commands/Command.h"

namespace sw {

class OpenCommand final : public Command
{
public:
    OpenCommand();
    void execute(GameContext& context, const ParsedCommand& command) override;
};

class CloseCommand final : public Command
{
public:
    CloseCommand();
    void execute(GameContext& context, const ParsedCommand& command) override;
};

} // namespace sw
