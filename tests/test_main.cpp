#include <QTest>
#include "test_invertedindex.h"
#include "test_searchengine.h"

int main(int argc, char *argv[]) {
    int status = 0;
    status |= QTest::qExec(new TestInvertedIndex, argc, argv);
    status |= QTest::qExec(new TestSearchEngine, argc, argv);
    return status;
}
