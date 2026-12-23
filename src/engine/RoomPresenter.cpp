#include "engine/RoomPresenter.h"

#include "core/Npc.h"
#include "core/Player.h"
#include "core/Room.h"
#include "util/TextUtils.h"

#include <QStringList>

namespace sw {

QString RoomPresenter::describe(const Room& room, const Player& observer)
{
    QStringList lines;
    lines << QStringLiteral("==== %1 ====").arg(room.name());

    if (!room.isLit(observer.inventory())) {
        lines << QString() << room.darkDescription();
        return lines.join(QLatin1Char('\n'));
    }

    // Blank line before and after the description.
    if (!room.description().isEmpty())
        lines << QString() << room.description() << QString();

    // Items
    QStringList visibleItems;
    for (const Item* item : room.items().items()) {
        if (!item->isScenery())
            visibleItems << item->indefinite();
    }
    if (!visibleItems.isEmpty())
        lines << QStringLiteral("You see here: %1.").arg(text::joinNatural(visibleItems));

    // NPCs
    QStringList npcs;
    for (const Npc* npc : room.npcs())
        npcs << npc->definite();
    if (npcs.size() == 1)
        lines << QStringLiteral("%1 is here.").arg(text::capitalizeFirst(npcs.first()));
    else if (npcs.size() > 1)
        lines << QStringLiteral("%1 are here.").arg(text::capitalizeFirst(text::joinNatural(npcs)));

    // Exits
    QStringList exits;
    for (const auto& [direction, exit] : room.exits()) {
        QString entry = toString(direction);
        if (exit.door) {
            const Door& door = *exit.door;
            entry += QStringLiteral(" (%1, %2)").arg(door.name(), door.isOpen() ? QStringLiteral("open")
                                                                                : QStringLiteral("closed"));
        }
        exits << entry;
    }
    lines << (exits.isEmpty() ? QStringLiteral("There are no visible exits.")
                              : QStringLiteral("Exits: %1.").arg(exits.join(QStringLiteral(", "))));

    return lines.join(QLatin1Char('\n'));
}

} // namespace sw
