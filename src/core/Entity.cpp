#include "core/Entity.h"

#include "core/Item.h"
#include "util/TextUtils.h"

#include <algorithm>
#include <utility>

namespace sw {

Entity::Entity(QString id, QString name, QString description)
    : m_id(std::move(id))
    , m_name(std::move(name))
    , m_description(std::move(description))
{
}

void Entity::addAlias(const QString& alias)
{
    if (!alias.trimmed().isEmpty())
        m_aliases.append(alias);
}

QString Entity::definite(bool capitalized) const
{
    const QString text = QStringLiteral("the ") + m_name;
    return capitalized ? text::capitalizeFirst(text) : text;
}

QString Entity::indefinite() const
{
    if (!m_indefiniteArticle.isEmpty())
        return m_indefiniteArticle + QLatin1Char(' ') + m_name;

    const QString first = text::normalize(m_name.left(1));
    const bool vowel = !first.isEmpty() && QStringLiteral("aeiou").contains(first);
    return (vowel ? QStringLiteral("an ") : QStringLiteral("a ")) + m_name;
}

bool Entity::matches(const QString& query) const
{
    const QString q = text::normalize(query);
    if (q.isEmpty())
        return false;

    const auto test = [&q](const QString& candidate) {
        const QString c = text::normalize(candidate);
        return c == q || c.startsWith(q + QLatin1Char(' '));
    };

    if (test(m_name) || test(QString(m_id).replace(QLatin1Char('_'), QLatin1Char(' '))))
        return true;
    return std::any_of(m_aliases.cbegin(), m_aliases.cend(), test);
}

QString Entity::examine() const
{
    return m_description.isEmpty() ? QStringLiteral("You notice nothing special.")
                                   : m_description;
}

ActionResult Entity::onItemUsed(Item& item)
{
    return ActionResult::fail(
        QStringLiteral("Using %1 on %2 has no effect.").arg(item.definite(), definite()));
}

} // namespace sw
