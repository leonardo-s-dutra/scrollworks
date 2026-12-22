#pragma once

#include <QHash>
#include <QList>
#include <QString>

namespace sw {

/// A line the player can choose to say.
struct DialogueChoice
{
    QString text;
    QString nextNodeId; ///< empty = ends the conversation
    // Future: a condition (has item, world flag) and effects (give item, set flag).
};

/// One "moment" of the conversation: what the NPC says + possible replies.
struct DialogueNode
{
    QString id;
    QString text;
    QList<DialogueChoice> choices;

    bool isEnd() const { return choices.isEmpty(); }
};

/// A dialogue graph (nodes linked by choices), identified by id and
/// referenced by NPCs.
class DialogueTree
{
public:
    DialogueTree(QString id, QString startNodeId);

    const QString& id() const { return m_id; }
    const QString& startNodeId() const { return m_startNodeId; }

    /// false if a node with the same id already exists.
    bool addNode(const DialogueNode& node);
    const DialogueNode* node(const QString& id) const;
    QList<DialogueNode> nodes() const { return m_nodes.values(); }

private:
    QString m_id;
    QString m_startNodeId;
    QHash<QString, DialogueNode> m_nodes;
};

} // namespace sw
