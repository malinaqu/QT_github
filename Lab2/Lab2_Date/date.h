#ifndef DATE_H
#define DATE_H

#include <QString>

class Date
{
private:
    int m_day;
    int m_month;
    int m_year;

    void validate() const;

public:
    Date(int day = 1, int month = 1, int year = 2000);

    int day() const;
    int month() const;
    int year() const;

    void setDay(int day);
    void setMonth(int month);
    void setYear(int year);

    Date NextDay() const;
    Date PreviousDay() const;
    bool IsLeap() const;
    short WeekNumber() const;
    int DaysTillYourBirthday(Date birthdayDate) const;
    int Duration(Date date) const;

    QString toString() const;

    static Date fromString(const QString &text);
    static Date currentDate();
};

#endif // DATE_H
