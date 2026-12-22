#pragma once

#include <QString>
#include <QStringList>

/// Text helpers used by the parser and by presentation code.
namespace sw::text {

/// Lowercase, accent-free, with simplified whitespace ("  Café  " -> "cafe").
/// Every comparison between player input and world names goes through this.
QString normalize(const QString& input);

/// normalize() + split into words.
QStringList tokenize(const QString& input);

/// "torch" -> "Torch"
QString capitalizeFirst(const QString& input);

/// {"a", "b", "c"} -> "a, b, and c"
QString joinNatural(const QStringList& items);

} // namespace sw::text
