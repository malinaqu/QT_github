#include "workrecord.h"

#include <QStringList>
#include <stdexcept>

WorkRecord::WorkRecord()
{
    executorName = "Не указано";
    projectName = "Не указано";
    taskName = "Не указано";
    completionDate = QDate::currentDate();
    startDateTime = QDateTime::currentDateTime();
    endDateTime = QDateTime::currentDateTime();
}

WorkRecord::WorkRecord(const QString &executorName,
                       const QString &projectName,
                       const QString &taskName,
                       const QDate &completionDate,
                       const QDateTime &startDateTime,
                       const QDateTime &endDateTime)
{
    setExecutorName(executorName);
    setProjectName(projectName);
    setTaskName(taskName);
    setCompletionDate(completionDate);
    setStartDateTime(startDateTime);
    setEndDateTime(endDateTime);
}

QString WorkRecord::getExecutorName() const
{
    return executorName;
}

QString WorkRecord::getProjectName() const
{
    return projectName;
}

QString WorkRecord::getTaskName() const
{
    return taskName;
}

QDate WorkRecord::getCompletionDate() const
{
    return completionDate;
}

QDateTime WorkRecord::getStartDateTime() const
{
    return startDateTime;
}

QDateTime WorkRecord::getEndDateTime() const
{
    return endDateTime;
}

void WorkRecord::setExecutorName(const QString &value)
{
    if (value.trimmed().isEmpty())
    {
        throw std::invalid_argument("ФИО исполнителя не может быть пустым");
    }

    executorName = value.trimmed();
}

void WorkRecord::setProjectName(const QString &value)
{
    if (value.trimmed().isEmpty())
    {
        throw std::invalid_argument("Название проекта не может быть пустым");
    }

    projectName = value.trimmed();
}

void WorkRecord::setTaskName(const QString &value)
{
    if (value.trimmed().isEmpty())
    {
        throw std::invalid_argument("Задание не может быть пустым");
    }

    taskName = value.trimmed();
}

void WorkRecord::setCompletionDate(const QDate &value)
{
    if (!value.isValid())
    {
        throw std::invalid_argument("Некорректная дата выполнения");
    }

    completionDate = value;
}

void WorkRecord::setStartDateTime(const QDateTime &value)
{
    if (!value.isValid())
    {
        throw std::invalid_argument("Некорректная дата начала работы");
    }

    startDateTime = value;
}

void WorkRecord::setEndDateTime(const QDateTime &value)
{
    if (!value.isValid())
    {
        throw std::invalid_argument("Некорректная дата окончания работы");
    }

    if (value < startDateTime)
    {
        throw std::invalid_argument("Дата окончания не может быть раньше даты начала");
    }

    endDateTime = value;
}

double WorkRecord::durationHours() const
{
    qint64 seconds = startDateTime.secsTo(endDateTime);
    return seconds / 3600.0;
}

QString WorkRecord::toFileString() const
{
    return executorName + ";" +
           projectName + ";" +
           taskName + ";" +
           completionDate.toString("dd.MM.yyyy") + ";" +
           startDateTime.toString("dd.MM.yyyy HH:mm") + ";" +
           endDateTime.toString("dd.MM.yyyy HH:mm");
}

WorkRecord WorkRecord::fromFileString(const QString &line)
{
    QStringList parts = line.split(";");

    if (parts.size() != 6)
    {
        throw std::invalid_argument("Некорректная строка файла");
    }

    QString executor = parts[0].trimmed();
    QString project = parts[1].trimmed();
    QString task = parts[2].trimmed();

    QDate completion = QDate::fromString(parts[3].trimmed(), "dd.MM.yyyy");
    QDateTime start = QDateTime::fromString(parts[4].trimmed(), "dd.MM.yyyy HH:mm");
    QDateTime end = QDateTime::fromString(parts[5].trimmed(), "dd.MM.yyyy HH:mm");

    return WorkRecord(executor, project, task, completion, start, end);
}
