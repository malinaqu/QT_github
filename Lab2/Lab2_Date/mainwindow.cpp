#include "mainwindow.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QHeaderView>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QRegularExpression>
#include <QRegularExpressionMatchIterator>

#include <stdexcept>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    createInterface();
    setupTable();
}

MainWindow::~MainWindow()
{
}

void MainWindow::createInterface()
{
    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    fileLabel = new QLabel("Файл не открыт", this);

    openButton = new QPushButton("Открыть txt файл", this);
    refreshButton = new QPushButton("Обновить таблицу", this);

    QHBoxLayout *fileLayout = new QHBoxLayout();
    fileLayout->addWidget(openButton);
    fileLayout->addWidget(refreshButton);
    fileLayout->addWidget(fileLabel);

    dateEdit = new QLineEdit(this);
    dateEdit->setPlaceholderText("Введите дату: dd.MM.yyyy");

    addButton = new QPushButton("Добавить дату", this);
    editButton = new QPushButton("Изменить выбранную дату", this);
    deleteButton = new QPushButton("Удалить выбранную дату", this);
    clearButton = new QPushButton("Очистить ввод", this);

    QHBoxLayout *dateLayout = new QHBoxLayout();
    dateLayout->addWidget(dateEdit);
    dateLayout->addWidget(addButton);
    dateLayout->addWidget(editButton);
    dateLayout->addWidget(deleteButton);
    dateLayout->addWidget(clearButton);

    birthdayEdit = new QLineEdit(this);
    birthdayEdit->setPlaceholderText("Дата рождения: dd.MM.yyyy");

    birthdayButton = new QPushButton("Дней до дня рождения", this);
    birthdayResultLabel = new QLabel("Результат: -", this);

    QHBoxLayout *birthdayLayout = new QHBoxLayout();
    birthdayLayout->addWidget(birthdayEdit);
    birthdayLayout->addWidget(birthdayButton);
    birthdayLayout->addWidget(birthdayResultLabel);

    table = new QTableWidget(this);

    mainLayout->addLayout(fileLayout);
    mainLayout->addLayout(dateLayout);
    mainLayout->addLayout(birthdayLayout);
    mainLayout->addWidget(table);

    setCentralWidget(central);

    connect(openButton, SIGNAL(clicked()), this, SLOT(openFile()));
    connect(addButton, SIGNAL(clicked()), this, SLOT(addDate()));
    connect(editButton, SIGNAL(clicked()), this, SLOT(editSelectedDate()));
    connect(deleteButton, SIGNAL(clicked()), this, SLOT(deleteSelectedDate()));
    connect(birthdayButton, SIGNAL(clicked()), this, SLOT(calculateBirthday()));
    connect(refreshButton, SIGNAL(clicked()), this, SLOT(refreshData()));
    connect(clearButton, SIGNAL(clicked()), this, SLOT(clearInput()));

    setWindowTitle("Лабораторная работа 2 — задание 1 — Date");
    resize(1200, 650);
}

void MainWindow::setupTable()
{
    table->setColumnCount(7);

    QStringList headers;

    headers << "Дата"
            << "Следующий день"
            << "Предыдущий день"
            << "Високосный год"
            << "Номер недели"
            << "Разница со следующей датой"
            << "Разница с текущей системной датой";

    table->setHorizontalHeaderLabels(headers);

    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

void MainWindow::refreshTable()
{
    table->setRowCount(dates.size());

    Date today = Date::currentDate();

    for (int i = 0; i < dates.size(); ++i)
    {
        Date current = dates[i];

        table->setItem(i, 0, new QTableWidgetItem(current.toString()));
        table->setItem(i, 1, new QTableWidgetItem(current.NextDay().toString()));

        QString previousDayText;

        try
        {
            previousDayText = current.PreviousDay().toString();
        }
        catch (const std::exception &)
        {
            previousDayText = "Не существует";
        }

        table->setItem(i, 2, new QTableWidgetItem(previousDayText));

        QString leapText;

        if (current.IsLeap())
        {
            leapText = "Да";
        }
        else
        {
            leapText = "Нет";
        }

        table->setItem(i, 3, new QTableWidgetItem(leapText));
        table->setItem(i, 4, new QTableWidgetItem(QString::number(current.WeekNumber())));

        QString durationToNext = "-";

        if (i + 1 < dates.size())
        {
            durationToNext = QString::number(current.Duration(dates[i + 1]));
        }

        table->setItem(i, 5, new QTableWidgetItem(durationToNext));
        table->setItem(i, 6, new QTableWidgetItem(QString::number(current.Duration(today))));
    }
}

void MainWindow::loadDatesFromFile(const QString &path)
{
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        throw std::runtime_error("Не удалось открыть файл");
    }

    dates.clear();

    QTextStream in(&file);
    QString content = in.readAll();

    file.close();

    QStringList parts = content.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);

    for (const QString &part : parts)
    {
        dates.append(Date::fromString(part));
    }
}

void MainWindow::rewriteFile()
{
    if (currentFilePath.isEmpty())
    {
        throw std::runtime_error("Файл не выбран");
    }

    QFile file(currentFilePath);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        throw std::runtime_error("Не удалось перезаписать файл");
    }

    QTextStream out(&file);

    for (const Date &date : dates)
    {
        out << date.toString() << "\n";
    }

    file.close();
}

void MainWindow::appendDateToFile(const Date &date)
{
    if (currentFilePath.isEmpty())
    {
        throw std::runtime_error("Файл не выбран");
    }

    QFile file(currentFilePath);

    if (!file.open(QIODevice::Append | QIODevice::Text))
    {
        throw std::runtime_error("Не удалось добавить дату в файл");
    }

    QTextStream out(&file);
    out << date.toString() << "\n";

    file.close();
}

void MainWindow::overwriteDateInFile(int row, const Date &date)
{
    if (currentFilePath.isEmpty())
    {
        throw std::runtime_error("Файл не выбран");
    }

    QFile file(currentFilePath);

    if (!file.open(QIODevice::ReadWrite | QIODevice::Text))
    {
        throw std::runtime_error("Не удалось открыть файл для изменения");
    }

    QByteArray content = file.readAll();
    QString text = QString::fromUtf8(content);

    QRegularExpression regex("\\d{2}\\.\\d{2}\\.\\d{4}");
    QRegularExpressionMatchIterator iterator = regex.globalMatch(text);

    int index = 0;
    int position = -1;

    while (iterator.hasNext())
    {
        QRegularExpressionMatch match = iterator.next();

        if (index == row)
        {
            position = match.capturedStart();
            break;
        }

        index++;
    }

    if (position == -1)
    {
        file.close();
        throw std::runtime_error("Не удалось найти дату в файле");
    }

    QByteArray newDate = date.toString().toUtf8();

    file.seek(position);
    file.write(newDate);
    file.close();
}

Date MainWindow::getDateFromInput() const
{
    QString text = dateEdit->text().trimmed();

    if (text.isEmpty())
    {
        throw std::invalid_argument("Введите дату");
    }

    return Date::fromString(text);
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
        "Открыть файл с датами",
        "",
        "Текстовые файлы (*.txt)"
        );

    if (path.isEmpty())
    {
        return;
    }

    try
    {
        loadDatesFromFile(path);

        currentFilePath = path;
        fileLabel->setText("Файл: " + currentFilePath);

        refreshTable();
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::addDate()
{
    try
    {
        Date date = getDateFromInput();

        dates.append(date);

        if (!currentFilePath.isEmpty())
        {
            appendDateToFile(date);
        }

        refreshTable();
        dateEdit->clear();
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::editSelectedDate()
{
    try
    {
        int row = selectedRow();

        if (row < 0 || row >= dates.size())
        {
            throw std::runtime_error("Выберите строку в таблице");
        }

        Date newDate = getDateFromInput();

        dates[row] = newDate;

        if (!currentFilePath.isEmpty())
        {
            overwriteDateInFile(row, newDate);
        }

        refreshTable();
        dateEdit->clear();
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::deleteSelectedDate()
{
    try
    {
        int row = selectedRow();

        if (row < 0 || row >= dates.size())
        {
            throw std::runtime_error("Выберите строку в таблице");
        }

        dates.removeAt(row);

        if (!currentFilePath.isEmpty())
        {
            rewriteFile();
        }

        refreshTable();
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::calculateBirthday()
{
    try
    {
        QString text = birthdayEdit->text().trimmed();

        if (text.isEmpty())
        {
            throw std::invalid_argument("Введите дату рождения");
        }

        Date birthday = Date::fromString(text);
        Date today = Date::currentDate();

        int days = today.DaysTillYourBirthday(birthday);

        birthdayResultLabel->setText("Результат: " + QString::number(days) + " дней");
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::refreshData()
{
    try
    {
        if (!currentFilePath.isEmpty())
        {
            loadDatesFromFile(currentFilePath);
        }

        refreshTable();
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::clearInput()
{
    dateEdit->clear();
    birthdayEdit->clear();
    birthdayResultLabel->setText("Результат: -");
}
