#include "workfilemanager.h"

#include <QFile>
#include <QTextStream>
#include <stdexcept>

QVector<WorkRecord> WorkFileManager::loadFromFile(const QString &path)
{
    QVector<WorkRecord> records;

    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        throw std::runtime_error("Не удалось открыть файл");
    }

    QTextStream in(&file);

    while (!in.atEnd())
    {
        QString line = in.readLine().trimmed();

        if (!line.isEmpty())
        {
            records.append(WorkRecord::fromFileString(line));
        }
    }

    file.close();

    return records;
}

void WorkFileManager::saveToFile(const QString &path, const QVector<WorkRecord> &records)
{
    QFile file(path);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        throw std::runtime_error("Не удалось сохранить файл");
    }

    QTextStream out(&file);

    for (const WorkRecord &record : records)
    {
        out << record.toFileString() << "\n";
    }

    file.close();
}

void WorkFileManager::appendToFile(const QString &path, const WorkRecord &record)
{
    QFile file(path);

    if (!file.open(QIODevice::Append | QIODevice::Text))
    {
        throw std::runtime_error("Не удалось добавить запись в файл");
    }

    QTextStream out(&file);
    out << record.toFileString() << "\n";

    file.close();
}
