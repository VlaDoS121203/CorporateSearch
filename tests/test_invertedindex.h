#pragma once

#include <QObject>

class TestInvertedIndex : public QObject {
    Q_OBJECT

private slots:
    void testAddAndSearch();
    void testEmptySearch();
};
