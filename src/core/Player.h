#pragma once

#include "core/ItemContainer.h"

#include <QString>

namespace sw {

class Room;

/// The avatar controlled by the player: a position in the graph + inventory.
class Player
{
public:
    explicit Player(QString name = QStringLiteral("Adventurer"));

    const QString& name() const { return m_name; }

    Room* location() const { return m_location; }
    void moveTo(Room& room) { m_location = &room; }

    ItemContainer& inventory() { return m_inventory; }
    const ItemContainer& inventory() const { return m_inventory; }

    /// Can the player see the current room? (takes carried light into account)
    bool canSee() const;

private:
    QString m_name;
    Room* m_location = nullptr;
    ItemContainer m_inventory;
};

} // namespace sw
