#include "mainwindow.h"
#include "algorithms.h"
#include "myvector.h"
#include "mypair.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QElapsedTimer>
#include <QHeaderView>
#include <QStringList>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    createInterface();
}

MainWindow::~MainWindow()
{
}

void MainWindow::createInterface()
{
    tabs = new QTabWidget(this);

    tabs->addTab(createSortingTab(), "Задание 1");
    tabs->addTab(createInterpolationTab(), "Задание 2");
    tabs->addTab(createMedianTab(), "Задание 3");
    tabs->addTab(createVectorTab(), "Задание 4");
    tabs->addTab(createPairTab(), "Задание 5");

    setCentralWidget(tabs);
    setWindowTitle("Лабораторная работа 4 — сортировки, поиск, vector, pair");
    resize(1200, 760);
}

QWidget *MainWindow::createSortingTab()
{
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);

    sortArrayEdit = new QLineEdit(this);
    sortArrayEdit->setPlaceholderText("Введите массив: 8 3 5 1 9 2");
    sortArrayEdit->setText("8 3 5 1 9 2 7 4 6");

    sortSearchEdit = new QLineEdit(this);
    sortSearchEdit->setPlaceholderText("Число для бинарного поиска");
    sortSearchEdit->setText("7");

    QPushButton *runButton = new QPushButton("Отсортировать Heap / Quick / Merge и найти число", this);
    sortOutput = new QTextEdit(this);
    sortOutput->setReadOnly(true);

    layout->addWidget(new QLabel("Задание 1: сортировки и бинарный поиск"));
    layout->addWidget(sortArrayEdit);
    layout->addWidget(sortSearchEdit);
    layout->addWidget(runButton);
    layout->addWidget(sortOutput);

    connect(runButton, SIGNAL(clicked()), this, SLOT(runSorts()));

    return page;
}

QWidget *MainWindow::createInterpolationTab()
{
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);

    interpolationArrayEdit = new QLineEdit(this);
    interpolationArrayEdit->setPlaceholderText("Введите массив: 10 5 3 8 1");
    interpolationArrayEdit->setText("10 5 3 8 1 7 2 6");

    interpolationSearchEdit = new QLineEdit(this);
    interpolationSearchEdit->setPlaceholderText("Число для поиска");
    interpolationSearchEdit->setText("7");

    interpolationModEdit = new QLineEdit(this);
    interpolationModEdit->setPlaceholderText("Модуль для binpow");
    interpolationModEdit->setText("1000");

    QPushButton *runButton = new QPushButton("Интерполяционная сортировка + binpow", this);
    interpolationOutput = new QTextEdit(this);
    interpolationOutput->setReadOnly(true);

    layout->addWidget(new QLabel("Задание 2: интерполяционная сортировка с выводом каждого шага"));
    layout->addWidget(interpolationArrayEdit);
    layout->addWidget(interpolationSearchEdit);
    layout->addWidget(interpolationModEdit);
    layout->addWidget(runButton);
    layout->addWidget(interpolationOutput);

    connect(runButton, SIGNAL(clicked()), this, SLOT(runInterpolationSort()));

    return page;
}

QWidget *MainWindow::createMedianTab()
{
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);

    medianArrayEdit = new QLineEdit(this);
    medianArrayEdit->setPlaceholderText("Введите вектор a");
    medianArrayEdit->setText("1 5 1 4 5 6 2 1 3 4 4 4 5 7");

    QPushButton *runButton = new QPushButton("Построить вектор b", this);
    medianOutput = new QTextEdit(this);
    medianOutput->setReadOnly(true);

    layout->addWidget(new QLabel("Задание 3: медианы подряд идущих троек"));
    layout->addWidget(medianArrayEdit);
    layout->addWidget(runButton);
    layout->addWidget(medianOutput);

    connect(runButton, SIGNAL(clicked()), this, SLOT(runMedians()));

    return page;
}

QWidget *MainWindow::createVectorTab()
{
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);

    QPushButton *runButton = new QPushButton("Показать работу методов собственного MyVector", this);
    vectorOutput = new QTextEdit(this);
    vectorOutput->setReadOnly(true);

    layout->addWidget(new QLabel("Задание 4: шаблонный контейнер MyVector"));
    layout->addWidget(runButton);
    layout->addWidget(vectorOutput);

    connect(runButton, SIGNAL(clicked()), this, SLOT(runVectorDemo()));

    return page;
}

QWidget *MainWindow::createPairTab()
{
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);

    QPushButton *runButton = new QPushButton("Создать vector<pair<vector<int>, vector<pair<int,double>>>>", this);

    matrixIntTable = new QTableWidget(this);
    matrixPairTable = new QTableWidget(this);
    pairOutput = new QTextEdit(this);
    pairOutput->setReadOnly(true);

    layout->addWidget(new QLabel("Задание 5: собственный MyPair и MyVector"));
    layout->addWidget(runButton);
    layout->addWidget(new QLabel("Первая матрица: первый аргумент pair — vector<int>"));
    layout->addWidget(matrixIntTable);
    layout->addWidget(new QLabel("Вторая матрица: второй аргумент pair — vector<pair<int, double>>"));
    layout->addWidget(matrixPairTable);
    layout->addWidget(pairOutput);

    connect(runButton, SIGNAL(clicked()), this, SLOT(runPairDemo()));

    return page;
}

QVector<int> MainWindow::parseIntVector(const QString &text) const
{
    QVector<int> result;
    QStringList parts = text.split(QRegExp("[ ,;]+"), Qt::SkipEmptyParts);

    for (const QString &part : parts)
    {
        bool ok = false;
        int value = part.toInt(&ok);

        if (!ok)
            throw std::invalid_argument("Массив должен содержать только целые числа");

        result.append(value);
    }

    if (result.isEmpty())
        throw std::invalid_argument("Массив не должен быть пустым");

    return result;
}

void MainWindow::runSorts()
{
    try
    {
        QVector<int> source = parseIntVector(sortArrayEdit->text());

        bool ok = false;
        int digit = sortSearchEdit->text().trimmed().toInt(&ok);

        if (!ok)
            throw std::invalid_argument("Введите целое число для поиска");

        QVector<int> heap = source;
        QVector<int> quick = source;
        QVector<int> merge = source;

        QElapsedTimer timer;

        timer.start();
        Algorithms::heapSort(heap);
        qint64 heapTime = timer.nsecsElapsed();

        timer.restart();
        Algorithms::quickSort(quick);
        qint64 quickTime = timer.nsecsElapsed();

        timer.restart();
        Algorithms::mergeSort(merge);
        qint64 mergeTime = timer.nsecsElapsed();

        int index = Algorithms::binsearch(merge, digit);

        QString text;
        text += "Исходный массив: " + Algorithms::vectorToString(source) + "\n\n";
        text += "Heap sort:  " + Algorithms::vectorToString(heap) + "\n";
        text += "Время Heap sort: " + QString::number(heapTime) + " нс\n\n";
        text += "Quick sort: " + Algorithms::vectorToString(quick) + "\n";
        text += "Время Quick sort: " + QString::number(quickTime) + " нс\n\n";
        text += "Merge sort: " + Algorithms::vectorToString(merge) + "\n";
        text += "Время Merge sort: " + QString::number(mergeTime) + " нс\n\n";
        text += "Бинарный поиск числа " + QString::number(digit) + ": индекс = " + QString::number(index);

        sortOutput->setText(text);
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::runInterpolationSort()
{
    try
    {
        QVector<int> arr = parseIntVector(interpolationArrayEdit->text());

        bool okDigit = false;
        bool okMod = false;

        int digit = interpolationSearchEdit->text().trimmed().toInt(&okDigit);
        int mod = interpolationModEdit->text().trimmed().toInt(&okMod);

        if (!okDigit)
            throw std::invalid_argument("Введите целое число для поиска");

        if (!okMod || mod <= 0)
            throw std::invalid_argument("Модуль должен быть положительным целым числом");

        QStringList steps;
        Algorithms::interpolationSort(arr, steps);

        int index = Algorithms::binsearch(arr, digit);
        long long answer = -1;

        if (index != -1)
            answer = Algorithms::binpow(index, arr.size(), mod);

        QString text;
        text += steps.join("\n") + "\n\n";
        text += "Отсортированный массив: " + Algorithms::vectorToString(arr) + "\n";
        text += "Индекс найденного элемента: " + QString::number(index) + "\n";
        text += "index ^ length mod m = " + QString::number(answer);

        interpolationOutput->setText(text);
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::runMedians()
{
    try
    {
        QVector<int> source = parseIntVector(medianArrayEdit->text());
        QVector<double> result = Algorithms::mediansOfTriples(source);

        QString text;
        text += "Вектор a: " + Algorithms::vectorToString(source) + "\n";
        text += "Вектор b: " + Algorithms::vectorToString(result) + "\n\n";
        text += "Тройки:\n";

        for (int i = 0; i < source.size(); i += 3)
        {
            QStringList group;
            int count = qMin(3, source.size() - i);

            for (int j = 0; j < count; ++j)
                group << QString::number(source[i + j]);

            text += "{" + group.join(", ") + "}\n";
        }

        medianOutput->setText(text);
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::runVectorDemo()
{
    try
    {
        MyVector<int> v;
        v.push_back(10);
        v.push_back(20);
        v.push_back(30);
        v.emplace_back(40);
        v.insert(v.begin() + 1, 15);
        v.erase(v.begin() + 3);
        v.reserve(20);
        v.resize(6);
        v.at(4) = 50;
        v.at(5) = 60;

        MyVector<int> second;
        second.assign(3, 7);
        v.swap(second);

        QString text;
        text += "Демонстрация методов MyVector\n\n";
        text += "После push_back, emplace_back, insert, erase, reserve, resize, assign, swap:\n";
        text += "v.size() = " + QString::number(v.size()) + "\n";
        text += "v.capacity() = " + QString::number(v.capacity()) + "\n";
        text += "v.empty() = " + QString(v.empty() ? "true" : "false") + "\n";
        text += "v.front() = " + QString::number(v.front()) + "\n";
        text += "v.back() = " + QString::number(v.back()) + "\n";
        text += "v.max_size() = " + QString::number(v.max_size()) + "\n";
        text += "Элементы через begin/end: ";

        for (MyVector<int>::iterator it = v.begin(); it != v.end(); ++it)
            text += QString::number(*it) + " ";

        text += "\n";

        second.clear();
        text += "second.clear(), second.size() = " + QString::number(second.size()) + "\n";

        vectorOutput->setText(text);
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::fillIntTable(QTableWidget *table, const QVector<QVector<int>> &matrix)
{
    table->clear();
    table->setRowCount(matrix.size());
    table->setColumnCount(matrix.isEmpty() ? 0 : matrix[0].size());

    for (int i = 0; i < matrix.size(); ++i)
    {
        for (int j = 0; j < matrix[i].size(); ++j)
            table->setItem(i, j, new QTableWidgetItem(QString::number(matrix[i][j])));
    }

    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void MainWindow::fillPairTable(QTableWidget *table)
{
    table->clear();
    table->setRowCount(3);
    table->setColumnCount(3);

    double value = 1.5;

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            int intPart = i * 3 + j + 1;
            table->setItem(i, j, new QTableWidgetItem(QString("(%1; %2)").arg(intPart).arg(value, 0, 'f', 1)));
            value += 1.0;
        }
    }

    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void MainWindow::runPairDemo()
{
    MyVector<MyPair<MyVector<int>, MyVector<MyPair<int, double>>>> data;

    for (int row = 0; row < 3; ++row)
    {
        MyVector<int> left;
        MyVector<MyPair<int, double>> right;

        for (int column = 0; column < 3; ++column)
        {
            left.push_back(row * 3 + column + 1);
            right.push_back(MyPair<int, double>(row * 3 + column + 1, (row * 3 + column + 1) + 0.5));
        }

        data.push_back(MyPair<MyVector<int>, MyVector<MyPair<int, double>>>(left, right));
    }

    QVector<QVector<int>> firstMatrix;

    for (int i = 0; i < data.size(); ++i)
    {
        QVector<int> row;
        for (int j = 0; j < data[i].first.size(); ++j)
            row.append(data[i].first[j]);
        firstMatrix.append(row);
    }

    fillIntTable(matrixIntTable, firstMatrix);
    fillPairTable(matrixPairTable);

    pairOutput->setText(
        "Создан объект типа:\n"
        "MyVector< MyPair< MyVector<int>, MyVector< MyPair<int, double> > > >\n\n"
        "Первая таблица показывает first: MyVector<int>.\n"
        "Вторая таблица показывает second: MyVector<MyPair<int, double>>."
    );
}
