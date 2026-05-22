#include "test_invertedindex.h"
#include "Document.h"
#include "InvertedIndex.h"
#include <QtTest/QtTest>

void TestInvertedIndex::testAddAndSearch() {
    InvertedIndex index;
    index.addDocument({1, "Проект", "Поиск по внутренним документам."});
    index.addDocument({2, "Отчет", "Ежемесячный отчет команды."});

    QStringList results = index.search("поиск");
    QCOMPARE(results.size(), 1);
    QCOMPARE(results.first(), QString("Проект"));

    results = index.search("отчет");
    QCOMPARE(results.size(), 1);
    QCOMPARE(results.first(), QString("Отчет"));
}

void TestInvertedIndex::testEmptySearch() {
    InvertedIndex index;
    index.addDocument({1, "Сервис", "Описания услуг."});
    QCOMPARE(index.search(""), QStringList());
}
