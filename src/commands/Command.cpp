#include "commands/Command.h"

#include "core/Player.h"
#include "engine/GameContext.h"
#include "io/Console.h"

#include <utility>

namespace sw {

Command::Command(QStringList verbs, QString usage, QString summary)
    : m_verbs(std::move(verbs))
    , m_usage(std::move(usage))
    , m_summary(std::move(summary))
{
}

void Command::reportNotFound(GameContext& context, const QString& what)
{
    if (!context.player().canSee())
        context.console().println(QStringLiteral("It's too dark to find \"%1\".").arg(what));
    else
        context.console().println(QStringLiteral("You don't see \"%1\" here.").arg(what));
}

} // namespace sw
