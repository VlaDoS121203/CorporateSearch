#include "SearchEngine.h"
#include "WebPageFetcher.h"
#include "QueryProcessor.h"
#include <QUrl>

SearchEngine::SearchEngine() = default;

void SearchEngine::addDocument(const Document &document) {
    m_index.addDocument(document);
}

bool SearchEngine::addDocumentFromUrl(int id, const QString &url) {
    QUrl qurl(url);
    QString content = WebPageFetcher::fetchUrlText(qurl);
    if (content.isEmpty()) {
        return false;
    }

    QString title = qurl.host();
    if (title.isEmpty()) {
        title = url;
    }

    addDocument(Document(id, title, content));
    return true;
}

QStringList SearchEngine::search(const QString &query) const {
    return m_index.titlesForQuery(QueryProcessor::normalize(query));
}

SearchResults SearchEngine::searchResults(const QString &query) const {
    SearchResults results;
    auto hits = m_index.searchRanked(QueryProcessor::normalize(query));
    for (const auto &hit : hits) {
        results.append(SearchResult{m_index.document(hit.first), hit.second});
    }
    return results;
}
