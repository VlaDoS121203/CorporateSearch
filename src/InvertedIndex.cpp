#include "InvertedIndex.h"
#include "QueryProcessor.h"
#include <QtMath>

void InvertedIndex::addDocument(const Document &document) {
    int id = document.id();
    m_documents[id] = document;

    QStringList tokens = document.tokens();
    m_docLengths[id] = tokens.size();

    QMap<QString, int> counts;
    for (const QString &token : tokens) {
        counts[token]++;
    }

    for (auto it = counts.constBegin(); it != counts.constEnd(); ++it) {
        m_index[it.key()][id] = it.value();
    }
}

QList<QPair<int, double>> InvertedIndex::searchRanked(const QString &query) const {
    QStringList tokens = QueryProcessor::tokenize(query);
    if (tokens.isEmpty()) {
        return {};
    }

    int totalDocs = m_documents.size();
    QMap<int, double> scores;

    for (const QString &token : tokens) {
        auto it = m_index.constFind(token);
        if (it == m_index.constEnd()) {
            continue;
        }
        const QMap<int, int> &posting = it.value();

        double idf = qLn(1.0 + double(totalDocs) / posting.size());
        for (auto postingIt = posting.constBegin(); postingIt != posting.constEnd(); ++postingIt) {
            int docId = postingIt.key();
            int tf = postingIt.value();
            double tfWeight = 1.0 + qLn(tf);
            double lengthNorm = 1.0 + qLn(qMax(1, m_docLengths.value(docId, 1)));
            scores[docId] += tfWeight * idf / lengthNorm;
        }
    }

    QList<QPair<int, double>> hits;
    for (auto it = scores.constBegin(); it != scores.constEnd(); ++it) {
        hits.append(qMakePair(it.key(), it.value()));
    }

    std::sort(hits.begin(), hits.end(), [this](const QPair<int, double> &a, const QPair<int, double> &b) {
        if (!qFuzzyCompare(a.second + 1.0, b.second + 1.0)) {
            return a.second > b.second;
        }
        return m_documents.value(a.first).title() < m_documents.value(b.first).title();
    });

    return hits;
}

QStringList InvertedIndex::search(const QString &query) const {
    QList<QPair<int, double>> hits = searchRanked(query);
    QStringList titles;
    for (const auto &hit : hits) {
        titles << m_documents.value(hit.first).title();
    }
    return titles;
}

QStringList InvertedIndex::titlesForQuery(const QString &query) const {
    return search(query);
}

QList<Document> InvertedIndex::documents() const {
    return m_documents.values();
}

const Document InvertedIndex::document(int id) const {
    return m_documents.value(id);
}
