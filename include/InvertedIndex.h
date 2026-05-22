#pragma once

#include "Document.h"
#include <QList>
#include <QMap>
#include <QPair>
#include <QString>
#include <QStringList>

class InvertedIndex {
public:
    void addDocument(const Document &document);
    QStringList search(const QString &query) const;
    QList<QPair<int, double>> searchRanked(const QString &query) const;
    QStringList titlesForQuery(const QString &query) const;
    QList<Document> documents() const;
    const Document document(int id) const;

private:
    QMap<QString, QMap<int, int>> m_index;
    QMap<int, Document> m_documents;
    QMap<int, int> m_docLengths;
};
