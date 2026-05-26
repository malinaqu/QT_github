#ifndef WORKRECORD_КОПИЯ_H
#define WORKRECORD_КОПИЯ_H

#include <QString>
#include <QDate>
#include <QDateTime>

class WorkRecord
{
private:
    QString executorName;
    QString projectName;
    QString taskName;
    QDate completionDate;
    QDateTime startDateTime;
    QDateTime endDateTime;

public:
    WorkRecord();

    WorkRecord(const QString &executorName,
               const QString &projectName,
               const QString &taskName,
               const QDate &completionDate,
               const QDateTime &startDateTime,
               const QDateTime &endDateTime);

    QString getExecutorName() const;
    QString getProjectName() const;
    QString getTaskName() const;
    QDate getCompletionDate() const;
    QDateTime getStartDateTime() const;
    QDateTime getEndDateTime() const;

    void setExecutorName(const QString &value);
    void setProjectName(const QString &value);
    void setTaskName(const QString &value);
    void setCompletionDate(const QDate &value);
    void setStartDateTime(const QDateTime &value);
    void setEndDateTime(const QDateTime &value);

    double durationHours() const;

    QString toFileString() const;
    static WorkRecord fromFileString(const QString &line);
};

#endif // WORKRECORD_КОПИЯ_H
