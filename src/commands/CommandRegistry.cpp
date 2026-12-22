#include "commands/CommandRegistry.h"

#include "util/TextUtils.h"

#include <QDebug>

namespace sw {

void CommandRegistry::add(std::unique_ptr<Command> command)
{
    if (!command)
        return;

    for (const QString& verb : command->verbs()) {
        const QString key = text::normalize(verb);
        if (m_byVerb.contains(key))
            qWarning() << "Duplicate verb, the previous definition will be overridden:" << key;
        m_byVerb.insert(key, command.get());
    }
    m_commands.push_back(std::move(command));
}

Command* CommandRegistry::find(const QString& verb) const
{
    return m_byVerb.value(text::normalize(verb), nullptr);
}

} // namespace sw
