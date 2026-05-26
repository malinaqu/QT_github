#include <QtTest>
#include <cstring>
#include <stdexcept>

#include "task2_string.h"
#include "task3.h"

class TestLab5 : public QObject
{
    Q_OBJECT

private slots:
    void testMyStringConstructorAndSize();
    void testMyStringCopyConstructor();
    void testMyStringAssignment();
    void testMyStringConcatenation();
    void testMyStringIndexOutOfRange();

    void testStringMemcpy();
    void testStringMemmoveOverlap();
    void testStringStrcpyAndStrcat();
    void testStringCompareFunctions();
    void testStringStrncpyAndStrncat();
    void testStringMemsetAndStrlen();
    void testStringStrtok();

    void testBitSetInitialState();
    void testBitSetSetResetTest();
    void testBitSetFlipOneBit();
    void testBitSetFlipAllBits();
    void testBitSetCountAnyNoneAll();
    void testBitSetToStringAndNumbers();
    void testBitSetOperatorsAndOrNotXor();
};

void TestLab5::testMyStringConstructorAndSize()
{
    MyString s("hello");
    QCOMPARE(s.size(), static_cast<size_t>(5));
    QCOMPARE(QString(s.c_str()), QString("hello"));
    QVERIFY(!s.empty());
}

void TestLab5::testMyStringCopyConstructor()
{
    MyString first("copy");
    MyString second(first);
    QCOMPARE(QString(second.c_str()), QString("copy"));
    second[0] = 'C';
    QCOMPARE(QString(first.c_str()), QString("copy"));
    QCOMPARE(QString(second.c_str()), QString("Copy"));
}

void TestLab5::testMyStringAssignment()
{
    MyString s;
    s = "assignment";
    QCOMPARE(QString(s.c_str()), QString("assignment"));
    QCOMPARE(s.size(), static_cast<size_t>(10));
}

void TestLab5::testMyStringConcatenation()
{
    MyString a("Hello");
    MyString b("World");
    MyString c = a + b;
    QCOMPARE(QString(c.c_str()), QString("HelloWorld"));

    a += b;
    QCOMPARE(QString(a.c_str()), QString("HelloWorld"));
}

void TestLab5::testMyStringIndexOutOfRange()
{
    MyString s("abc");
    QVERIFY_EXCEPTION_THROWN(s[3], std::out_of_range);
}

void TestLab5::testStringMemcpy()
{
    char src[] = "abcdef";
    char dst[10] = {};
    StringFunctions::memcpy(dst, src, 6);
    QCOMPARE(QString(dst), QString("abcdef"));
}

void TestLab5::testStringMemmoveOverlap()
{
    char buffer[20] = "abcdef";
    StringFunctions::memmove(buffer + 2, buffer, 4);
    QCOMPARE(QString(buffer), QString("ababcd"));
}

void TestLab5::testStringStrcpyAndStrcat()
{
    char dst[30] = {};
    StringFunctions::strcpy(dst, "Code");
    StringFunctions::strcat(dst, "Lab");
    QCOMPARE(QString(dst), QString("CodeLab"));
}

void TestLab5::testStringCompareFunctions()
{
    QCOMPARE(StringFunctions::strcmp("abc", "abc"), 0);
    QVERIFY(StringFunctions::strcmp("abc", "abd") < 0);
    QCOMPARE(StringFunctions::strncmp("abcdef", "abcxyz", 3), 0);
    QVERIFY(StringFunctions::memcmp("abc", "abd", 3) < 0);
}

void TestLab5::testStringStrncpyAndStrncat()
{
    char dst[30] = {};
    StringFunctions::strncpy(dst, "program", 4);
    QCOMPARE(QString(dst), QString("prog"));
    StringFunctions::strncat(dst, "ming", 3);
    QCOMPARE(QString(dst), QString("progmin"));
}

void TestLab5::testStringMemsetAndStrlen()
{
    char buffer[6] = "abcde";
    StringFunctions::memset(buffer, 'x', 3);
    QCOMPARE(QString(buffer), QString("xxxde"));
    QCOMPARE(StringFunctions::strlen(buffer), static_cast<size_t>(5));
}

void TestLab5::testStringStrtok()
{
    char text[] = "one,two,three";
    char *token = StringFunctions::strtok(text, ",");
    QCOMPARE(QString(token), QString("one"));
    token = StringFunctions::strtok(nullptr, ",");
    QCOMPARE(QString(token), QString("two"));
    token = StringFunctions::strtok(nullptr, ",");
    QCOMPARE(QString(token), QString("three"));
}

void TestLab5::testBitSetInitialState()
{
    BitSet bits(8);
    QCOMPARE(bits.size(), static_cast<size_t>(8));
    QVERIFY(bits.none());
    QVERIFY(!bits.any());
    QCOMPARE(bits.count(), static_cast<size_t>(0));
}

void TestLab5::testBitSetSetResetTest()
{
    BitSet bits(8);
    bits.set(3);
    QVERIFY(bits.test(3));
    QCOMPARE(bits.count(), static_cast<size_t>(1));
    bits.reset(3);
    QVERIFY(!bits.test(3));
    QVERIFY(bits.none());
}

void TestLab5::testBitSetFlipOneBit()
{
    BitSet bits(8);
    bits.flip(2);
    QVERIFY(bits.test(2));
    bits.flip(2);
    QVERIFY(!bits.test(2));
}

void TestLab5::testBitSetFlipAllBits()
{
    BitSet bits(4);
    bits.flip();
    QVERIFY(bits.all());
    QCOMPARE(bits.count(), static_cast<size_t>(4));
}

void TestLab5::testBitSetCountAnyNoneAll()
{
    BitSet bits(4);
    bits.set(0);
    bits.set(3);
    QVERIFY(bits.any());
    QVERIFY(!bits.none());
    QVERIFY(!bits.all());
    QCOMPARE(bits.count(), static_cast<size_t>(2));
}

void TestLab5::testBitSetToStringAndNumbers()
{
    BitSet bits(4);
    bits.set(0);
    bits.set(2);
    QCOMPARE(QString::fromStdString(bits.to_string()), QString("1010"));
    QCOMPARE(bits.to_ulong(), static_cast<unsigned long>(5));
    QCOMPARE(bits.to_ullong(), static_cast<unsigned long long>(5));
}

void TestLab5::testBitSetOperatorsAndOrNotXor()
{
    BitSet a(4);
    a.set(0);
    a.set(2);

    BitSet b(4);
    b.set(1);
    b.set(2);

    BitSet andResult = a & b;
    QCOMPARE(QString::fromStdString(andResult.to_string()), QString("0010"));

    BitSet orResult = a | b;
    QCOMPARE(QString::fromStdString(orResult.to_string()), QString("1110"));

    BitSet xorResult = a ^ b;
    QCOMPARE(QString::fromStdString(xorResult.to_string()), QString("1100"));

    BitSet notResult = ~a;
    QCOMPARE(QString::fromStdString(notResult.to_string()), QString("0101"));
}

QTEST_MAIN(TestLab5)

#include "tst_lab5.moc"
