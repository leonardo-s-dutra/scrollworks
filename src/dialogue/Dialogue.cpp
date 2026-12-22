#include "dialogue/Dialogue.h"

#include <utility>

namespace sw {

DialogueTree::DialogueTree(QString id, QString startNodeId)
    : m_id(std::move(id))
    , m_startNodeId(std::move(startNodeId))
{
}

bool DialogueTree::addNode(const DialogueNode& node)
{
    if (m_nodes.contains(node.id))
        return false;
    m_nodes.insert(node.id, node);
    return true;
}

const DialogueNode* DialogueTree::node(const QString& id) const
{
    const auto it = m_nodes.constFind(id);
    return it == m_nodes.constEnd() ? nullptr : &it.value();
}

} // namespace sw
