#pragma once

#include <QMainWindow>
#include "SearchEngine.h"

class QLineEdit;
class QPushButton;
class QTextEdit;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onSearchClicked();
    void onFetchClicked();
    void onOpenInBrowserClicked();

private:
    void loadSampleDocuments();

    QLineEdit *m_searchInput = nullptr;
    QLineEdit *m_urlInput = nullptr;
    QPushButton *m_searchButton = nullptr;
    QPushButton *m_fetchButton = nullptr;
    QPushButton *m_openBrowserButton = nullptr;
    QTextEdit *m_resultsView = nullptr;
    SearchEngine m_searchEngine;
    int m_nextDocumentId = 4;
};
