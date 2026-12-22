#include "loader/WorldLoader.h"

#include "core/World.h"
#include "loader/JsonHelpers.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonParseError>

namespace sw {

using json::requireString;

namespace {

void setError(QString* target, const QString& message)
{
    if (target)
        *target = message;
}

QJsonArray arrayOf(const QJsonObject& object, const char* key)
{
    return object.value(QLatin1String(key)).toArray();
}

} // namespace

std::unique_ptr<World> WorldLoader::loadFromFile(const QString& path, QString* errorMessage) const
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        setError(errorMessage, QStringLiteral("Could not open \"%1\": %2").arg(path, file.errorString()));
        return nullptr;
    }
    return loadFromJson(file.readAll(), errorMessage);
}

std::unique_ptr<World> WorldLoader::loadFromJson(const QByteArray& json, QString* errorMessage) const
{
    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(json, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        setError(errorMessage, QStringLiteral("Invalid JSON (offset %1): %2")
                                   .arg(parseError.offset).arg(parseError.errorString()));
        return nullptr;
    }
    if (!document.isObject()) {
        setError(errorMessage, QStringLiteral("The root of a world file must be a JSON object."));
        return nullptr;
    }

    try {
        return build(document.object());
    } catch (const json::LoadError& error) {
        setError(errorMessage, error.message);
        return nullptr;
    }
}

std::unique_ptr<World> WorldLoader::build(const QJsonObject& root) const
{
    auto world = std::make_unique<World>();
    world->setTitle(root.value(QStringLiteral("title")).toString());
    world->setIntro(root.value(QStringLiteral("intro")).toString());

    // Order matters: rooms reference doors and NPCs; NPCs reference dialogues.
    loadDialogues(*world, arrayOf(root, "dialogues"));
    loadDoors(*world, arrayOf(root, "doors"));
    loadNpcs(*world, arrayOf(root, "npcs"));
    loadRooms(*world, arrayOf(root, "rooms"));
    connectRooms(*world, arrayOf(root, "rooms"));

    const QString startRoom = requireString(root, QStringLiteral("startRoom"), QStringLiteral("World"));
    if (!world->room(startRoom))
        json::fail(QStringLiteral("Start room \"%1\" does not exist.").arg(startRoom));
    world->setStartRoomId(startRoom);

    return world;
}

void WorldLoader::loadDialogues(World& world, const QJsonArray& array) const
{
    for (const QJsonValue& value : array) {
        const QJsonObject object = value.toObject();
        const QString id = requireString(object, QStringLiteral("id"), QStringLiteral("Dialogue"));
        const QString context = QStringLiteral("Dialogue \"%1\"").arg(id);

        auto tree = std::make_unique<DialogueTree>(id, requireString(object, QStringLiteral("start"), context));

        for (const QJsonValue& nodeValue : arrayOf(object, "nodes")) {
            const QJsonObject nodeObject = nodeValue.toObject();
            DialogueNode node;
            node.id = requireString(nodeObject, QStringLiteral("id"), context);
            node.text = requireString(nodeObject, QStringLiteral("text"), context + QStringLiteral(", node \"%1\"").arg(node.id));
            for (const QJsonValue& choiceValue : arrayOf(nodeObject, "choices")) {
                const QJsonObject choiceObject = choiceValue.toObject();
                node.choices.append({requireString(choiceObject, QStringLiteral("text"), context),
                                     choiceObject.value(QStringLiteral("next")).toString()});
            }
            if (!tree->addNode(node))
                json::fail(QStringLiteral("%1: duplicate node \"%2\".").arg(context, node.id));
        }

        // Validate the edges of the dialogue graph.
        if (!tree->node(tree->startNodeId()))
            json::fail(QStringLiteral("%1: start node \"%2\" does not exist.").arg(context, tree->startNodeId()));
        for (const DialogueNode& node : tree->nodes()) {
            for (const DialogueChoice& choice : node.choices) {
                if (!choice.nextNodeId.isEmpty() && !tree->node(choice.nextNodeId))
                    json::fail(QStringLiteral("%1: node \"%2\" points to \"%3\", which does not exist.")
                                   .arg(context, node.id, choice.nextNodeId));
            }
        }

        if (!world.addDialogue(std::move(tree)))
            json::fail(QStringLiteral("Duplicate %1.").arg(context));
    }
}

void WorldLoader::loadDoors(World& world, const QJsonArray& array) const
{
    for (const QJsonValue& value : array) {
        const QJsonObject object = value.toObject();
        const QString id = requireString(object, QStringLiteral("id"), QStringLiteral("Door"));
        const QString context = QStringLiteral("Door \"%1\"").arg(id);

        auto door = std::make_unique<Door>(id,
                                           requireString(object, QStringLiteral("name"), context),
                                           object.value(QStringLiteral("description")).toString(),
                                           object.value(QStringLiteral("keyId")).toString());
        json::applyEntityFields(*door, object);
        door->setOpen(object.value(QStringLiteral("open")).toBool(false));
        door->setLocked(object.value(QStringLiteral("locked")).toBool(false));

        if (door->isOpen() && door->isLocked())
            json::fail(QStringLiteral("%1: cannot be open and locked at the same time.").arg(context));
        if (!world.addDoor(std::move(door)))
            json::fail(QStringLiteral("Duplicate %1.").arg(context));
    }
}

void WorldLoader::loadNpcs(World& world, const QJsonArray& array) const
{
    for (const QJsonValue& value : array) {
        const QJsonObject object = value.toObject();
        const QString id = requireString(object, QStringLiteral("id"), QStringLiteral("NPC"));
        const QString context = QStringLiteral("NPC \"%1\"").arg(id);

        auto npc = std::make_unique<Npc>(id,
                                         requireString(object, QStringLiteral("name"), context),
                                         object.value(QStringLiteral("description")).toString());
        json::applyEntityFields(*npc, object);

        const QString dialogueId = object.value(QStringLiteral("dialogue")).toString();
        if (!dialogueId.isEmpty() && !world.dialogue(dialogueId))
            json::fail(QStringLiteral("%1: dialogue \"%2\" does not exist.").arg(context, dialogueId));
        npc->setDialogueId(dialogueId);

        for (const QJsonValue& item : arrayOf(object, "items"))
            npc->inventory().add(m_itemFactory.create(item.toObject()));

        if (!world.addNpc(std::move(npc)))
            json::fail(QStringLiteral("Duplicate %1.").arg(context));
    }
}

void WorldLoader::loadRooms(World& world, const QJsonArray& array) const
{
    // First pass: create the vertices (rooms) with their items.
    for (const QJsonValue& value : array) {
        const QJsonObject object = value.toObject();
        const QString id = requireString(object, QStringLiteral("id"), QStringLiteral("Room"));
        const QString context = QStringLiteral("Room \"%1\"").arg(id);

        auto room = std::make_unique<Room>(id,
                                           requireString(object, QStringLiteral("name"), context),
                                           object.value(QStringLiteral("description")).toString());
        json::applyEntityFields(*room, object);
        room->setDark(object.value(QStringLiteral("dark")).toBool(false));
        room->setDarkDescription(object.value(QStringLiteral("darkDescription")).toString());

        for (const QJsonValue& item : arrayOf(object, "items"))
            room->items().add(m_itemFactory.create(item.toObject()));

        if (!world.addRoom(std::move(room)))
            json::fail(QStringLiteral("Duplicate %1.").arg(context));
    }
}

void WorldLoader::connectRooms(World& world, const QJsonArray& array) const
{
    // Second pass: create the edges (exits) and place the NPCs, now that
    // every room exists.
    for (const QJsonValue& value : array) {
        const QJsonObject object = value.toObject();
        Room* room = world.room(object.value(QStringLiteral("id")).toString());
        const QString context = QStringLiteral("Room \"%1\"").arg(room->id());

        for (const QJsonValue& exitValue : arrayOf(object, "exits")) {
            const QJsonObject exitObject = exitValue.toObject();

            const QString directionText = requireString(exitObject, QStringLiteral("direction"), context);
            const auto direction = parseDirection(directionText);
            if (!direction)
                json::fail(QStringLiteral("%1: invalid direction \"%2\".").arg(context, directionText));

            const QString targetId = requireString(exitObject, QStringLiteral("to"), context);
            Room* target = world.room(targetId);
            if (!target)
                json::fail(QStringLiteral("%1: exit leads to unknown room \"%2\".").arg(context, targetId));

            Door* door = nullptr;
            const QString doorId = exitObject.value(QStringLiteral("door")).toString();
            if (!doorId.isEmpty() && !(door = world.door(doorId)))
                json::fail(QStringLiteral("%1: unknown door \"%2\".").arg(context, doorId));

            if (!room->addExit(Exit{*direction, target, door}))
                json::fail(QStringLiteral("%1: more than one exit to the %2.").arg(context, toString(*direction)));
        }

        for (const QJsonValue& npcValue : arrayOf(object, "npcs")) {
            const QString npcId = npcValue.toString();
            Npc* npc = world.npc(npcId);
            if (!npc)
                json::fail(QStringLiteral("%1: unknown NPC \"%2\".").arg(context, npcId));
            room->addNpc(npc);
        }
    }
}

} // namespace sw
