#pragma once

#include "core/Entity.h"

namespace sw {

/// An object that lives in a room or in an inventory.
///
/// Specific behaviors (key, light source...) are subclasses that override the
/// virtual methods. New item types are registered in the ItemFactory so they
/// can be created from JSON.
class Item : public Entity
{
public:
    Item(QString id, QString name, QString description, bool takeable = true);

    /// Can it go into the inventory? (A candelabra fixed to a table can't.)
    bool isTakeable() const { return m_takeable; }
    void setTakeable(bool takeable) { m_takeable = takeable; }

    /// Scenery item: can be interacted with, but isn't listed under
    /// "You see here:" because the room description already mentions it.
    bool isScenery() const { return m_scenery; }
    void setScenery(bool scenery) { m_scenery = scenery; }

    /// Does this item light up its surroundings? (See LightSource.)
    virtual bool emitsLight() const { return false; }

    /// "use <item>" with no target.
    virtual ActionResult use();

private:
    bool m_takeable = true;
    bool m_scenery = false;
};

} // namespace sw
