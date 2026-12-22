#pragma once

#include "commands/Command.h"

namespace sw {

class TakeCommand final : public Command
{
public:
    TakeCommand();
    void execute(GameContext& context, const ParsedCommand& command) override;
};

class DropCommand final : public Command
{
public:
    DropCommand();
    void execute(GameContext& context, const ParsedCommand& command) override;
};

/// "use <item>" or "use <item> on <target>" (delegating to Entity::onItemUsed).
class UseCommand final : public Command
{
public:
    UseCommand();
    void execute(GameContext& context, const ParsedCommand& command) override;
};

/// "light <light source>" or "light <light source> with <fire>".
class LightCommand final : public Command
{
public:
    LightCommand();
    void execute(GameContext& context, const ParsedCommand& command) override;
};

class ExtinguishCommand final : public Command
{
public:
    ExtinguishCommand();
    void execute(GameContext& context, const ParsedCommand& command) override;
};

} // namespace sw
