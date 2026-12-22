#pragma once

#include <optional>

namespace sw {

class DialogueTree;
class IConsole;
class Npc;

/// Runs an interactive conversation in the terminal: shows the NPC's line,
/// numbers the choices and follows the graph until the end (or until the
/// player leaves with 0).
class DialogueRunner
{
public:
    explicit DialogueRunner(IConsole& console);

    void run(const DialogueTree& tree, const Npc& npc);

private:
    /// Index (0-based) of the chosen reply, or nullopt to leave.
    std::optional<int> askChoice(int count);

    IConsole& m_console;
};

} // namespace sw
