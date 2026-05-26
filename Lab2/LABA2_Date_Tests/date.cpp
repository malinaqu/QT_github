#include "date.h"

#include <QDate>
#include <stdexcept>
#include <cmath>

Date::Date(int day, int month, int year)
{
    m_day = day;
    m_month = month;
    m_year = year;

    validate();
}

void Date::validate() const
{
    if (m_year < 1)
    {
        throw std::invalid_argument("Год не может быть меньше 1");
    }

    if (!QDate::isValid(m_year, m_month, m_day))
    {
        throw std::invalid_argument("Некорректная дата");
    }
}

int Date::day() const
{
    return m_day;
}

int Date::month() const
{
    return m_month;
}

int Date::year() const
{
    return m_year;
}

void Date::setDay(int day)
{
    int oldDay = m_day;
    m_day = day;

    try
    {
        validate();
    }
    catch (...)
    {
        m_day = oldDay;
        throw;
    }
}

void Date::setMonth(int month)
{
    int oldMonth = m_month;
    m_month = month;

    try
    {
        validate();
    }
    catch (...)
    {
        m_month = oldMonth;
        throw;
    }
}

void Date::setYear(int year)
{
    int oldYear = m_year;
    m_year = year;

    try
    {
        validate();
    }
    catch (...)
    {
        m_year = oldYear;
        throw;
    }
}

Date Date::NextDay() const
{
    QDate qdate(m_year, m_month, m_day);
    QDate next = qdate.addDays(1);

    return Date(next.day(), next.month(), next.year());
}

Date Date::PreviousDay() const
{
    if (m_day == 1 && m_month == 1 && m_year == 1)
    {
        throw std::out_of_range("Для 01.01.0001 предыдущая дата не существует");
    }

    QDate qdate(m_year, m_month, m_day);
    QDate previous = qdate.addDays(-1);

    return Date(previous.day(), previous.month(), previous.year());
}

bool Date::IsLeap() const
{
    return QDate::isLeapYear(m_year);
}

short Date::WeekNumber() const
{
    QDate qdate(m_year, m_month, m_day);
    return static_cast<short>(qdate.weekNumber());
}

int Date::DaysTillYourBirthday(Date birthdayDate) const
{
    QDate current(m_year, m_month, m_day);

    QDate birthday(current.year(), birthdayDate.month(), birthdayDate.day());

    if (!birthday.isValid())
    {
        birthday = QDate(current.year(), 2, 28);
    }

    if (birthday < current)
    {
        birthday = QDate(current.year() + 1, birthdayDate.month(), birthdayDate.day());

        if (!birthday.isValid())
        {
            birthday = QDate(current.year() + 1, 2, 28);
        }
    }

    return current.daysTo(birthday);
}

int Date::Duration(Date date) const
{
    QDate first(m_year, m_month, m_day);
    QDate second(date.year(), date.month(), date.day());

    return std::abs(first.daysTo(second));
}

QString Date::toString() const
{
    QDate qdate(m_year, m_month, m_day);
    return qdate.toString("dd.MM.yyyy");
}

Date Date::fromString(const QString &text)
{
    QString value = text.trimmed();

    QDate qdate = QDate::fromString(value, "dd.MM.yyyy");

    if (!qdate.isValid() || qdate.year() < 1)
    {
        throw std::invalid_argument("Дата должна быть в формате dd.MM.yyyy и не раньше 01.01.0001");
    }

    return Date(qdate.day(), qdate.month(), qdate.year());
}

Date Date::currentDate()
{
    QDate today = QDate::currentDate();
    return Date(today.day(), today.month(), today.year());
}
