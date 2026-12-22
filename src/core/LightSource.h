#pragma once

#include "core/Item.h"

namespace sw {

/// Something that can be lit and, while lit, lights up dark rooms:
/// torch, candle, candelabra, fireplace...
///
/// - needsIgniter: requires another flame to be lit (torch in the fireplace).
/// - Fixed ones (takeable = false) light the room they're in; carried ones
///   light every room the player walks into.
class LightSource : public Item
{
public:
    LightSource(QString id, QString name, QString description,
                bool lit = false, bool needsIgniter = false);

    bool isLit() const { return m_lit; }
    bool needsIgniter() const { return m_needsIgniter; }

    bool emitsLight() const override { return m_lit; }

    /// Light it without a tool (only works if !needsIgniter).
    ActionResult ignite();
    /// Light it using another source of fire.
    ActionResult igniteWith(const Item& source);
    ActionResult extinguish();

    ActionResult use() override;
    /// "use torch on fireplace": if this flame is lit, it passes the fire to
    /// the item being used; otherwise it tries to light itself with that item.
    ActionResult onItemUsed(Item& item) override;
    QString examine() const override;

private:
    bool m_lit;
    bool m_needsIgniter;
};

} // namespace sw
