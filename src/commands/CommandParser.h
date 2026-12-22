#pragma once

#include <QString>

namespace sw {

/// The player's sentence broken into: VERB [OBJECT] [PREPOSITION INDIRECT-OBJECT]
///
///   "use the key on the door"      -> verb=use, direct=key, prep=on, indirect=door
///   "light torch with fireplace"   -> verb=light, direct=torch, prep=with, indirect=fireplace
///   "talk to the old man"          -> verb=talk, direct=old man
///
/// All fields come already normalized (lowercase, no accents).
struct ParsedCommand
{
    QString raw;
    QString verb;
    QString directObject;
    QString preposition;
    QString indirectObject;

    bool isEmpty() const { return verb.isEmpty(); }
};

/// A simple, stateless parser.
/// Strips articles and splits the objects at the first preposition.
class CommandParser
{
public:
    ParsedCommand parse(const QString& line) const;

    static bool isArticle(const QString& word);
    static bool isPreposition(const QString& word);
};

} // namespace sw
