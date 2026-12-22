#pragma once

#include <QString>
#include <optional>

namespace sw {

enum class Direction { North, South, East, West, Up, Down };

/// Converts player input ("north", "n"...) into a Direction.
std::optional<Direction> parseDirection(const QString& text);

/// Display name ("north").
QString toString(Direction direction);

/// Opposite direction (north <-> south). Useful for two-way connections.
Direction opposite(Direction direction);

} // namespace sw
