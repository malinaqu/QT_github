#include "mainwindow.h"
#include "workfilemanager.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QHeaderView>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QDate>
#include <QTime>
#include <QMap>
#include <QSet>

#include <algorithm>
#include <stdexcept>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    createInterface();
    setupTable();
    refreshTable();
}

MainWindow::~MainWindow()
{
}

void MainWindow::createInterface()
{
    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    fileLabel = new QLabel("Файл не открыт", this);

    openButton = new QPushButton("Открыть файл", this);
    saveButton = new QPushButton("Сохранить файл", this);

    QHBoxLayout *fileLayout = new QHBoxLayout();
    fileLayout->addWidget(openButton);
    fileLayout->addWidget(saveButton);
    fileLayout->addWidget(fileLabel);

    executorEdit = new QLineEdit(this);
    projectEdit = new QLineEdit(this);
    taskEdit = new QLineEdit(this);
    completionDateEdit = new QLineEdit(this);
    startDateTimeEdit = new QLineEdit(this);
    endDateTimeEdit = new QLineEdit(this);

    executorEdit->setPlaceholderText("ФИО исполнителя");
    projectEdit->setPlaceholderText("Название проекта");
    taskEdit->setPlaceholderText("Задание");
    completionDateEdit->setPlaceholderText("Дата выполнения: dd.MM.yyyy");
    startDateTimeEdit->setPlaceholderText("Начало: dd.MM.yyyy HH:mm");
    endDateTimeEdit->setPlaceholderText("Окончание: dd.MM.yyyy HH:mm");

    QGridLayout *inputLayout = new QGridLayout();

    inputLayout->addWidget(new QLabel("ФИО исполнителя:"), 0, 0);
    inputLayout->addWidget(executorEdit, 0, 1);

    inputLayout->addWidget(new QLabel("Проект:"), 0, 2);
    inputLayout->addWidget(projectEdit, 0, 3);

    inputLayout->addWidget(new QLabel("Задание:"), 1, 0);
    inputLayout->addWidget(taskEdit, 1, 1);

    inputLayout->addWidget(new QLabel("Дата выполнения:"), 1, 2);
    inputLayout->addWidget(completionDateEdit, 1, 3);

    inputLayout->addWidget(new QLabel("Начало работы:"), 2, 0);
    inputLayout->addWidget(startDateTimeEdit, 2, 1);

    inputLayout->addWidget(new QLabel("Окончание работы:"), 2, 2);
    inputLayout->addWidget(endDateTimeEdit, 2, 3);

    addButton = new QPushButton("Добавить", this);
    editButton = new QPushButton("Изменить выбранную", this);
    deleteButton = new QPushButton("Удалить выбранную", this);
    clearInputButton = new QPushButton("Очистить ввод", this);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(editButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addWidget(clearInputButton);

    sortComboBox = new QComboBox(this);
    sortComboBox->addItem("По дате окончания работы");
    sortComboBox->addItem("По ФИО исполнителя");
    sortComboBox->addItem("По названию проекта");

    sortButton = new QPushButton("Сортировать", this);

    QHBoxLayout *sortLayout = new QHBoxLayout();
    sortLayout->addWidget(new QLabel("Сортировка:"));
    sortLayout->addWidget(sortComboBox);
    sortLayout->addWidget(sortButton);

    searchExecutorEdit = new QLineEdit(this);
    searchExecutorEdit->setPlaceholderText("ФИО сотрудника для задач за текущие сутки");

    projectsButton = new QPushButton("Все проекты по дате завершения", this);
    todayTasksButton = new QPushButton("Задачи сотрудника за сегодня", this);
    monthTimeButton = new QPushButton("Суммарное время за прошлый месяц", this);

    QHBoxLayout *reportLayout = new QHBoxLayout();
    reportLayout->addWidget(projectsButton);
    reportLayout->addWidget(searchExecutorEdit);
    reportLayout->addWidget(todayTasksButton);
    reportLayout->addWidget(monthTimeButton);

    table = new QTableWidget(this);

    resultMemo = new QTextEdit(this);
    resultMemo->setReadOnly(true);
    resultMemo->setPlaceholderText("Здесь будут результаты запросов");

    mainLayout->addLayout(fileLayout);
    mainLayout->addLayout(inputLayout);
    mainLayout->addLayout(buttonLayout);
    mainLayout->addLayout(sortLayout);
    mainLayout->addLayout(reportLayout);
    mainLayout->addWidget(table);
    mainLayout->addWidget(resultMemo);

    setCentralWidget(central);

    connect(openButton, SIGNAL(clicked()), this, SLOT(openFile()));
    connect(saveButton, SIGNAL(clicked()), this, SLOT(saveFile()));
    connect(addButton, SIGNAL(clicked()), this, SLOT(addRecord()));
    connect(editButton, SIGNAL(clicked()), this, SLOT(editSelectedRecord()));
    connect(deleteButton, SIGNAL(clicked()), this, SLOT(deleteSelectedRecord()));
    connect(clearInputButton, SIGNAL(clicked()), this, SLOT(clearInput()));
    connect(sortButton, SIGNAL(clicked()), this, SLOT(sortRecords()));

    connect(projectsButton, SIGNAL(clicked()), this, SLOT(showProjectsSorted()));
    connect(todayTasksButton, SIGNAL(clicked()), this, SLOT(showTodayTasks()));
    connect(monthTimeButton, SIGNAL(clicked()), this, SLOT(showMonthTime()));

    setWindowTitle("Лабораторная работа 2 — задание 2 — вариант 10");
    resize(1350, 760);
}

void MainWindow::setupTable()
{
    table->setColumnCount(7);

    QStringList headers;

    headers << "ФИО исполнителя"
            << "Проект"
            << "Задание"
            << "Дата выполнения"
            << "Начало работы"
            << "Окончание работы"
            << "Часы";

    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

void MainWindow::refreshTable()
{
    refreshTable(records);
}

void MainWindow::refreshTable(const QVector<WorkRecord> &data)
{
    table->setRowCount(data.size());

    for (int i = 0; i < data.size(); ++i)
    {
        const WorkRecord &record = data[i];

        table->setItem(i, 0, new QTableWidgetItem(record.getExecutorName()));
        table->setItem(i, 1, new QTableWidgetItem(record.getProjectName()));
        table->setItem(i, 2, new QTableWidgetItem(record.getTaskName()));
        table->setItem(i, 3, new QTableWidgetItem(record.getCompletionDate().toString("dd.MM.yyyy")));
        table->setItem(i, 4, new QTableWidgetItem(record.getStartDateTime().toString("dd.MM.yyyy HH:mm")));
        table->setItem(i, 5, new QTableWidgetItem(record.getEndDateTime().toString("dd.MM.yyyy HH:mm")));
        table->setItem(i, 6, new QTableWidgetItem(QString::number(record.durationHours(), 'f', 2)));
    }
}

WorkRecord MainWindow::getRecordFromInput() const
{
    QString executor = executorEdit->text().trimmed();
    QString project = projectEdit->text().trimmed();
    QString task = taskEdit->text().trimmed();

    QDate completion = QDate::fromString(completionDateEdit->text().trimmed(), "dd.MM.yyyy");
    QDateTime start = QDateTime::fromString(startDateTimeEdit->text().trimmed(), "dd.MM.yyyy HH:mm");
    QDateTime end = QDateTime::fromString(endDateTimeEdit->text().trimmed(), "dd.MM.yyyy HH:mm");

    return WorkRecord(executor, project, task, completion, start, end);
}

int MainWindow::selectedRow() const
{
    QList<QTableWidgetSelectionRange> ranges = table->selectedRanges();

    if (ranges.isEmpty())
    {
        return -1;
    }

    return ranges.first().topRow();
}

void MainWindow::openFile()
{
    QString path = QFileDialog::getOpenFileName(
        this,
        "Открыть файл",
        "",
        "Текстовые файлы (*.txt)"
        );

    if (path.isEmpty())
    {
        return;
    }

    try
    {
        records = WorkFileManager::loadFromFile(path);
        currentFilePath = path;

        fileLabel->setText("Файл: " + currentFilePath);

        refreshTable();
        resultMemo->setText("Файл успешно открыт.");
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::saveFile()
{
    try
    {
        if (currentFilePath.isEmpty())
        {
            currentFilePath = QFileDialog::getSaveFileName(
                this,
                "Сохранить файл",
                "",
                "Текстовые файлы (*.txt)"
                );

            if (currentFilePath.isEmpty())
            {
                return;
            }
        }

        WorkFileManager::saveToFile(currentFilePath, records);
        fileLabel->setText("Файл: " + currentFilePath);

        QMessageBox::information(this, "Сохранение", "Файл успешно сохранён");
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::addRecord()
{
    try
    {
        WorkRecord record = getRecordFromInput();

        records.append(record);

        if (!currentFilePath.isEmpty())
        {
            WorkFileManager::appendToFile(currentFilePath, record);
        }

        refreshTable();
        clearInput();
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::editSelectedRecord()
{
    try
    {
        int row = selectedRow();

        if (row < 0 || row >= records.size())
        {
            throw std::runtime_error("Выберите запись в таблице");
        }

        records[row] = getRecordFromInput();

        if (!currentFilePath.isEmpty())
        {
            WorkFileManager::saveToFile(currentFilePath, records);
        }

        refreshTable();
        clearInput();
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::deleteSelectedRecord()
{
    try
    {
        int row = selectedRow();

        if (row < 0 || row >= records.size())
        {
            throw std::runtime_error("Выберите запись в таблице");
        }

        records.removeAt(row);

        if (!currentFilePath.isEmpty())
        {
            WorkFileManager::saveToFile(currentFilePath, records);
        }

        refreshTable();
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::sortRecords()
{
    int index = sortComboBox->currentIndex();

    if (index == 0)
    {
        std::sort(records.begin(), records.end(), [](const WorkRecord &a, const WorkRecord &b)
                  {
                      return a.getEndDateTime() < b.getEndDateTime();
                  });
    }
    else if (index == 1)
    {
        std::sort(records.begin(), records.end(), [](const WorkRecord &a, const WorkRecord &b)
                  {
                      return a.getExecutorName().toLower() < b.getExecutorName().toLower();
                  });
    }
    else if (index == 2)
    {
        std::sort(records.begin(), records.end(), [](const WorkRecord &a, const WorkRecord &b)
                  {
                      return a.getProjectName().toLower() < b.getProjectName().toLower();
                  });
    }

    refreshTable();

    if (!currentFilePath.isEmpty())
    {
        WorkFileManager::saveToFile(currentFilePath, records);
    }
}

void MainWindow::clearInput()
{
    executorEdit->clear();
    projectEdit->clear();
    taskEdit->clear();
    completionDateEdit->clear();
    startDateTimeEdit->clear();
    endDateTimeEdit->clear();
}

QVector<WorkRecord> MainWindow::projectsSortedByCompletionDate() const
{
    QVector<WorkRecord> result = records;

    std::sort(result.begin(), result.end(), [](const WorkRecord &a, const WorkRecord &b)
              {
                  return a.getCompletionDate() < b.getCompletionDate();
              });

    return result;
}

QVector<WorkRecord> MainWindow::tasksOfEmployeeToday(const QString &executor) const
{
    QVector<WorkRecord> result;
    QDate today = QDate::currentDate();

    for (const WorkRecord &record : records)
    {
        bool sameExecutor = record.getExecutorName().compare(executor, Qt::CaseInsensitive) == 0;

        bool workedToday = record.getStartDateTime().date() <= today &&
                           record.getEndDateTime().date() >= today;

        if (sameExecutor && workedToday)
        {
            result.append(record);
        }
    }

    return result;
}

QString MainWindow::employeesTotalTimeForLastMonth() const
{
    QDate today = QDate::currentDate();

    QDate firstDayThisMonth(today.year(), today.month(), 1);
    QDate firstDayLastMonth = firstDayThisMonth.addMonths(-1);
    QDate lastDayLastMonth = firstDayThisMonth.addDays(-1);

    QMap<QString, double> totals;

    for (const WorkRecord &record : records)
    {
        QDate startDate = record.getStartDateTime().date();

        if (startDate >= firstDayLastMonth && startDate <= lastDayLastMonth)
        {
            totals[record.getExecutorName()] += record.durationHours();
        }
    }

    QString result;

    result += "Суммарное время работы сотрудников за прошедший месяц:\n";
    result += firstDayLastMonth.toString("dd.MM.yyyy") + " - " + lastDayLastMonth.toString("dd.MM.yyyy") + "\n\n";

    if (totals.isEmpty())
    {
        result += "Нет данных за прошедший месяц.";
        return result;
    }

    for (auto it = totals.begin(); it != totals.end(); ++it)
    {
        result += it.key() + ": " + QString::number(it.value(), 'f', 2) + " ч.\n";
    }

    return result;
}

void MainWindow::showProjectsSorted()
{
    QVector<WorkRecord> sorted = projectsSortedByCompletionDate();

    refreshTable(sorted);

    resultMemo->clear();
    resultMemo->append("Список всех проектов фирмы, отсортированных по дате завершения работы:\n");

    QSet<QString> printedProjects;

    for (const WorkRecord &record : sorted)
    {
        QString key = record.getProjectName() + "|" + record.getCompletionDate().toString("dd.MM.yyyy");

        if (!printedProjects.contains(key))
        {
            resultMemo->append(record.getCompletionDate().toString("dd.MM.yyyy") + " — " + record.getProjectName());
            printedProjects.insert(key);
        }
    }
}

void MainWindow::showTodayTasks()
{
    QString executor = searchExecutorEdit->text().trimmed();

    if (executor.isEmpty())
    {
        QMessageBox::warning(this, "Ошибка", "Введите ФИО сотрудника");
        return;
    }

    QVector<WorkRecord> result = tasksOfEmployeeToday(executor);

    refreshTable(result);

    resultMemo->clear();
    resultMemo->append("Список всех задач, работа над которыми велась сотрудником за текущие сутки:");
    resultMemo->append("Сотрудник: " + executor + "\n");

    if (result.isEmpty())
    {
        resultMemo->append("Нет задач за текущие сутки.");
        return;
    }

    for (const WorkRecord &record : result)
    {
        resultMemo->append(record.getProjectName() + " — " + record.getTaskName());
    }
}

void MainWindow::showMonthTime()
{
    resultMemo->setText(employeesTotalTimeForLastMonth());
}
