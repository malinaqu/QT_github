#include <QtTest>
#include <QTemporaryDir>
#include <QDir>
#include <QFile>
#include <stdexcept>

#include "recursions.h"

class TestRecursions : public QObject
{
    Q_OBJECT

private slots:
    void testDecimalToBinaryInteger();
    void testDecimalToBinaryZero();
    void testDecimalToBinaryNegative();
    void testDecimalToBinaryFraction();

    void testAckermannBase();
    void testAckermannConditionNZero();
    void testAckermannGeneralCase();
    void testAckermannLargeGuard();

    void testHasZeroDigitTrue();
    void testHasZeroDigitFalse();
    void testReverseNumberSimple();
    void testReverseNumberOneDigit();
    void testReverseNumberWithZeroException();
    void testReverseNumberNegativeException();

    void testHanoiOneRing();
    void testHanoiThreeRingsCount();
    void testHanoiThreeRingsFirstAndLastStep();
    void testHanoiInvalidRings();

    void testFolderCounterEmptyFolder();
    void testFolderCounterNestedStructure();
    void testFolderCounterInvalidPath();
};

void TestRecursions::testDecimalToBinaryInteger()
{
    QCOMPARE(Recursions::decimalToBinary(66.0), QString("1000010"));
}

void TestRecursions::testDecimalToBinaryZero()
{
    QCOMPARE(Recursions::decimalToBinary(0.0), QString("0"));
}

void TestRecursions::testDecimalToBinaryNegative()
{
    QCOMPARE(Recursions::decimalToBinary(-5.0), QString("-101"));
}

void TestRecursions::testDecimalToBinaryFraction()
{
    QCOMPARE(Recursions::decimalToBinary(10.625), QString("1010.101"));
}

void TestRecursions::testAckermannBase()
{
    QCOMPARE(Recursions::ackermann(0, 5), static_cast<unsigned long long>(6));
}

void TestRecursions::testAckermannConditionNZero()
{
    QCOMPARE(Recursions::ackermann(1, 0), static_cast<unsigned long long>(2));
}

void TestRecursions::testAckermannGeneralCase()
{
    QCOMPARE(Recursions::ackermann(2, 2), static_cast<unsigned long long>(7));
    QCOMPARE(Recursions::ackermann(3, 2), static_cast<unsigned long long>(29));
}

void TestRecursions::testAckermannLargeGuard()
{
    QVERIFY_EXCEPTION_THROWN(Recursions::ackermann(4, 2), std::overflow_error);
}

void TestRecursions::testHasZeroDigitTrue()
{
    QVERIFY(Recursions::hasZeroDigit(1203));
}

void TestRecursions::testHasZeroDigitFalse()
{
    QVERIFY(!Recursions::hasZeroDigit(972));
}

void TestRecursions::testReverseNumberSimple()
{
    QCOMPARE(Recursions::reverseNumber(972), static_cast<long long>(279));
}

void TestRecursions::testReverseNumberOneDigit()
{
    QCOMPARE(Recursions::reverseNumber(7), static_cast<long long>(7));
}

void TestRecursions::testReverseNumberWithZeroException()
{
    QVERIFY_EXCEPTION_THROWN(Recursions::reverseNumber(1203), std::invalid_argument);
}

void TestRecursions::testReverseNumberNegativeException()
{
    QVERIFY_EXCEPTION_THROWN(Recursions::reverseNumber(-123), std::invalid_argument);
}

void TestRecursions::testHanoiOneRing()
{
    QStringList steps = Recursions::hanoi(1);

    QCOMPARE(steps.size(), 1);
    QCOMPARE(steps[0], QString("Переместить кольцо 1: A -> C"));
}

void TestRecursions::testHanoiThreeRingsCount()
{
    QStringList steps = Recursions::hanoi(3);

    QCOMPARE(steps.size(), 7);
    QCOMPARE(Recursions::hanoiMovesCount(3), 7);
}

void TestRecursions::testHanoiThreeRingsFirstAndLastStep()
{
    QStringList steps = Recursions::hanoi(3);

    QCOMPARE(steps.first(), QString("Переместить кольцо 1: A -> C"));
    QCOMPARE(steps.last(), QString("Переместить кольцо 1: A -> C"));
}

void TestRecursions::testHanoiInvalidRings()
{
    QVERIFY_EXCEPTION_THROWN(Recursions::hanoi(0), std::invalid_argument);
}

void TestRecursions::testFolderCounterEmptyFolder()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    FolderStats stats = Recursions::countFolder(dir.path());

    QCOMPARE(stats.folders, 0);
    QCOMPARE(stats.files, 0);
}

void TestRecursions::testFolderCounterNestedStructure()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    QDir root(dir.path());
    QVERIFY(root.mkdir("folderA"));
    QVERIFY(root.mkdir("folderB"));

    QDir folderA(dir.path() + "/folderA");
    QVERIFY(folderA.mkdir("folderAA"));

    QFile file1(dir.path() + "/1.txt");
    QVERIFY(file1.open(QIODevice::WriteOnly));
    file1.close();

    QFile file2(dir.path() + "/folderA/2.txt");
    QVERIFY(file2.open(QIODevice::WriteOnly));
    file2.close();

    QFile file3(dir.path() + "/folderA/folderAA/3.txt");
    QVERIFY(file3.open(QIODevice::WriteOnly));
    file3.close();

    FolderStats stats = Recursions::countFolder(dir.path());

    QCOMPARE(stats.folders, 3);
    QCOMPARE(stats.files, 3);
}

void TestRecursions::testFolderCounterInvalidPath()
{
    QVERIFY_EXCEPTION_THROWN(Recursions::countFolder("path_that_does_not_exist"), std::invalid_argument);
}

QTEST_MAIN(TestRecursions)

#include "tst_recursions.moc"
