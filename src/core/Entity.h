#pragma once

#include "core/ActionResult.h"

#include <QString>
#include <QStringList>

namespace sw {

class Item;

/// Base of everything that exists in the world and can be referred to by the
/// player: rooms, items, doors, NPCs.
///
/// Entities have identity, so they are neither copyable nor movable (this
/// prevents slicing and dangling pointers). They live in std::unique_ptr and
/// are referenced by pointer/reference.
class Entity
{
public:
    Entity(QString id, QString name, QString description);
    virtual ~Entity() = default;

    Entity(const Entity&) = delete;
    Entity& operator=(const Entity&) = delete;
    Entity(Entity&&) = delete;
    Entity& operator=(Entity&&) = delete;

    const QString& id() const { return m_id; }
    const QString& name() const { return m_name; }
    const QString& description() const { return m_description; }
    void setDescription(const QString& description) { m_description = description; }

    const QStringList& aliases() const { return m_aliases; }
    void addAlias(const QString& alias);

    // --- Grammar helpers ----------------------------------------------------
    /// Overrides the automatic "a"/"an" (e.g. "some" for "some water").
    void setIndefiniteArticle(const QString& article) { m_indefiniteArticle = article; }
    /// "the torch" (optionally capitalized: "The torch").
    QString definite(bool capitalized = false) const;
    /// "a torch" / "an iron key"
    QString indefinite() const;

    /// Does the player's text refer to this entity?
    /// Compares (ignoring accents/case) against name, aliases and id; also
    /// accepts the start of the name ("iron" matches "iron key").
    bool matches(const QString& query) const;

    /// Text shown when examined. Subclasses append state (lit, open...).
    virtual QString examine() const;

    /// Called when the player does "use <item> on <this entity>".
    /// This is the central extension point for interactions: Door reacts to
    /// keys, LightSource reacts to fire, an NPC could react to gifts, etc.
    virtual ActionResult onItemUsed(Item& item);

private:
    QString m_id;
    QString m_name;
    QString m_description;
    QStringList m_aliases;
    QString m_indefiniteArticle; ///< empty = automatic "a"/"an"
};

} // namespace sw
