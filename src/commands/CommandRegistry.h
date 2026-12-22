#pragma once

#include "commands/Command.h"

#include <QHash>
#include <memory>
#include <vector>

namespace sw {

/// Owner of the commands and verb -> command index.
class CommandRegistry
{
public:
    void add(std::unique_ptr<Command> command);

    /// Looks up by (normalized) verb; nullptr if unknown.
    Command* find(const QString& verb) const;

    const std::vector<std::unique_ptr<Command>>& commands() const { return m_commands; }

private:
    std::vector<std::unique_ptr<Command>> m_commands;
    QHash<QString, Command*> m_byVerb;
};

} // namespace sw
