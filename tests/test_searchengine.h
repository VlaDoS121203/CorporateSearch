#pragma once

#include <QObject>

class TestSearchEngine : public QObject {
    Q_OBJECT

private slots:
    void testSearchResults();
};
