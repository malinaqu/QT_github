#include <QtTest>
#include <stdexcept>

#include "date.h"

class TestDate : public QObject
{
    Q_OBJECT

private slots:
    void testNextDaySimple();
    void testNextDayMonthChange();
    void testNextDayYearChange();
    void testNextDayLeapFebruary();

    void testPreviousDaySimple();
    void testPreviousDayLeapFebruary();
    void testPreviousDayMinimumDate();

    void testIsLeapTrue();
    void testIsLeapFalse();

    void testWeekNumber();

    void testDuration();

    void testDaysTillYourBirthday();

    void testFromStringCorrect();
    void testFromStringIncorrect();
};

void TestDate::testNextDaySimple()
{
    Date date(24, 4, 2000);
    Date result = date.NextDay();

    QCOMPARE(result.toString(), QString("25.04.2000"));
}

void TestDate::testNextDayMonthChange()
{
    Date date(31, 1, 2024);
    Date result = date.NextDay();

    QCOMPARE(result.toString(), QString("01.02.2024"));
}

void TestDate::testNextDayYearChange()
{
    Date date(31, 12, 2021);
    Date result = date.NextDay();

    QCOMPARE(result.toString(), QString("01.01.2022"));
}

void TestDate::testNextDayLeapFebruary()
{
    Date date(28, 2, 2024);
    Date result = date.NextDay();

    QCOMPARE(result.toString(), QString("29.02.2024"));
}

void TestDate::testPreviousDaySimple()
{
    Date date(25, 4, 2000);
    Date result = date.PreviousDay();

    QCOMPARE(result.toString(), QString("24.04.2000"));
}

void TestDate::testPreviousDayLeapFebruary()
{
    Date date(1, 3, 2024);
    Date result = date.PreviousDay();

    QCOMPARE(result.toString(), QString("29.02.2024"));
}

void TestDate::testPreviousDayMinimumDate()
{
    Date date(1, 1, 1);

    QVERIFY_EXCEPTION_THROWN(date.PreviousDay(), std::out_of_range);
}

void TestDate::testIsLeapTrue()
{
    Date date(29, 2, 2000);

    QVERIFY(date.IsLeap());
}

void TestDate::testIsLeapFalse()
{
    Date date(1, 3, 1900);

    QVERIFY(!date.IsLeap());
}

void TestDate::testWeekNumber()
{
    Date date(1, 1, 2024);

    QCOMPARE(date.WeekNumber(), static_cast<short>(1));
}

void TestDate::testDuration()
{
    Date first(1, 1, 2024);
    Date second(10, 1, 2024);

    QCOMPARE(first.Duration(second), 9);
}

void TestDate::testDaysTillYourBirthday()
{
    Date current(1, 1, 2024);
    Date birthday(10, 1, 2000);

    QCOMPARE(current.DaysTillYourBirthday(birthday), 9);
}

void TestDate::testFromStringCorrect()
{
    Date date = Date::fromString("24.04.2000");

    QCOMPARE(date.day(), 24);
    QCOMPARE(date.month(), 4);
    QCOMPARE(date.year(), 2000);
    QCOMPARE(date.toString(), QString("24.04.2000"));
}

void TestDate::testFromStringIncorrect()
{
    QVERIFY_EXCEPTION_THROWN(Date::fromString("30.02.2024"), std::invalid_argument);
}

QTEST_MAIN(TestDate)

#include "tst_testdate.moc"
