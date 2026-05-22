#pragma once

#include <QString>
#include <QUrl>

class WebPageFetcher {
public:
    static QString fetchUrlText(const QUrl &url, int timeoutMs = 15000);
    static QString stripHtml(const QString &html);
};
