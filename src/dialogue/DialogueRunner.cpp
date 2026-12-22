#include "dialogue/DialogueRunner.h"

#include "core/Npc.h"
#include "dialogue/Dialogue.h"
#include "io/Console.h"
#include "util/TextUtils.h"

namespace sw {

DialogueRunner::DialogueRunner(IConsole& console)
    : m_console(console)
{
}

void DialogueRunner::run(const DialogueTree& tree, const Npc& npc)
{
    const QString speaker = text::capitalizeFirst(npc.name());
    const DialogueNode* node = tree.node(tree.startNodeId());

    while (node) {
        m_console.println();
        m_console.println(QStringLiteral("%1: \"%2\"").arg(speaker, node->text));
        if (node->isEnd())
            break;

        for (int i = 0; i < node->choices.size(); ++i)
            m_console.println(QStringLiteral("  %1) %2").arg(i + 1).arg(node->choices[i].text));
        m_console.println(QStringLiteral("  0) End conversation"));

        const auto index = askChoice(node->choices.size());
        if (!index)
            break;

        const DialogueChoice& choice = node->choices[*index];
        m_console.println(QStringLiteral("You: \"%1\"").arg(choice.text));
        if (choice.nextNodeId.isEmpty())
            break;
        node = tree.node(choice.nextNodeId);
    }

    m_console.println(QStringLiteral("(End of conversation)"));
}

std::optional<int> DialogueRunner::askChoice(int count)
{
    while (true) {
        const auto line = m_console.readLine(QStringLiteral("Choice: "));
        if (!line)
            return std::nullopt; // EOF

        bool ok = false;
        const int value = line->trimmed().toInt(&ok);
        if (ok && value == 0)
            return std::nullopt;
        if (ok && value >= 1 && value <= count)
            return value - 1;

        m_console.println(QStringLiteral("Enter a number between 0 and %1.").arg(count));
    }
}

} // namespace sw
