#include <QtTest>
#include <QString>
#include <vector>
#include <stdexcept>

#include "task1.h"
#include "task2.h"
#include "task3.h"
#include "task4.h"
#include "task5.h"

class TestLABA7 : public QObject
{
    Q_OBJECT

private slots:
    void testTask1QueueBasicOperations();
    void testTask1RemoveNegativeElements();
    void testTask1CopyConstructorAndAssignment();

    void testTask2InsertFindAndUpdate();
    void testTask2InorderTraversalIsSorted();
    void testTask2RemoveAndDeleteMaxFromLeftBranch();
    void testTask2BalanceKeepsAllElements();

    void testTask3HashInsertFindUpdateRemove();
    void testTask3CountElementsAboveAverage();
    void testTask3ClearAndPrintToMemo();

    void testTask4HashInsertRemoveLoadFactor();
    void testTask4HashFunctionsStayInsideCapacity();
    void testTask4SearchTimeFunctions();

    void testTask5DequePushBackAndFront();
    void testTask5DequePopOperations();
    void testTask5DequeAtAndExceptions();
    void testTask5DequeClearAndCopy();
};

void TestLABA7::testTask1QueueBasicOperations()
{
    Task1<int> queue;

    QVERIFY(queue.empty());
    QCOMPARE(queue.size(), static_cast<size_t>(0));

    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);

    QVERIFY(!queue.empty());
    QCOMPARE(queue.size(), static_cast<size_t>(3));
    QCOMPARE(queue.front(), 10);
    QCOMPARE(queue.back(), 30);

    queue.dequeue();

    QCOMPARE(queue.size(), static_cast<size_t>(2));
    QCOMPARE(queue.front(), 20);
    QCOMPARE(queue.back(), 30);
}

void TestLABA7::testTask1RemoveNegativeElements()
{
    Task1<int> queue;
    queue.enqueue(-5);
    queue.enqueue(10);
    queue.enqueue(-1);
    queue.enqueue(20);
    queue.enqueue(0);

    queue.removeNegativeElements();

    QCOMPARE(queue.size(), static_cast<size_t>(3));
    QCOMPARE(queue.front(), 10);
    QCOMPARE(queue.back(), 0);

    QVector<int> values;
    queue.forEach([&values](int value) {
        values.append(value);
    });

    QCOMPARE(values, QVector<int>({10, 20, 0}));
}

void TestLABA7::testTask1CopyConstructorAndAssignment()
{
    Task1<int> original;
    original.enqueue(1);
    original.enqueue(2);
    original.enqueue(3);

    Task1<int> copy(original);
    QCOMPARE(copy.size(), static_cast<size_t>(3));
    QCOMPARE(copy.front(), 1);
    QCOMPARE(copy.back(), 3);

    Task1<int> assigned;
    assigned = original;
    QCOMPARE(assigned.size(), static_cast<size_t>(3));
    QCOMPARE(assigned.front(), 1);
    QCOMPARE(assigned.back(), 3);

    original.dequeue();
    QCOMPARE(original.front(), 2);
    QCOMPARE(copy.front(), 1);
    QCOMPARE(assigned.front(), 1);
}

void TestLABA7::testTask2InsertFindAndUpdate()
{
    Task2<int, QString> tree;

    QVERIFY(tree.empty());
    tree.insert(10, "ten");
    tree.insert(5, "five");
    tree.insert(15, "fifteen");

    QCOMPARE(tree.size(), static_cast<size_t>(3));
    QVERIFY(tree.find(10) != nullptr);
    QCOMPARE(*tree.find(10), QString("ten"));
    QCOMPARE(*tree.find(5), QString("five"));
    QCOMPARE(*tree.find(15), QString("fifteen"));

    tree.insert(10, "updated");
    QCOMPARE(tree.size(), static_cast<size_t>(3));
    QCOMPARE(*tree.find(10), QString("updated"));
}

void TestLABA7::testTask2InorderTraversalIsSorted()
{
    Task2<int, QString> tree;
    tree.insert(30, "a");
    tree.insert(10, "b");
    tree.insert(20, "c");
    tree.insert(40, "d");

    QVector<int> keys;
    tree.inorder([&keys](const int &key, const QString &) {
        keys.append(key);
    });

    QCOMPARE(keys, QVector<int>({10, 20, 30, 40}));
}

void TestLABA7::testTask2RemoveAndDeleteMaxFromLeftBranch()
{
    Task2<int, QString> tree;
    tree.insert(50, "root");
    tree.insert(30, "left");
    tree.insert(70, "right");

    QVERIFY(tree.remove(70));
    QVERIFY(tree.find(70) == nullptr);
    QCOMPARE(tree.size(), static_cast<size_t>(2));

    tree.deleteMaxFromLeftBranch();

    QVERIFY(tree.find(30) == nullptr);
    QCOMPARE(tree.size(), static_cast<size_t>(1));
    QVERIFY(tree.find(50) != nullptr);
}

void TestLABA7::testTask2BalanceKeepsAllElements()
{
    Task2<int, QString> tree;
    for (int i = 1; i <= 7; ++i)
    {
        tree.insert(i, QString("value_%1").arg(i));
    }

    tree.balance();

    QCOMPARE(tree.size(), static_cast<size_t>(7));
    QVector<int> keys;
    tree.inorder([&keys](const int &key, const QString &) {
        keys.append(key);
    });

    QCOMPARE(keys, QVector<int>({1, 2, 3, 4, 5, 6, 7}));
}

void TestLABA7::testTask3HashInsertFindUpdateRemove()
{
    Task3<int, int> table(8);

    QVERIFY(table.empty());
    table.insert(1, 100);
    table.insert(9, 900);

    QCOMPARE(table.size(), static_cast<size_t>(2));
    QVERIFY(table.find(1) != nullptr);
    QVERIFY(table.find(9) != nullptr);
    QCOMPARE(*table.find(1), 100);
    QCOMPARE(*table.find(9), 900);

    table.insert(1, 111);
    QCOMPARE(table.size(), static_cast<size_t>(2));
    QCOMPARE(*table.find(1), 111);

    QVERIFY(table.remove(9));
    QVERIFY(table.find(9) == nullptr);
    QCOMPARE(table.size(), static_cast<size_t>(1));
}

void TestLABA7::testTask3CountElementsAboveAverage()
{
    Task3<int, int> table(8);
    table.insert(1, 10);
    table.insert(2, 20);
    table.insert(10, 100);

    QCOMPARE(table.countElementsAboveAverage(), static_cast<size_t>(1));
}

void TestLABA7::testTask3ClearAndPrintToMemo()
{
    Task3<int, int> table(4);
    table.insert(1, 10);
    table.insert(2, 20);

    char *text = table.printToMemo();
    QString memo = QString::fromUtf8(text);
    delete[] text;

    QVERIFY(memo.contains("Bucket"));
    QVERIFY(memo.contains("[1,10]") || memo.contains("[2,20]"));

    table.clear();
    QVERIFY(table.empty());
    QCOMPARE(table.size(), static_cast<size_t>(0));
}

void TestLABA7::testTask4HashInsertRemoveLoadFactor()
{
    Task4<int, QString> table(10);

    QVERIFY(table.insert(1, "one"));
    QVERIFY(table.insert(2, "two"));
    QVERIFY(table.insert(1, "updated"));

    QCOMPARE(table.size(), static_cast<size_t>(2));
    QCOMPARE(table.capacity(), static_cast<size_t>(10));
    QVERIFY(table.getLoadFactor() > 0.0);
    QVERIFY(table.getLoadFactor() <= 0.7);

    QVERIFY(table.remove(2));
    QCOMPARE(table.size(), static_cast<size_t>(1));
    QVERIFY(!table.remove(999));
}

void TestLABA7::testTask4HashFunctionsStayInsideCapacity()
{
    Task4<int, QString> table(16);

    for (int key : {-100, -1, 0, 1, 15, 16, 100})
    {
        QVERIFY(table.hashModular(key) < table.capacity());
        QVERIFY(table.hashMultiplicative(key) < table.capacity());
    }
}

void TestLABA7::testTask4SearchTimeFunctions()
{
    Task4<int, QString> table(16);
    table.insert(5, "five");
    table.insert(21, "twenty one");

    QVERIFY(table.searchTimeModular(5) >= 0);
    QVERIFY(table.searchTimeMultiplicative(5) >= 0);
    QVERIFY(table.searchTimeModular(404) >= 0);
    QVERIFY(table.searchTimeMultiplicative(404) >= 0);
}

void TestLABA7::testTask5DequePushBackAndFront()
{
    Task5<int> deque;

    QVERIFY(deque.empty());
    deque.push_back(10);
    deque.push_back(20);
    deque.push_front(5);

    QCOMPARE(deque.size(), static_cast<size_t>(3));
    QCOMPARE(deque.front(), 5);
    QCOMPARE(deque.back(), 20);
    QCOMPARE(deque[0], 5);
    QCOMPARE(deque[1], 10);
    QCOMPARE(deque[2], 20);
}

void TestLABA7::testTask5DequePopOperations()
{
    Task5<int> deque;
    deque.push_back(1);
    deque.push_back(2);
    deque.push_back(3);

    deque.pop_front();
    QCOMPARE(deque.front(), 2);
    QCOMPARE(deque.size(), static_cast<size_t>(2));

    deque.pop_back();
    QCOMPARE(deque.back(), 2);
    QCOMPARE(deque.size(), static_cast<size_t>(1));
}

void TestLABA7::testTask5DequeAtAndExceptions()
{
    Task5<int> deque;

    QVERIFY_EXCEPTION_THROWN(deque.front(), std::runtime_error);
    QVERIFY_EXCEPTION_THROWN(deque.back(), std::runtime_error);
    QVERIFY_EXCEPTION_THROWN(deque.pop_front(), std::runtime_error);
    QVERIFY_EXCEPTION_THROWN(deque.pop_back(), std::runtime_error);

    deque.push_back(10);
    deque.push_back(20);

    QCOMPARE(deque.at(0), 10);
    QCOMPARE(deque.at(1), 20);
    QVERIFY_EXCEPTION_THROWN(deque.at(2), std::out_of_range);
}

void TestLABA7::testTask5DequeClearAndCopy()
{
    Task5<int> original;
    original.push_back(10);
    original.push_back(20);
    original.push_front(5);

    Task5<int> copy(original);
    QCOMPARE(copy.size(), static_cast<size_t>(3));
    QCOMPARE(copy.front(), 5);
    QCOMPARE(copy.back(), 20);

    Task5<int> assigned;
    assigned = original;
    QCOMPARE(assigned.size(), static_cast<size_t>(3));
    QCOMPARE(assigned[1], 10);

    original.clear();
    QVERIFY(original.empty());
    QCOMPARE(copy.size(), static_cast<size_t>(3));
    QCOMPARE(assigned.size(), static_cast<size_t>(3));
}

QTEST_MAIN(TestLABA7)

#include "tst_laba7.moc"
