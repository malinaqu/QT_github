#include <QtTest>
#include <QString>
#include <vector>
#include <stdexcept>

#include "task1.h"
#include "task2_array.h"
#include "task2_list.h"
#include "task3.h"

class TestLaba8 : public QObject
{
    Q_OBJECT

private slots:
    void testBSTAddFindSize();
    void testBSTDuplicateKey();
    void testBSTRemoveLeaf();
    void testBSTRemoveNodeWithChildren();
    void testBSTInOrderTraversal();
    void testBSTLCA();
    void testBSTLCAThrowsForMissingKey();

    void testHeapArrayPushTopPop();
    void testHeapArrayContainsClear();
    void testHeapArrayTopThrowsOnEmpty();
    void testHeapArrayLevels();

    void testHeapListPushTopPop();
    void testHeapListContainsClear();
    void testHeapListTopThrowsOnEmpty();

    void testMapInsertFindErase();
    void testMapOperatorCreatesDefault();
    void testMapDuplicateInsert();
    void testMapIterationSorted();

    void testSetInsertContainsErase();
    void testSetDuplicateInsert();

    void testUnorderedMapOperatorAndContains();
    void testUnorderedMapInsertDuplicate();
    void testUnorderedMapEraseClear();
    void testUnorderedMapRehashAndLoadFactor();
};

void TestLaba8::testBSTAddFindSize()
{
    BinarySearchTree<int, QString> tree;
    QVERIFY(tree.empty());
    QVERIFY(tree.add(10, "root"));
    QVERIFY(tree.add(5, "left"));
    QVERIFY(tree.add(15, "right"));

    QString value;
    QVERIFY(tree.find(5, value));
    QCOMPARE(value, QString("left"));
    QCOMPARE(tree.size(), size_t(3));
    QVERIFY(tree.contains(15));
}

void TestLaba8::testBSTDuplicateKey()
{
    BinarySearchTree<int, QString> tree;
    QVERIFY(tree.add(1, "one"));
    QVERIFY(!tree.add(1, "copy"));
    QCOMPARE(tree.size(), size_t(1));

    QString value;
    QVERIFY(tree.find(1, value));
    QCOMPARE(value, QString("one"));
}

void TestLaba8::testBSTRemoveLeaf()
{
    BinarySearchTree<int, QString> tree;
    tree.add(10, "a");
    tree.add(5, "b");
    tree.add(15, "c");

    QVERIFY(tree.remove(5));
    QVERIFY(!tree.contains(5));
    QCOMPARE(tree.size(), size_t(2));
}

void TestLaba8::testBSTRemoveNodeWithChildren()
{
    BinarySearchTree<int, QString> tree;
    tree.add(10, "a");
    tree.add(5, "b");
    tree.add(15, "c");
    tree.add(12, "d");
    tree.add(20, "e");

    QVERIFY(tree.remove(15));
    QVERIFY(!tree.contains(15));
    QVERIFY(tree.contains(12));
    QVERIFY(tree.contains(20));
    QCOMPARE(tree.size(), size_t(4));
}

void TestLaba8::testBSTInOrderTraversal()
{
    BinarySearchTree<int, QString> tree;
    tree.add(3, "c");
    tree.add(1, "a");
    tree.add(2, "b");

    std::vector<int> keys;
    tree.traverseInOrder([&](const int& key, const QString&) {
        keys.push_back(key);
    });

    QCOMPARE(keys, std::vector<int>({1, 2, 3}));
}

void TestLaba8::testBSTLCA()
{
    BinarySearchTree<int, QString> tree;
    tree.add(20, "a");
    tree.add(10, "b");
    tree.add(30, "c");
    tree.add(5, "d");
    tree.add(15, "e");

    QCOMPARE(tree.findLCA(5, 15), 10);
    QCOMPARE(tree.findLCA(5, 30), 20);
}

void TestLaba8::testBSTLCAThrowsForMissingKey()
{
    BinarySearchTree<int, QString> tree;
    tree.add(10, "a");
    tree.add(5, "b");

    QVERIFY_EXCEPTION_THROWN(tree.findLCA(5, 99), std::invalid_argument);
}

void TestLaba8::testHeapArrayPushTopPop()
{
    BinaryHeapArray<int> heap;
    heap.push(4);
    heap.push(10);
    heap.push(7);
    heap.push(1);

    QCOMPARE(heap.top(), 10);
    heap.pop();
    QCOMPARE(heap.top(), 7);
    QCOMPARE(heap.size(), size_t(3));
}

void TestLaba8::testHeapArrayContainsClear()
{
    BinaryHeapArray<int> heap;
    heap.push(3);
    heap.push(8);
    QVERIFY(heap.contains(3));
    QVERIFY(!heap.contains(100));
    heap.clear();
    QVERIFY(heap.empty());
}

void TestLaba8::testHeapArrayTopThrowsOnEmpty()
{
    BinaryHeapArray<int> heap;
    QVERIFY_EXCEPTION_THROWN(heap.top(), std::underflow_error);
    QVERIFY_EXCEPTION_THROWN(heap.pop(), std::underflow_error);
}

void TestLaba8::testHeapArrayLevels()
{
    BinaryHeapArray<int> heap;
    for (int value : {9, 7, 5, 3, 1}) {
        heap.push(value);
    }

    auto levels = heap.getLevels();
    QCOMPARE(levels.size(), size_t(3));
    QCOMPARE(levels[0].size(), size_t(1));
    QCOMPARE(levels[1].size(), size_t(2));
    QCOMPARE(levels[2].size(), size_t(2));
}

void TestLaba8::testHeapListPushTopPop()
{
    BinaryHeapList<int> heap;
    heap.push(2);
    heap.push(11);
    heap.push(6);

    QCOMPARE(heap.top(), 11);
    heap.pop();
    QCOMPARE(heap.top(), 6);
    QCOMPARE(heap.size(), size_t(2));
}

void TestLaba8::testHeapListContainsClear()
{
    BinaryHeapList<int> heap;
    heap.push(12);
    heap.push(1);
    QVERIFY(heap.contains(12));
    QVERIFY(!heap.contains(5));
    heap.clear();
    QVERIFY(heap.empty());
}

void TestLaba8::testHeapListTopThrowsOnEmpty()
{
    BinaryHeapList<int> heap;
    QVERIFY_EXCEPTION_THROWN(heap.top(), std::underflow_error);
    QVERIFY_EXCEPTION_THROWN(heap.pop(), std::underflow_error);
}

void TestLaba8::testMapInsertFindErase()
{
    Map<int, QString> map;
    auto result = map.insert({10, "ten"});
    QVERIFY(result.second);
    QVERIFY(map.contains(10));
    QCOMPARE(map.size(), size_t(1));
    QCOMPARE(map[10], QString("ten"));

    QCOMPARE(map.erase(10), size_t(1));
    QVERIFY(!map.contains(10));
}

void TestLaba8::testMapOperatorCreatesDefault()
{
    Map<int, QString> map;
    map[42] = "answer";

    QVERIFY(map.contains(42));
    QCOMPARE(map[42], QString("answer"));
    QCOMPARE(map.size(), size_t(1));
}

void TestLaba8::testMapDuplicateInsert()
{
    Map<int, QString> map;
    QVERIFY(map.insert({1, "one"}).second);
    QVERIFY(!map.insert({1, "copy"}).second);
    QCOMPARE(map.size(), size_t(1));
    QCOMPARE(map[1], QString("one"));
}

void TestLaba8::testMapIterationSorted()
{
    Map<int, QString> map;
    map.insert({3, "c"});
    map.insert({1, "a"});
    map.insert({2, "b"});

    std::vector<int> keys;
    for (auto it = map.begin(); it != map.end(); ++it) {
        keys.push_back(it->first);
    }

    QCOMPARE(keys, std::vector<int>({1, 2, 3}));
}

void TestLaba8::testSetInsertContainsErase()
{
    Set<int> set;
    QVERIFY(set.insert(7).second);
    QVERIFY(set.insert(3).second);
    QVERIFY(set.contains(7));
    QCOMPARE(set.size(), size_t(2));
    QCOMPARE(set.erase(7), size_t(1));
    QVERIFY(!set.contains(7));
}

void TestLaba8::testSetDuplicateInsert()
{
    Set<int> set;
    QVERIFY(set.insert(5).second);
    QVERIFY(!set.insert(5).second);
    QCOMPARE(set.size(), size_t(1));
}

void TestLaba8::testUnorderedMapOperatorAndContains()
{
    UnorderedMap<int, QString> map;
    map[1] = "one";
    map[2] = "two";

    QVERIFY(map.contains(1));
    QCOMPARE(map[2], QString("two"));
    QCOMPARE(map.size(), size_t(2));
}

void TestLaba8::testUnorderedMapInsertDuplicate()
{
    UnorderedMap<int, QString> map;
    QVERIFY(map.insert({1, "one"}).second);
    QVERIFY(!map.insert({1, "copy"}).second);
    QCOMPARE(map.size(), size_t(1));
    QCOMPARE(map[1], QString("one"));
}

void TestLaba8::testUnorderedMapEraseClear()
{
    UnorderedMap<int, QString> map;
    map.insert({1, "one"});
    map.insert({2, "two"});

    QCOMPARE(map.erase(1), size_t(1));
    QVERIFY(!map.contains(1));
    QCOMPARE(map.size(), size_t(1));

    map.clear();
    QVERIFY(map.empty());
}

void TestLaba8::testUnorderedMapRehashAndLoadFactor()
{
    UnorderedMap<int, QString> map(2);
    map.max_load_factor(0.5f);
    size_t initialBuckets = map.bucket_count();

    map[1] = "one";
    map[2] = "two";
    map[3] = "three";

    QVERIFY(map.bucket_count() > initialBuckets);
    QVERIFY(map.load_factor() <= 1.0f);
    QCOMPARE(map[3], QString("three"));
}

QTEST_MAIN(TestLaba8)
#include "tst_laba8.moc"
