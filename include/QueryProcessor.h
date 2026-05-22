#pragma once

#include <QString>
#include <QStringList>

class QueryProcessor {
public:
    static QString normalize(const QString &query);
    static QStringList tokenize(const QString &text);
};
