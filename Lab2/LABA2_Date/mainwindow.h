#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include <QString>

#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

#include "date.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    QVector<Date> dates;
    QString currentFilePath;

    QTableWidget *table;

    QLineEdit *dateEdit;
    QLineEdit *birthdayEdit;

    QLabel *fileLabel;
    QLabel *birthdayResultLabel;

    QPushButton *openButton;
    QPushButton *addButton;
    QPushButton *editButton;
    QPushButton *deleteButton;
    QPushButton *birthdayButton;
    QPushButton *refreshButton;
    QPushButton *clearButton;

    void createInterface();
    void setupTable();
    void refreshTable();

    void loadDatesFromFile(const QString &path);
    void rewriteFile();
    void appendDateToFile(const Date &date);
    void overwriteDateInFile(int row, const Date &date);

    Date getDateFromInput() const;
    int selectedRow() const;

private slots:
    void openFile();
    void addDate();
    void editSelectedDate();
    void deleteSelectedDate();
    void calculateBirthday();
    void refreshData();
    void clearInput();

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
};

#endif // MAINWINDOW_H
