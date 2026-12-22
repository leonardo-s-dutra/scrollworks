#include "core/Direction.h"

#include "util/TextUtils.h"

#include <QHash>

namespace sw {

std::optional<Direction> parseDirection(const QString& text)
{
    static const QHash<QString, Direction> table = {
        {QStringLiteral("north"), Direction::North}, {QStringLiteral("n"), Direction::North},
        {QStringLiteral("south"), Direction::South}, {QStringLiteral("s"), Direction::South},
        {QStringLiteral("east"), Direction::East},   {QStringLiteral("e"), Direction::East},
        {QStringLiteral("west"), Direction::West},   {QStringLiteral("w"), Direction::West},
        {QStringLiteral("up"), Direction::Up},       {QStringLiteral("u"), Direction::Up},
        {QStringLiteral("down"), Direction::Down},   {QStringLiteral("d"), Direction::Down},
    };

    const auto it = table.constFind(text::normalize(text));
    if (it == table.constEnd())
        return std::nullopt;
    return it.value();
}

QString toString(Direction direction)
{
    switch (direction) {
    case Direction::North: return QStringLiteral("north");
    case Direction::South: return QStringLiteral("south");
    case Direction::East:  return QStringLiteral("east");
    case Direction::West:  return QStringLiteral("west");
    case Direction::Up:    return QStringLiteral("up");
    case Direction::Down:  return QStringLiteral("down");
    }
    return {};
}

Direction opposite(Direction direction)
{
    switch (direction) {
    case Direction::North: return Direction::South;
    case Direction::South: return Direction::North;
    case Direction::East:  return Direction::West;
    case Direction::West:  return Direction::East;
    case Direction::Up:    return Direction::Down;
    case Direction::Down:  return Direction::Up;
    }
    return direction;
}

} // namespace sw
