#include <QtTest>
#include <QVector>
#include <QStringList>
#include <stdexcept>

#include "algorithms.h"
#include "myvector.h"
#include "mypair.h"

class TestLab4Algorithms : public QObject
{
    Q_OBJECT

private slots:
    void testHeapSortBasic();
    void testHeapSortWithNegativeValues();
    void testQuickSortBasic();
    void testQuickSortWithDuplicates();
    void testMergeSortBasic();
    void testMergeSortSingleElement();
    void testMergeSortEmptyArray();

    void testHeapSortSingleElement();
    void testQuickSortEmptyArray();

    void testBinarySearchFound();
    void testBinarySearchNotFound();
    void testBinarySearchFirstAndLast();

    void testBinarySearchEmptyArray();

    void testInterpolationSortBasic();
    void testInterpolationSortWithDuplicates();
    void testInterpolationSortStepsCount();

    void testBinpowBasic();
    void testBinpowWithModOne();
    void testBinpowLargePower();

    void testBinpowZeroPower();

    void testMediansOfTriplesFromTask();
    void testMediansOfTriplesIncompleteOne();
    void testMediansOfTriplesIncompleteTwo();

    void testMediansOfTriplesEmpty();

    void testVectorPushBackAndAt();
    void testVectorAtOutOfRange();
    void testVectorFrontBack();
    void testVectorPopBack();
    void testVectorReserveAndCapacity();
    void testVectorResize();
    void testVectorAssignCountValue();
    void testVectorInsertSingle();
    void testVectorInsertSeveral();
    void testVectorEraseSingle();
    void testVectorEraseRange();
    void testVectorIteratorTraversal();
    void testVectorCopyConstructor();
    void testVectorSwap();
    void testVectorClearEmpty();
    void testVectorEmplaceBack();
    void testVectorEmplace();

    void testVectorDataPointer();
    void testVectorConstIteratorTraversal();
    void testVectorReverseIteratorTraversal();
    void testVectorMaxSizePositive();
    void testVectorPopBackEmptyThrows();
    void testVectorFrontBackEmptyThrows();

    void testPairSimple();
    void testNestedPair();
    void testVectorOfComplexPairs();
};

static QVector<int> sortedExpected()
{
    return QVector<int>{-5, 0, 1, 2, 3, 4, 8, 8};
}

void TestLab4Algorithms::testHeapSortBasic()
{
    QVector<int> arr{4, 1, 8, 3, 2};
    Algorithms::heapSort(arr);
    QCOMPARE(arr, QVector<int>({1, 2, 3, 4, 8}));
}

void TestLab4Algorithms::testHeapSortWithNegativeValues()
{
    QVector<int> arr{8, -5, 3, 8, 0, 2, 1, 4};
    Algorithms::heapSort(arr);
    QCOMPARE(arr, sortedExpected());
}

void TestLab4Algorithms::testQuickSortBasic()
{
    QVector<int> arr{5, 2, 9, 1, 3};
    Algorithms::quickSort(arr);
    QCOMPARE(arr, QVector<int>({1, 2, 3, 5, 9}));
}

void TestLab4Algorithms::testQuickSortWithDuplicates()
{
    QVector<int> arr{8, -5, 3, 8, 0, 2, 1, 4};
    Algorithms::quickSort(arr);
    QCOMPARE(arr, sortedExpected());
}

void TestLab4Algorithms::testMergeSortBasic()
{
    QVector<int> arr{10, 7, 2, 6, 1};
    Algorithms::mergeSort(arr);
    QCOMPARE(arr, QVector<int>({1, 2, 6, 7, 10}));
}

void TestLab4Algorithms::testMergeSortSingleElement()
{
    QVector<int> arr{42};
    Algorithms::mergeSort(arr);
    QCOMPARE(arr, QVector<int>({42}));
}

void TestLab4Algorithms::testMergeSortEmptyArray()
{
    QVector<int> arr;
    Algorithms::mergeSort(arr);
    QVERIFY(arr.isEmpty());
}

void TestLab4Algorithms::testHeapSortSingleElement()
{
    QVector<int> arr{42};
    Algorithms::heapSort(arr);
    QCOMPARE(arr, QVector<int>({42}));
}

void TestLab4Algorithms::testQuickSortEmptyArray()
{
    QVector<int> arr;
    Algorithms::quickSort(arr);
    QVERIFY(arr.isEmpty());
}

void TestLab4Algorithms::testBinarySearchFound()
{
    QVector<int> arr{1, 3, 5, 7, 9};
    QCOMPARE(Algorithms::binsearch(arr, 7), 3);
}

void TestLab4Algorithms::testBinarySearchNotFound()
{
    QVector<int> arr{1, 3, 5, 7, 9};
    QCOMPARE(Algorithms::binsearch(arr, 4), -1);
}

void TestLab4Algorithms::testBinarySearchFirstAndLast()
{
    QVector<int> arr{1, 3, 5, 7, 9};
    QCOMPARE(Algorithms::binsearch(arr, 1), 0);
    QCOMPARE(Algorithms::binsearch(arr, 9), 4);
}

void TestLab4Algorithms::testBinarySearchEmptyArray()
{
    QVector<int> arr;
    QCOMPARE(Algorithms::binsearch(arr, 10), -1);
}

void TestLab4Algorithms::testInterpolationSortBasic()
{
    QVector<int> arr{5, 1, 4, 2, 3};
    QStringList steps;
    Algorithms::interpolationSort(arr, steps);
    QCOMPARE(arr, QVector<int>({1, 2, 3, 4, 5}));
}

void TestLab4Algorithms::testInterpolationSortWithDuplicates()
{
    QVector<int> arr{4, 2, 4, 1, 2};
    QStringList steps;
    Algorithms::interpolationSort(arr, steps);
    QCOMPARE(arr, QVector<int>({1, 2, 2, 4, 4}));
}

void TestLab4Algorithms::testInterpolationSortStepsCount()
{
    QVector<int> arr{3, 2, 1, 4};
    QStringList steps;
    Algorithms::interpolationSort(arr, steps);
    QCOMPARE(steps.size(), arr.size());
    QVERIFY(steps.first().startsWith("Начальный массив"));
}

void TestLab4Algorithms::testBinpowBasic()
{
    QCOMPARE(Algorithms::binpow(2, 10, 1000), 24LL);
}

void TestLab4Algorithms::testBinpowWithModOne()
{
    QCOMPARE(Algorithms::binpow(10, 50, 1), 0LL);
}

void TestLab4Algorithms::testBinpowLargePower()
{
    QCOMPARE(Algorithms::binpow(3, 13, 7), 3LL);
}

void TestLab4Algorithms::testBinpowZeroPower()
{
    QCOMPARE(Algorithms::binpow(25, 0, 17), 1LL);
}

void TestLab4Algorithms::testMediansOfTriplesFromTask()
{
    QVector<int> a{1, 5, 1, 4, 5, 6, 2, 1, 3, 4, 4, 4, 5, 7};
    QVector<double> b = Algorithms::mediansOfTriples(a);
    QCOMPARE(b, QVector<double>({1.0, 5.0, 2.0, 4.0, 6.0}));
}

void TestLab4Algorithms::testMediansOfTriplesIncompleteOne()
{
    QVector<int> a{9, 1, 7, 5};
    QVector<double> b = Algorithms::mediansOfTriples(a);
    QCOMPARE(b, QVector<double>({7.0, 5.0}));
}

void TestLab4Algorithms::testMediansOfTriplesIncompleteTwo()
{
    QVector<int> a{9, 1, 7, 5, 7};
    QVector<double> b = Algorithms::mediansOfTriples(a);
    QCOMPARE(b, QVector<double>({7.0, 6.0}));
}

void TestLab4Algorithms::testMediansOfTriplesEmpty()
{
    QVector<int> a;
    QVector<double> b = Algorithms::mediansOfTriples(a);
    QVERIFY(b.isEmpty());
}

void TestLab4Algorithms::testVectorPushBackAndAt()
{
    MyVector<int> v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    QCOMPARE(v.size(), 3);
    QCOMPARE(v.at(1), 20);
}

void TestLab4Algorithms::testVectorAtOutOfRange()
{
    MyVector<int> v;
    v.push_back(1);
    QVERIFY_EXCEPTION_THROWN(v.at(5), std::out_of_range);
}

void TestLab4Algorithms::testVectorFrontBack()
{
    MyVector<int> v;
    v.push_back(5);
    v.push_back(15);
    QCOMPARE(v.front(), 5);
    QCOMPARE(v.back(), 15);
}

void TestLab4Algorithms::testVectorPopBack()
{
    MyVector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.pop_back();
    QCOMPARE(v.size(), 1);
    QCOMPARE(v.back(), 1);
}

void TestLab4Algorithms::testVectorReserveAndCapacity()
{
    MyVector<int> v;
    v.reserve(10);
    QVERIFY(v.capacity() >= 10);
    QCOMPARE(v.size(), 0);
}

void TestLab4Algorithms::testVectorResize()
{
    MyVector<int> v;
    v.resize(3);
    QCOMPARE(v.size(), 3);
    QCOMPARE(v.at(0), 0);
}

void TestLab4Algorithms::testVectorAssignCountValue()
{
    MyVector<int> v;
    v.assign(4, 9);
    QCOMPARE(v.size(), 4);
    QCOMPARE(v.at(2), 9);
}

void TestLab4Algorithms::testVectorInsertSingle()
{
    MyVector<int> v;
    v.push_back(1);
    v.push_back(3);
    v.insert(v.begin() + 1, 2);
    QCOMPARE(v.size(), 3);
    QCOMPARE(v.at(1), 2);
}

void TestLab4Algorithms::testVectorInsertSeveral()
{
    MyVector<int> v;
    v.push_back(1);
    v.push_back(4);
    v.insert(v.begin() + 1, 2, 9);
    QCOMPARE(v.size(), 4);
    QCOMPARE(v.at(1), 9);
    QCOMPARE(v.at(2), 9);
}

void TestLab4Algorithms::testVectorEraseSingle()
{
    MyVector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    v.erase(v.begin() + 1);
    QCOMPARE(v.size(), 2);
    QCOMPARE(v.at(1), 3);
}

void TestLab4Algorithms::testVectorEraseRange()
{
    MyVector<int> v;
    for (int i = 1; i <= 5; ++i)
        v.push_back(i);
    v.erase(v.begin() + 1, v.begin() + 4);
    QCOMPARE(v.size(), 2);
    QCOMPARE(v.at(0), 1);
    QCOMPARE(v.at(1), 5);
}

void TestLab4Algorithms::testVectorIteratorTraversal()
{
    MyVector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    int sum = 0;
    for (MyVector<int>::iterator it = v.begin(); it != v.end(); ++it)
        sum += *it;
    QCOMPARE(sum, 6);
}

void TestLab4Algorithms::testVectorCopyConstructor()
{
    MyVector<int> original;
    original.push_back(7);
    original.push_back(8);
    MyVector<int> copy(original);
    QCOMPARE(copy.size(), 2);
    QCOMPARE(copy.at(1), 8);
}

void TestLab4Algorithms::testVectorSwap()
{
    MyVector<int> a;
    a.push_back(1);
    MyVector<int> b;
    b.push_back(10);
    b.push_back(20);
    a.swap(b);
    QCOMPARE(a.size(), 2);
    QCOMPARE(b.size(), 1);
    QCOMPARE(a.at(0), 10);
}

void TestLab4Algorithms::testVectorClearEmpty()
{
    MyVector<int> v;
    v.push_back(1);
    v.clear();
    QVERIFY(v.empty());
    QCOMPARE(v.size(), 0);
}

void TestLab4Algorithms::testVectorEmplaceBack()
{
    MyVector<MyPair<int, double>> v;
    v.emplace_back(5, 2.5);
    QCOMPARE(v.size(), 1);
    QCOMPARE(v.at(0).first, 5);
    QCOMPARE(v.at(0).second, 2.5);
}

void TestLab4Algorithms::testVectorEmplace()
{
    MyVector<MyPair<int, double>> v;
    v.emplace_back(1, 1.1);
    v.emplace_back(3, 3.3);
    v.emplace(v.begin() + 1, 2, 2.2);
    QCOMPARE(v.size(), 3);
    QCOMPARE(v.at(1).first, 2);
    QCOMPARE(v.at(1).second, 2.2);
}

void TestLab4Algorithms::testVectorDataPointer()
{
    MyVector<int> v;
    v.push_back(10);
    v.push_back(20);
    int *ptr = v.data();
    QVERIFY(ptr != nullptr);
    QCOMPARE(ptr[0], 10);
    QCOMPARE(ptr[1], 20);
}

void TestLab4Algorithms::testVectorConstIteratorTraversal()
{
    MyVector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);

    const MyVector<int> &cv = v;
    int sum = 0;
    for (MyVector<int>::const_iterator it = cv.cbegin(); it != cv.end(); ++it)
        sum += *it;

    QCOMPARE(sum, 6);
}

void TestLab4Algorithms::testVectorReverseIteratorTraversal()
{
    MyVector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);

    int value = 3;
    for (MyVector<int>::reverse_iterator it = v.rbegin(); it != v.rend(); --it)
    {
        QCOMPARE(*it, value);
        --value;
    }

    QCOMPARE(value, 0);
}

void TestLab4Algorithms::testVectorMaxSizePositive()
{
    MyVector<int> v;
    QVERIFY(v.max_size() > 0);
}

void TestLab4Algorithms::testVectorPopBackEmptyThrows()
{
    MyVector<int> v;
    QVERIFY_EXCEPTION_THROWN(v.pop_back(), std::out_of_range);
}

void TestLab4Algorithms::testVectorFrontBackEmptyThrows()
{
    MyVector<int> v;
    QVERIFY_EXCEPTION_THROWN(v.front(), std::out_of_range);
    QVERIFY_EXCEPTION_THROWN(v.back(), std::out_of_range);
}

void TestLab4Algorithms::testPairSimple()
{
    MyPair<int, double> p(3, 4.5);
    QCOMPARE(p.first, 3);
    QCOMPARE(p.second, 4.5);
}

void TestLab4Algorithms::testNestedPair()
{
    MyPair<MyPair<int, int>, MyPair<int, int>> p(MyPair<int, int>(1, 2), MyPair<int, int>(3, 4));
    QCOMPARE(p.first.first, 1);
    QCOMPARE(p.first.second, 2);
    QCOMPARE(p.second.first, 3);
    QCOMPARE(p.second.second, 4);
}

void TestLab4Algorithms::testVectorOfComplexPairs()
{
    typedef MyPair<MyVector<int>, MyVector<MyPair<int, double>>> ComplexPair;

    MyVector<int> firstMatrixRow;
    firstMatrixRow.push_back(1);
    firstMatrixRow.push_back(2);

    MyVector<MyPair<int, double>> secondMatrixRow;
    secondMatrixRow.emplace_back(10, 1.5);
    secondMatrixRow.emplace_back(20, 2.5);

    MyVector<ComplexPair> container;
    container.push_back(ComplexPair(firstMatrixRow, secondMatrixRow));

    QCOMPARE(container.size(), 1);
    QCOMPARE(container.at(0).first.at(1), 2);
    QCOMPARE(container.at(0).second.at(0).first, 10);
    QCOMPARE(container.at(0).second.at(1).second, 2.5);
}

QTEST_MAIN(TestLab4Algorithms)

#include "tst_algorithms.moc"
