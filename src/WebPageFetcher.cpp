#include "WebPageFetcher.h"
#include <QEventLoop>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QRegularExpression>
#include <QTimer>

QString WebPageFetcher::fetchUrlText(const QUrl &url, int timeoutMs) {
    if (!url.isValid()) {
        return {};
    }

    QNetworkAccessManager manager;
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "CorporateSearchBot/1.0");

    QNetworkReply *reply = manager.get(request);
    QEventLoop loop;
    QTimer timer;
    timer.setSingleShot(true);

    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    QObject::connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
    timer.start(timeoutMs);
    loop.exec();

    if (!timer.isActive() || reply->error() != QNetworkReply::NoError) {
        reply->abort();
        reply->deleteLater();
        return {};
    }

    QByteArray raw = reply->readAll();
    reply->deleteLater();

    QString html = QString::fromUtf8(raw);
    return stripHtml(html);
}

QString WebPageFetcher::stripHtml(const QString &html) {
    QString text = html;
    const QRegularExpression removeScripts(R"((?is)<(script|style).*?>.*?</\1>)");
    text.remove(removeScripts);
    const QRegularExpression removeTags(R"(<[^>]+>)");
    text.remove(removeTags);
    text.replace(QRegularExpression(R"(&[A-Za-z0-9#]+;)"), " ");
    text = text.simplified();
    return text;
}
