#include "QueryProcessor.h"
#include <QRegularExpression>

QString QueryProcessor::normalize(const QString &query) {
    QString normalized = query.toLower();
    normalized.replace(QRegularExpression(R"([^\p{L}\p{N}_]+)", QRegularExpression::UseUnicodePropertiesOption), " ");
    normalized = normalized.simplified();
    return normalized;
}

QStringList QueryProcessor::tokenize(const QString &text) {
    return normalize(text).split(' ', Qt::SkipEmptyParts);
}
