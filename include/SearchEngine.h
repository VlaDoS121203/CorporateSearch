#pragma once

#include "Document.h"
#include "InvertedIndex.h"
#include <QString>
#include <QStringList>

struct SearchResult {
    Document document;
    double score = 0.0;
};

using SearchResults = QList<SearchResult>;

class SearchEngine {
public:
    SearchEngine();
    void addDocument(const Document &document);
    bool addDocumentFromUrl(int id, const QString &url);
    QStringList search(const QString &query) const;
    SearchResults searchResults(const QString &query) const;

private:
    InvertedIndex m_index;
};
