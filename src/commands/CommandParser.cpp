#include "commands/CommandParser.h"

#include "util/TextUtils.h"

#include <QSet>
#include <QStringList>

namespace sw {

bool CommandParser::isArticle(const QString& word)
{
    static const QSet<QString> articles = {
        QStringLiteral("the"), QStringLiteral("a"), QStringLiteral("an"), QStringLiteral("some"),
    };
    return articles.contains(word);
}

bool CommandParser::isPreposition(const QString& word)
{
    // "of" is left out on purpose: it is part of names ("bottle of wine").
    static const QSet<QString> prepositions = {
        QStringLiteral("on"),   QStringLiteral("in"),   QStringLiteral("into"), QStringLiteral("onto"),
        QStringLiteral("with"), QStringLiteral("at"),   QStringLiteral("to"),   QStringLiteral("from"),
        QStringLiteral("using"),
    };
    return prepositions.contains(word);
}

ParsedCommand CommandParser::parse(const QString& line) const
{
    ParsedCommand result;
    result.raw = line;

    QStringList tokens = text::tokenize(line);
    if (tokens.isEmpty())
        return result;

    result.verb = tokens.takeFirst();
    tokens.removeIf([](const QString& word) { return isArticle(word); });

    // A preposition right after the verb belongs to it: "talk TO", "look AT", "go TO".
    if (!tokens.isEmpty() && isPreposition(tokens.first()))
        tokens.removeFirst();

    qsizetype split = -1;
    for (qsizetype i = 0; i < tokens.size(); ++i) {
        if (isPreposition(tokens.at(i))) {
            split = i;
            break;
        }
    }

    const QLatin1Char space(' ');
    if (split < 0) {
        result.directObject = tokens.join(space);
    } else {
        result.directObject = tokens.mid(0, split).join(space);
        result.preposition = tokens.at(split);
        result.indirectObject = tokens.mid(split + 1).join(space);
    }
    return result;
}

} // namespace sw
