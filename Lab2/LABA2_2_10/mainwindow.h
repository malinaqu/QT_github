#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include <QString>

#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QTextEdit>
#include <QLabel>
#include <QComboBox>

#include "workrecord.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    QVector<WorkRecord> records;
    QString currentFilePath;

    QLineEdit *executorEdit;
    QLineEdit *projectEdit;
    QLineEdit *taskEdit;
    QLineEdit *completionDateEdit;
    QLineEdit *startDateTimeEdit;
    QLineEdit *endDateTimeEdit;
    QLineEdit *searchExecutorEdit;

    QComboBox *sortComboBox;

    QPushButton *openButton;
    QPushButton *saveButton;
    QPushButton *addButton;
    QPushButton *editButton;
    QPushButton *deleteButton;
    QPushButton *sortButton;
    QPushButton *clearInputButton;

    QPushButton *projectsButton;
    QPushButton *todayTasksButton;
    QPushButton *monthTimeButton;

    QLabel *fileLabel;

    QTableWidget *table;
    QTextEdit *resultMemo;

    void createInterface();
    void setupTable();

    void refreshTable();
    void refreshTable(const QVector<WorkRecord> &data);

    WorkRecord getRecordFromInput() const;
    int selectedRow() const;

    QVector<WorkRecord> projectsSortedByCompletionDate() const;
    QVector<WorkRecord> tasksOfEmployeeToday(const QString &executor) const;
    QString employeesTotalTimeForLastMonth() const;

private slots:
    void openFile();
    void saveFile();
    void addRecord();
    void editSelectedRecord();
    void deleteSelectedRecord();
    void sortRecords();
    void clearInput();

    void showProjectsSorted();
    void showTodayTasks();
    void showMonthTime();

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
};

#endif // MAINWINDOW_H
