#pragma once

#include "commands/CommandParser.h"

#include <QString>
#include <QStringList>

namespace sw {

class GameContext;

/// Command pattern: every game verb is an object with execute().
///
/// To create a new command:
///   1. Derive from Command, passing verbs/usage/summary to the base constructor.
///   2. Implement execute().
///   3. Register it in registerBuiltinCommands() (or at runtime via Game::commands()).
class Command
{
public:
    /// verbs: the first one is the canonical name; the rest are synonyms.
    Command(QStringList verbs, QString usage, QString summary);
    virtual ~Command() = default;

    Command(const Command&) = delete;
    Command& operator=(const Command&) = delete;

    const QStringList& verbs() const { return m_verbs; }
    const QString& usage() const { return m_usage; }
    const QString& summary() const { return m_summary; }

    virtual void execute(GameContext& context, const ParsedCommand& command) = 0;

protected:
    /// Standard "not found" message, aware of darkness.
    static void reportNotFound(GameContext& context, const QString& what);

private:
    QStringList m_verbs;
    QString m_usage;
    QString m_summary;
};

} // namespace sw
