#pragma once

#include "core/Entity.h"
#include "core/Exit.h"
#include "core/ItemContainer.h"

#include <QList>
#include <map>

namespace sw {

class Npc;

/// A vertex of the world graph.
///
/// - Owns its items (ItemContainer).
/// - References (without owning) NPCs and doors, which belong to the World.
/// - May be dark: without light, the player only sees darkDescription and
///   can't see the room's items/NPCs.
class Room : public Entity
{
public:
    using Entity::Entity;

    // --- Darkness ------------------------------------------------------------
    bool isDark() const { return m_dark; }
    void setDark(bool dark) { m_dark = dark; }
    QString darkDescription() const;
    void setDarkDescription(const QString& text) { m_darkDescription = text; }

    /// Lit if it isn't dark, if there's a lit light in the room, or if the
    /// observer carries one (carried = the observer's inventory).
    bool isLit(const ItemContainer& carried) const;

    // --- Exits (edges) -------------------------------------------------------
    /// false if there's already an exit in that direction.
    bool addExit(const Exit& exit);
    const Exit* exit(Direction direction) const;
    const std::map<Direction, Exit>& exits() const { return m_exits; }
    /// Finds a door by name ("door"), direction ("east") or both ("door east").
    Door* findDoor(const QString& query) const;

    // --- Contents ------------------------------------------------------------
    ItemContainer& items() { return m_items; }
    const ItemContainer& items() const { return m_items; }

    void addNpc(Npc* npc);
    bool removeNpc(Npc* npc);
    const QList<Npc*>& npcs() const { return m_npcs; }
    Npc* findNpc(const QString& query) const;

private:
    bool m_dark = false;
    QString m_darkDescription;
    std::map<Direction, Exit> m_exits;
    ItemContainer m_items;
    QList<Npc*> m_npcs;
};

} // namespace sw
