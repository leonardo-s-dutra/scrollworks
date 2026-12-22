#pragma once

#include "commands/Command.h"

namespace sw {

/// Starts a multiple-choice dialogue with an NPC.
class TalkCommand final : public Command
{
public:
    TalkCommand();
    void execute(GameContext& context, const ParsedCommand& command) override;
};

} // namespace sw
