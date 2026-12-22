#include "util/TextUtils.h"

namespace sw::text {

QString normalize(const QString& input)
{
    // Decompose "é" into "e" + acute accent, etc., then drop the marks.
    const QString decomposed = input.normalized(QString::NormalizationForm_D);

    QString result;
    result.reserve(decomposed.size());
    for (const QChar c : decomposed) {
        if (c.category() == QChar::Mark_NonSpacing)
            continue;
        result.append(c.toLower());
    }
    return result.simplified();
}

QStringList tokenize(const QString& input)
{
    return normalize(input).split(QLatin1Char(' '), Qt::SkipEmptyParts);
}

QString capitalizeFirst(const QString& input)
{
    if (input.isEmpty())
        return input;
    return input.left(1).toUpper() + input.mid(1);
}

QString joinNatural(const QStringList& items)
{
    if (items.isEmpty())
        return {};
    if (items.size() == 1)
        return items.first();
    if (items.size() == 2)
        return items.first() + QStringLiteral(" and ") + items.last();
    return items.mid(0, items.size() - 1).join(QStringLiteral(", "))
           + QStringLiteral(", and ") + items.last();
}

} // namespace sw::text
