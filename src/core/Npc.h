#pragma once

#include "core/Entity.h"
#include "core/ItemContainer.h"

namespace sw {

/// A non-player character.
///
/// For now: identity, description, a dialogue and an inventory.
/// Natural extension points: state/mood, movement routines, reacting to
/// items (by overriding onItemUsed), combat attributes...
class Npc : public Entity
{
public:
    using Entity::Entity;

    const QString& dialogueId() const { return m_dialogueId; }
    void setDialogueId(const QString& id) { m_dialogueId = id; }
    bool canTalk() const { return !m_dialogueId.isEmpty(); }

    ItemContainer& inventory() { return m_inventory; }
    const ItemContainer& inventory() const { return m_inventory; }

private:
    QString m_dialogueId;
    ItemContainer m_inventory;
};

} // namespace sw
