#include "Document.h"
#include "QueryProcessor.h"

Document::Document(int id, const QString &title, const QString &body)
    : m_id(id), m_title(title), m_body(body) {}

int Document::id() const {
    return m_id;
}

const QString &Document::title() const {
    return m_title;
}

const QString &Document::body() const {
    return m_body;
}

QStringList Document::tokens() const {
    return QueryProcessor::tokenize(m_title + ' ' + m_body);
}
