#include "test_searchengine.h"
#include "Document.h"
#include "SearchEngine.h"
#include <QtTest/QtTest>

void TestSearchEngine::testSearchResults() {
    SearchEngine engine;
    engine.addDocument({1, "Интранет", "Внутренний портал компании."});
    engine.addDocument({2, "Инструкции", "Руководства и правила для сотрудников."});
    engine.addDocument({3, "Портал проекта", "Внутренний портал для управления задачами."});

    SearchResults resultHits = engine.searchResults("портал");
    QCOMPARE(resultHits.size(), 2);
    QCOMPARE(resultHits.first().document.title(), QString("Портал проекта"));
    QVERIFY(resultHits.first().score >= resultHits.last().score);

    resultHits = engine.searchResults("инструкции");
    QCOMPARE(resultHits.size(), 1);
    QCOMPARE(resultHits.first().document.title(), QString("Инструкции"));
    QVERIFY(resultHits.first().score > 0.0);
}
