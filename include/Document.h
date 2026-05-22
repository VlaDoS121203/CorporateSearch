#pragma once

#include <QString>
#include <QStringList>

class Document {
public:
    Document(int id = -1, const QString &title = {}, const QString &body = {});

    int id() const;
    const QString &title() const;
    const QString &body() const;
    QStringList tokens() const;

private:
    int m_id;
    QString m_title;
    QString m_body;
};
