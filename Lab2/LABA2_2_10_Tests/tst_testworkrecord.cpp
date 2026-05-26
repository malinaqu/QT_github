#include <QtTest>
#include <stdexcept>
#include <QFile>

#include "workrecord.h"
#include "workfilemanager.h"

class TestWorkRecord : public QObject
{
    Q_OBJECT

private slots:
    void testConstructorCorrectData();

    void testEmptyExecutorValidation();
    void testEmptyProjectValidation();
    void testEmptyTaskValidation();

    void testInvalidCompletionDate();
    void testInvalidStartDateTime();
    void testInvalidEndDateTime();
    void testEndBeforeStartValidation();

    void testDurationHours();
    void testDurationWithMinutes();

    void testToFileString();
    void testFromFileStringCorrect();
    void testFromFileStringIncorrectParts();
    void testFromFileStringIncorrectDate();
    void testFromFileStringIncorrectEndBeforeStart();

    void testSetExecutorName();
    void testSetProjectName();
    void testSetTaskName();
    void testSetCompletionDate();
    void testSetStartDateTime();
    void testSetEndDateTime();

    void testFileManagerSaveAndLoad();
    void testFileManagerAppend();
};

void TestWorkRecord::testConstructorCorrectData()
{
    WorkRecord record("Иванов И.И.",
                      "Project Alpha",
                      "Разработка интерфейса",
                      QDate(2024, 5, 10),
                      QDateTime(QDate(2024, 5, 1), QTime(10, 0)),
                      QDateTime(QDate(2024, 5, 1), QTime(14, 0)));

    QCOMPARE(record.getExecutorName(), QString("Иванов И.И."));
    QCOMPARE(record.getProjectName(), QString("Project Alpha"));
    QCOMPARE(record.getTaskName(), QString("Разработка интерфейса"));
    QCOMPARE(record.getCompletionDate(), QDate(2024, 5, 10));
    QCOMPARE(record.getStartDateTime(), QDateTime(QDate(2024, 5, 1), QTime(10, 0)));
    QCOMPARE(record.getEndDateTime(), QDateTime(QDate(2024, 5, 1), QTime(14, 0)));
}

void TestWorkRecord::testEmptyExecutorValidation()
{
    QVERIFY_EXCEPTION_THROWN(
        WorkRecord("",
                   "Project Alpha",
                   "Task",
                   QDate(2024, 5, 10),
                   QDateTime(QDate(2024, 5, 1), QTime(10, 0)),
                   QDateTime(QDate(2024, 5, 1), QTime(14, 0))),
        std::invalid_argument
        );
}

void TestWorkRecord::testEmptyProjectValidation()
{
    QVERIFY_EXCEPTION_THROWN(
        WorkRecord("Иванов И.И.",
                   "",
                   "Task",
                   QDate(2024, 5, 10),
                   QDateTime(QDate(2024, 5, 1), QTime(10, 0)),
                   QDateTime(QDate(2024, 5, 1), QTime(14, 0))),
        std::invalid_argument
        );
}

void TestWorkRecord::testEmptyTaskValidation()
{
    QVERIFY_EXCEPTION_THROWN(
        WorkRecord("Иванов И.И.",
                   "Project Alpha",
                   "",
                   QDate(2024, 5, 10),
                   QDateTime(QDate(2024, 5, 1), QTime(10, 0)),
                   QDateTime(QDate(2024, 5, 1), QTime(14, 0))),
        std::invalid_argument
        );
}

void TestWorkRecord::testInvalidCompletionDate()
{
    QVERIFY_EXCEPTION_THROWN(
        WorkRecord("Иванов И.И.",
                   "Project Alpha",
                   "Task",
                   QDate(),
                   QDateTime(QDate(2024, 5, 1), QTime(10, 0)),
                   QDateTime(QDate(2024, 5, 1), QTime(14, 0))),
        std::invalid_argument
        );
}

void TestWorkRecord::testInvalidStartDateTime()
{
    QVERIFY_EXCEPTION_THROWN(
        WorkRecord("Иванов И.И.",
                   "Project Alpha",
                   "Task",
                   QDate(2024, 5, 10),
                   QDateTime(),
                   QDateTime(QDate(2024, 5, 1), QTime(14, 0))),
        std::invalid_argument
        );
}

void TestWorkRecord::testInvalidEndDateTime()
{
    QVERIFY_EXCEPTION_THROWN(
        WorkRecord("Иванов И.И.",
                   "Project Alpha",
                   "Task",
                   QDate(2024, 5, 10),
                   QDateTime(QDate(2024, 5, 1), QTime(10, 0)),
                   QDateTime()),
        std::invalid_argument
        );
}

void TestWorkRecord::testEndBeforeStartValidation()
{
    QVERIFY_EXCEPTION_THROWN(
        WorkRecord("Иванов И.И.",
                   "Project Alpha",
                   "Task",
                   QDate(2024, 5, 10),
                   QDateTime(QDate(2024, 5, 1), QTime(14, 0)),
                   QDateTime(QDate(2024, 5, 1), QTime(10, 0))),
        std::invalid_argument
        );
}

void TestWorkRecord::testDurationHours()
{
    WorkRecord record("Иванов И.И.",
                      "Project Alpha",
                      "Task",
                      QDate(2024, 5, 10),
                      QDateTime(QDate(2024, 5, 1), QTime(10, 0)),
                      QDateTime(QDate(2024, 5, 1), QTime(14, 0)));

    QCOMPARE(record.durationHours(), 4.0);
}

void TestWorkRecord::testDurationWithMinutes()
{
    WorkRecord record("Иванов И.И.",
                      "Project Alpha",
                      "Task",
                      QDate(2024, 5, 10),
                      QDateTime(QDate(2024, 5, 1), QTime(10, 0)),
                      QDateTime(QDate(2024, 5, 1), QTime(11, 30)));

    QCOMPARE(record.durationHours(), 1.5);
}

void TestWorkRecord::testToFileString()
{
    WorkRecord record("Иванов И.И.",
                      "Project Alpha",
                      "Task",
                      QDate(2024, 5, 10),
                      QDateTime(QDate(2024, 5, 1), QTime(10, 0)),
                      QDateTime(QDate(2024, 5, 1), QTime(14, 0)));

    QString expected = "Иванов И.И.;Project Alpha;Task;10.05.2024;01.05.2024 10:00;01.05.2024 14:00";

    QCOMPARE(record.toFileString(), expected);
}

void TestWorkRecord::testFromFileStringCorrect()
{
    QString line = "Иванов И.И.;Project Alpha;Task;10.05.2024;01.05.2024 10:00;01.05.2024 14:00";

    WorkRecord record = WorkRecord::fromFileString(line);

    QCOMPARE(record.getExecutorName(), QString("Иванов И.И."));
    QCOMPARE(record.getProjectName(), QString("Project Alpha"));
    QCOMPARE(record.getTaskName(), QString("Task"));
    QCOMPARE(record.getCompletionDate(), QDate(2024, 5, 10));
    QCOMPARE(record.getStartDateTime(), QDateTime(QDate(2024, 5, 1), QTime(10, 0)));
    QCOMPARE(record.getEndDateTime(), QDateTime(QDate(2024, 5, 1), QTime(14, 0)));
}

void TestWorkRecord::testFromFileStringIncorrectParts()
{
    QString line = "Иванов И.И.;Project Alpha;Task";

    QVERIFY_EXCEPTION_THROWN(
        WorkRecord::fromFileString(line),
        std::invalid_argument
        );
}

void TestWorkRecord::testFromFileStringIncorrectDate()
{
    QString line = "Иванов И.И.;Project Alpha;Task;31.02.2024;01.05.2024 10:00;01.05.2024 14:00";

    QVERIFY_EXCEPTION_THROWN(
        WorkRecord::fromFileString(line),
        std::invalid_argument
        );
}

void TestWorkRecord::testFromFileStringIncorrectEndBeforeStart()
{
    QString line = "Иванов И.И.;Project Alpha;Task;10.05.2024;01.05.2024 14:00;01.05.2024 10:00";

    QVERIFY_EXCEPTION_THROWN(
        WorkRecord::fromFileString(line),
        std::invalid_argument
        );
}

void TestWorkRecord::testSetExecutorName()
{
    WorkRecord record;

    record.setExecutorName("Петров П.П.");

    QCOMPARE(record.getExecutorName(), QString("Петров П.П."));
}

void TestWorkRecord::testSetProjectName()
{
    WorkRecord record;

    record.setProjectName("Project Beta");

    QCOMPARE(record.getProjectName(), QString("Project Beta"));
}

void TestWorkRecord::testSetTaskName()
{
    WorkRecord record;

    record.setTaskName("Тестирование");

    QCOMPARE(record.getTaskName(), QString("Тестирование"));
}

void TestWorkRecord::testSetCompletionDate()
{
    WorkRecord record;

    record.setCompletionDate(QDate(2024, 6, 15));

    QCOMPARE(record.getCompletionDate(), QDate(2024, 6, 15));
}

void TestWorkRecord::testSetStartDateTime()
{
    WorkRecord record;

    QDateTime start(QDate(2024, 6, 15), QTime(9, 30));
    record.setStartDateTime(start);

    QCOMPARE(record.getStartDateTime(), start);
}

void TestWorkRecord::testSetEndDateTime()
{
    WorkRecord record;

    QDateTime start(QDate(2024, 6, 15), QTime(9, 30));
    QDateTime end(QDate(2024, 6, 15), QTime(12, 30));

    record.setStartDateTime(start);
    record.setEndDateTime(end);

    QCOMPARE(record.getEndDateTime(), end);
}

void TestWorkRecord::testFileManagerSaveAndLoad()
{
    QString path = "test_workrecords_save_load.txt";

    QVector<WorkRecord> records;

    records.append(WorkRecord("Иванов И.И.",
                              "Project Alpha",
                              "Task 1",
                              QDate(2024, 5, 10),
                              QDateTime(QDate(2024, 5, 1), QTime(10, 0)),
                              QDateTime(QDate(2024, 5, 1), QTime(14, 0))));

    records.append(WorkRecord("Петров П.П.",
                              "Project Beta",
                              "Task 2",
                              QDate(2024, 6, 20),
                              QDateTime(QDate(2024, 6, 1), QTime(9, 0)),
                              QDateTime(QDate(2024, 6, 1), QTime(17, 0))));

    WorkFileManager::saveToFile(path, records);

    QVector<WorkRecord> loaded = WorkFileManager::loadFromFile(path);

    QCOMPARE(loaded.size(), 2);
    QCOMPARE(loaded[0].getExecutorName(), QString("Иванов И.И."));
    QCOMPARE(loaded[1].getProjectName(), QString("Project Beta"));

    QFile::remove(path);
}

void TestWorkRecord::testFileManagerAppend()
{
    QString path = "test_workrecords_append.txt";

    QVector<WorkRecord> empty;
    WorkFileManager::saveToFile(path, empty);

    WorkRecord record("Сидоров С.С.",
                      "Project Gamma",
                      "Task 3",
                      QDate(2024, 7, 15),
                      QDateTime(QDate(2024, 7, 1), QTime(8, 0)),
                      QDateTime(QDate(2024, 7, 1), QTime(12, 0)));

    WorkFileManager::appendToFile(path, record);

    QVector<WorkRecord> loaded = WorkFileManager::loadFromFile(path);

    QCOMPARE(loaded.size(), 1);
    QCOMPARE(loaded[0].getExecutorName(), QString("Сидоров С.С."));
    QCOMPARE(loaded[0].getProjectName(), QString("Project Gamma"));

    QFile::remove(path);
}

QTEST_MAIN(TestWorkRecord)

#include "tst_testworkrecord.moc"
