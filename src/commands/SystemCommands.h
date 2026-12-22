#pragma once

#include "commands/Command.h"

namespace sw {

class CommandRegistry;

class HelpCommand final : public Command
{
public:
    explicit HelpCommand(const CommandRegistry& registry);
    void execute(GameContext& context, const ParsedCommand& command) override;

private:
    const CommandRegistry& m_registry;
};

class QuitCommand final : public Command
{
public:
    QuitCommand();
    void execute(GameContext& context, const ParsedCommand& command) override;
};

} // namespace sw
