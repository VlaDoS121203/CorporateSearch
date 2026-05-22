#include "MainWindow.h"
#include "SearchEngine.h"
#include "QueryProcessor.h"
#include <QDesktopServices>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QUrl>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);

    auto *title = new QLabel("Корпоративный поиск", central);
    title->setStyleSheet("font-size: 20px; font-weight: bold;");

    m_searchInput = new QLineEdit(central);
    m_searchInput->setPlaceholderText("Введите запрос");

    m_urlInput = new QLineEdit(central);
    m_urlInput->setPlaceholderText("Введите URL для индексации");

    m_searchButton = new QPushButton("Найти", central);
    m_fetchButton = new QPushButton("Загрузить и индексировать", central);
    m_openBrowserButton = new QPushButton("Открыть URL в браузере", central);
    m_resultsView = new QTextEdit(central);
    m_resultsView->setReadOnly(true);

    layout->addWidget(title);
    layout->addWidget(m_searchInput);
    layout->addWidget(m_searchButton);
    layout->addWidget(m_urlInput);
    layout->addWidget(m_fetchButton);
    layout->addWidget(m_openBrowserButton);
    layout->addWidget(m_resultsView);

    central->setLayout(layout);
    setCentralWidget(central);

    connect(m_searchButton, &QPushButton::clicked, this, &MainWindow::onSearchClicked);
    connect(m_fetchButton, &QPushButton::clicked, this, &MainWindow::onFetchClicked);
    connect(m_openBrowserButton, &QPushButton::clicked, this, &MainWindow::onOpenInBrowserClicked);
    loadSampleDocuments();
}

void MainWindow::loadSampleDocuments() {
    m_searchEngine.addDocument({1, "Корпоративные новости", "Последние новости компании и проекты."});
    m_searchEngine.addDocument({2, "Документы HR", "Инструкции, регламенты и кадровые политики."});
    m_searchEngine.addDocument({3, "Карьерные возможности", "Возможности обучения и открытые вакансии."});
}

void MainWindow::onFetchClicked() {
    QString url = m_urlInput->text().trimmed();
    if (url.isEmpty()) {
        m_resultsView->setPlainText("Введите URL для загрузки.");
        return;
    }

    if (!m_searchEngine.addDocumentFromUrl(m_nextDocumentId++, url)) {
        m_resultsView->setPlainText("Не удалось загрузить или проиндексировать страницу.");
        return;
    }

    m_resultsView->setPlainText("Страница загружена и добавлена в индекс.");
}

void MainWindow::onOpenInBrowserClicked() {
    QString url = m_urlInput->text().trimmed();
    if (url.isEmpty()) {
        m_resultsView->setPlainText("Введите URL для открытия в браузере.");
        return;
    }

    QUrl qurl(url);
    if (!qurl.isValid() || qurl.scheme().isEmpty()) {
        qurl = QUrl::fromUserInput(url);
    }

    if (!qurl.isValid()) {
        m_resultsView->setPlainText("Неверный URL.");
        return;
    }

    if (!QDesktopServices::openUrl(qurl)) {
        m_resultsView->setPlainText("Не удалось открыть URL в браузере по умолчанию.");
        return;
    }

    m_resultsView->setPlainText("URL открыт в браузере по умолчанию.");
}

void MainWindow::onSearchClicked() {
    QString query = QueryProcessor::normalize(m_searchInput->text());
    if (query.isEmpty()) {
        m_resultsView->setPlainText("Введите поисковый запрос.");
        return;
    }

    auto results = m_searchEngine.searchResults(query);
    if (results.isEmpty()) {
        m_resultsView->setPlainText("Результатов не найдено.");
        return;
    }

    QStringList output;
    for (const auto &result : results) {
        output << QString("%1 (рейтинг %2)")
                      .arg(result.document.title())
                      .arg(result.score, 0, 'f', 2);
    }

    m_resultsView->setPlainText(output.join("\n"));
}
