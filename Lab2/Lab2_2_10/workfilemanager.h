#ifndef WORKFILEMANAGER_H
#define WORKFILEMANAGER_H

#include <QString>
#include <QVector>

#include "workrecord.h"

class WorkFileManager
{
public:
    static QVector<WorkRecord> loadFromFile(const QString &path);
    static void saveToFile(const QString &path, const QVector<WorkRecord> &records);
    static void appendToFile(const QString &path, const WorkRecord &record);
};

#endif // WORKFILEMANAGER_H
