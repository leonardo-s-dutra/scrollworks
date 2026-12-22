#include "core/LightSource.h"

#include <utility>

namespace sw {

LightSource::LightSource(QString id, QString name, QString description, bool lit, bool needsIgniter)
    : Item(std::move(id), std::move(name), std::move(description))
    , m_lit(lit)
    , m_needsIgniter(needsIgniter)
{
}

ActionResult LightSource::ignite()
{
    if (m_lit)
        return ActionResult::fail(QStringLiteral("%1 is already lit.").arg(definite(true)));
    if (m_needsIgniter)
        return ActionResult::fail(QStringLiteral("You need a flame to light %1.").arg(definite()));

    m_lit = true;
    return ActionResult::ok(QStringLiteral("You light %1.").arg(definite()));
}

ActionResult LightSource::igniteWith(const Item& source)
{
    if (m_lit)
        return ActionResult::fail(QStringLiteral("%1 is already lit.").arg(definite(true)));
    if (!source.emitsLight())
        return ActionResult::fail(QStringLiteral("%1 gives off no fire.").arg(source.definite(true)));

    m_lit = true;
    return ActionResult::ok(QStringLiteral("You light %1 with %2.").arg(definite(), source.definite()));
}

ActionResult LightSource::extinguish()
{
    if (!m_lit)
        return ActionResult::fail(QStringLiteral("%1 isn't lit.").arg(definite(true)));
    m_lit = false;
    return ActionResult::ok(QStringLiteral("You put out %1.").arg(definite()));
}

ActionResult LightSource::use()
{
    return ignite();
}

ActionResult LightSource::onItemUsed(Item& item)
{
    // Fire spreads: "use torch on fireplace" lights the torch.
    if (auto* other = dynamic_cast<LightSource*>(&item); other && m_lit && !other->isLit())
        return other->igniteWith(*this);
    return igniteWith(item);
}

QString LightSource::examine() const
{
    return QStringLiteral("%1 It is %2.").arg(Item::examine(), m_lit ? QStringLiteral("lit")
                                                                      : QStringLiteral("not lit"));
}

} // namespace sw
