#pragma once

#include "loader/ItemFactory.h"

#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QString>
#include <memory>

namespace sw {

class World;

/// Builds a World from a JSON file (format: see examples/forgotten-manor.json).
///
/// Loading validates every reference (target rooms, doors, NPCs, dialogue
/// nodes) so authoring mistakes show up at startup rather than in the middle
/// of a playthrough.
class WorldLoader
{
public:
    /// On failure returns nullptr and fills errorMessage (if provided).
    std::unique_ptr<World> loadFromFile(const QString& path, QString* errorMessage = nullptr) const;
    std::unique_ptr<World> loadFromJson(const QByteArray& json, QString* errorMessage = nullptr) const;

    /// Lets callers register new item types before loading.
    ItemFactory& itemFactory() { return m_itemFactory; }

private:
    std::unique_ptr<World> build(const QJsonObject& root) const;
    void loadDialogues(World& world, const QJsonArray& array) const;
    void loadDoors(World& world, const QJsonArray& array) const;
    void loadNpcs(World& world, const QJsonArray& array) const;
    void loadRooms(World& world, const QJsonArray& array) const;
    void connectRooms(World& world, const QJsonArray& array) const;

    ItemFactory m_itemFactory;
};

} // namespace sw
