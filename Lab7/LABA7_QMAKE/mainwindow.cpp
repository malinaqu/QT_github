#include "mainwindow.h"
#include <QPalette>
#include <QColor>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    m_task1Queue = new Task1<int>();
    m_task2Tree = new Task2<int, QString>();
    m_task3Hash = new Task3<int, int>();
    m_task4Hash = new Task4<int, QString>();
    m_task5Deque = new Task5<int>();

    createUI();
}

MainWindow::~MainWindow()
{
    delete m_task1Queue;
    delete m_task2Tree;
    delete m_task3Hash;
    delete m_task4Hash;
    delete m_task5Deque;
}

void MainWindow::createUI()
{
    setWindowTitle("ЛР7 - Лабораторная работа");
    resize(1000, 700);

    // Белая цветовая тема с синими акцентами
    setAutoFillBackground(true);
    QPalette palette;
    palette.setColor(QPalette::Window, Qt::white);
    setPalette(palette);

    setStyleSheet(
        "QMainWindow, QWidget { background-color: #FFFFFF; color: #111111; }"
        "QTabWidget::pane { border: 1px solid #111111; background: #FFFFFF; }"
        "QTabBar::tab { background: #F5F5F5; color: #111111; padding: 8px 14px; "
        "border: 1px solid #111111; border-bottom: none; border-top-left-radius: 6px; border-top-right-radius: 6px; }"
        "QTabBar::tab:selected { background: #111111; color: #FFFFFF; font-weight: bold; }"
        "QTabBar::tab:hover:!selected { background: #E5E5E5; }"
        "QPushButton { background-color: #111111; color: #FFFFFF; border: 1px solid #111111; border-radius: 6px; "
        "padding: 7px 12px; font-weight: bold; }"
        "QPushButton:hover { background-color: #333333; }"
        "QPushButton:pressed { background-color: #000000; }"
        "QLineEdit, QSpinBox { background: #FFFFFF; color: #111111; border: 1px solid #111111; "
        "border-radius: 5px; padding: 5px; }"
        "QLineEdit:focus, QSpinBox:focus { border: 2px solid #000000; }"
        "QListWidget, QTreeWidget { background: #FFFFFF; color: #111111; border: 1px solid #111111; "
        "alternate-background-color: #F3F4F6; }"
        "QHeaderView::section { background: #111111; color: #FFFFFF; padding: 5px; border: 1px solid #111111; }"
        "QLabel { color: #111111; }"
        "QLabel[frameShape=1], QLabel[frameShape=6] { background: #F5F5F5; color: #111111; border: 1px solid #111111; padding: 6px; }"
    );

    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);

    createTask1Tab();
    createTask2Tab();
    createTask3Tab();
    createTask4Tab();
    createTask5Tab();
}

void MainWindow::createTask1Tab()
{
    QWidget* tab = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(tab);

    // Список для отображения
    m_task1ListWidget = new QListWidget();
    m_task1ListWidget->setAlternatingRowColors(true);
    mainLayout->addWidget(m_task1ListWidget);

    // Панель управления
    QWidget* controlPanel = new QWidget();
    QHBoxLayout* controlsLayout = new QHBoxLayout(controlPanel);
    controlsLayout->setContentsMargins(5, 5, 5, 5);

    // Количество
    controlsLayout->addWidget(new QLabel("Количество:"));
    m_task1CountSpinBox = new QSpinBox();
    m_task1CountSpinBox->setRange(1, 100);
    m_task1CountSpinBox->setValue(10);
    controlsLayout->addWidget(m_task1CountSpinBox);

    // Мин
    controlsLayout->addWidget(new QLabel("Мин:"));
    m_task1MinSpinBox = new QSpinBox();
    m_task1MinSpinBox->setRange(-100, 100);
    m_task1MinSpinBox->setValue(-50);
    controlsLayout->addWidget(m_task1MinSpinBox);

    // Макс
    controlsLayout->addWidget(new QLabel("Макс:"));
    m_task1MaxSpinBox = new QSpinBox();
    m_task1MaxSpinBox->setRange(-100, 100);
    m_task1MaxSpinBox->setValue(50);
    controlsLayout->addWidget(m_task1MaxSpinBox);

    controlsLayout->addStretch();

    // Кнопки
    m_task1GenerateButton = new QPushButton("Сгенерировать");
    controlsLayout->addWidget(m_task1GenerateButton);

    m_task1RemoveNegativeButton = new QPushButton("Удалить отрицательные");
    controlsLayout->addWidget(m_task1RemoveNegativeButton);

    m_task1ClearButton = new QPushButton("Очистить");
    controlsLayout->addWidget(m_task1ClearButton);

    mainLayout->addWidget(controlPanel);

    // Размер
    m_task1SizeLabel = new QLabel("Размер: 0");
    m_task1SizeLabel->setFrameStyle(QFrame::Box | QFrame::Sunken);
    mainLayout->addWidget(m_task1SizeLabel);

    connect(m_task1GenerateButton, &QPushButton::clicked, this, &MainWindow::on_task1GenerateButton_clicked);
    connect(m_task1RemoveNegativeButton, &QPushButton::clicked, this, &MainWindow::on_task1RemoveNegativeButton_clicked);
    connect(m_task1ClearButton, &QPushButton::clicked, this, &MainWindow::on_task1ClearButton_clicked);

    m_tabWidget->addTab(tab, "Задание 1: Очередь");
}

void MainWindow::createTask2Tab()
{
    QWidget* tab = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(tab);

    // Дерево
    m_task2TreeWidget = new QTreeWidget();
    m_task2TreeWidget->setColumnCount(2);
    m_task2TreeWidget->setHeaderLabels(QStringList() << "Ключ" << "Значение");
    m_task2TreeWidget->setAlternatingRowColors(true);
    mainLayout->addWidget(m_task2TreeWidget);

    // Панель управления
    QWidget* controlPanel = new QWidget();
    QHBoxLayout* controlsLayout = new QHBoxLayout(controlPanel);
    controlsLayout->setContentsMargins(5, 5, 5, 5);

    controlsLayout->addWidget(new QLabel("Ключ:"));
    m_task2KeySpinBox = new QSpinBox();
    m_task2KeySpinBox->setRange(-1000, 1000);
    controlsLayout->addWidget(m_task2KeySpinBox);

    controlsLayout->addWidget(new QLabel("Значение:"));
    m_task2ValueEdit = new QLineEdit();
    m_task2ValueEdit->setPlaceholderText("Введите текст");
    controlsLayout->addWidget(m_task2ValueEdit);

    controlsLayout->addStretch();

    m_task2InsertButton = new QPushButton("Вставить");
    controlsLayout->addWidget(m_task2InsertButton);

    m_task2DeleteMaxLeftButton = new QPushButton("Удалить макс. из левой ветви");
    controlsLayout->addWidget(m_task2DeleteMaxLeftButton);

    m_task2BalanceButton = new QPushButton("Сбалансировать");
    controlsLayout->addWidget(m_task2BalanceButton);

    m_task2ClearButton = new QPushButton("Очистить");
    controlsLayout->addWidget(m_task2ClearButton);

    mainLayout->addWidget(controlPanel);

    m_task2SizeLabel = new QLabel("Размер: 0");
    m_task2SizeLabel->setFrameStyle(QFrame::Box | QFrame::Sunken);
    mainLayout->addWidget(m_task2SizeLabel);

    connect(m_task2InsertButton, &QPushButton::clicked, this, &MainWindow::on_task2InsertButton_clicked);
    connect(m_task2DeleteMaxLeftButton, &QPushButton::clicked, this, &MainWindow::on_task2DeleteMaxLeftButton_clicked);
    connect(m_task2BalanceButton, &QPushButton::clicked, this, &MainWindow::on_task2BalanceButton_clicked);
    connect(m_task2ClearButton, &QPushButton::clicked, this, &MainWindow::on_task2ClearButton_clicked);

    m_tabWidget->addTab(tab, "Задание 2: Дерево");
}

void MainWindow::createTask3Tab()
{
    QWidget* tab = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(tab);

    // Memo для отображения
    m_task3Memo = new QListWidget();
    m_task3Memo->setAlternatingRowColors(true);
    mainLayout->addWidget(m_task3Memo);

    // Панель управления
    QWidget* controlPanel = new QWidget();
    QHBoxLayout* controlsLayout = new QHBoxLayout(controlPanel);
    controlsLayout->setContentsMargins(5, 5, 5, 5);

    controlsLayout->addWidget(new QLabel("Ключ:"));
    m_task3KeySpinBox = new QSpinBox();
    m_task3KeySpinBox->setRange(0, 1000);
    controlsLayout->addWidget(m_task3KeySpinBox);

    controlsLayout->addWidget(new QLabel("Значение:"));
    m_task3ValueSpinBox = new QSpinBox();
    m_task3ValueSpinBox->setRange(0, 1000);
    controlsLayout->addWidget(m_task3ValueSpinBox);

    controlsLayout->addStretch();

    m_task3InsertButton = new QPushButton("Вставить");
    controlsLayout->addWidget(m_task3InsertButton);

    m_task3CountAboveAverageButton = new QPushButton("Посчитать выше среднего");
    controlsLayout->addWidget(m_task3CountAboveAverageButton);

    m_task3ClearButton = new QPushButton("Очистить");
    controlsLayout->addWidget(m_task3ClearButton);

    mainLayout->addWidget(controlPanel);

    m_task3SizeLabel = new QLabel("Размер: 0");
    m_task3SizeLabel->setFrameStyle(QFrame::Box | QFrame::Sunken);
    mainLayout->addWidget(m_task3SizeLabel);

    connect(m_task3InsertButton, &QPushButton::clicked, this, &MainWindow::on_task3InsertButton_clicked);
    connect(m_task3CountAboveAverageButton, &QPushButton::clicked, this, &MainWindow::on_task3CountAboveAverageButton_clicked);
    connect(m_task3ClearButton, &QPushButton::clicked, this, &MainWindow::on_task3ClearButton_clicked);

    m_tabWidget->addTab(tab, "Задание 3: Хеш-таблица");
}

void MainWindow::createTask4Tab()
{
    QWidget* tab = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(tab);

    // Информационная метка
    m_task4InfoLabel = new QLabel("Размер: 0, Вместимость: 16, Коэфф. загрузки: 0.00");
    m_task4InfoLabel->setFrameStyle(QFrame::Box | QFrame::Sunken);
    m_task4InfoLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_task4InfoLabel);

    // Панель вставки
    QWidget* insertPanel = new QWidget();
    QHBoxLayout* insertLayout = new QHBoxLayout(insertPanel);
    insertLayout->setContentsMargins(5, 5, 5, 5);

    insertLayout->addWidget(new QLabel("Ключ:"));
    m_task4KeySpinBox = new QSpinBox();
    m_task4KeySpinBox->setRange(0, 1000);
    insertLayout->addWidget(m_task4KeySpinBox);

    insertLayout->addWidget(new QLabel("Значение:"));
    m_task4ValueEdit = new QLineEdit();
    m_task4ValueEdit->setPlaceholderText("Введите текст");
    insertLayout->addWidget(m_task4ValueEdit);

    m_task4InsertButton = new QPushButton("Вставить");
    insertLayout->addWidget(m_task4InsertButton);

    mainLayout->addWidget(insertPanel);

    // Панель поиска
    QWidget* searchPanel = new QWidget();
    QHBoxLayout* searchLayout = new QHBoxLayout(searchPanel);
    searchLayout->setContentsMargins(5, 5, 5, 5);

    searchLayout->addWidget(new QLabel("Ключ поиска:"));
    m_task4SearchKeySpinBox = new QSpinBox();
    m_task4SearchKeySpinBox->setRange(0, 1000);
    searchLayout->addWidget(m_task4SearchKeySpinBox);

    m_task4CompareHashButton = new QPushButton("Сравнить хеши");
    searchLayout->addWidget(m_task4CompareHashButton);

    m_task4ClearButton = new QPushButton("Очистить");
    searchLayout->addWidget(m_task4ClearButton);

    mainLayout->addWidget(searchPanel);

    mainLayout->addStretch();

    connect(m_task4InsertButton, &QPushButton::clicked, this, &MainWindow::on_task4InsertButton_clicked);
    connect(m_task4CompareHashButton, &QPushButton::clicked, this, &MainWindow::on_task4CompareHashButton_clicked);
    connect(m_task4ClearButton, &QPushButton::clicked, this, &MainWindow::on_task4ClearButton_clicked);

    m_tabWidget->addTab(tab, "Задание 4: Открытая адресация");
}

void MainWindow::createTask5Tab()
{
    QWidget* tab = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(tab);

    // Список
    m_task5ListWidget = new QListWidget();
    m_task5ListWidget->setAlternatingRowColors(true);
    mainLayout->addWidget(m_task5ListWidget);

    // Панель управления
    QWidget* controlPanel = new QWidget();
    QHBoxLayout* controlsLayout = new QHBoxLayout(controlPanel);
    controlsLayout->setContentsMargins(5, 5, 5, 5);

    controlsLayout->addWidget(new QLabel("Значение:"));
    m_task5ValueSpinBox = new QSpinBox();
    m_task5ValueSpinBox->setRange(-1000, 1000);
    controlsLayout->addWidget(m_task5ValueSpinBox);

    controlsLayout->addStretch();

    m_task5PushBackButton = new QPushButton("В конец");
    controlsLayout->addWidget(m_task5PushBackButton);

    m_task5PushFrontButton = new QPushButton("В начало");
    controlsLayout->addWidget(m_task5PushFrontButton);

    m_task5PopBackButton = new QPushButton("Удалить с конца");
    controlsLayout->addWidget(m_task5PopBackButton);

    m_task5PopFrontButton = new QPushButton("Удалить с начала");
    controlsLayout->addWidget(m_task5PopFrontButton);

    m_task5ClearButton = new QPushButton("Очистить");
    controlsLayout->addWidget(m_task5ClearButton);

    mainLayout->addWidget(controlPanel);

    m_task5SizeLabel = new QLabel("Размер: 0");
    m_task5SizeLabel->setFrameStyle(QFrame::Box | QFrame::Sunken);
    mainLayout->addWidget(m_task5SizeLabel);

    connect(m_task5PushBackButton, &QPushButton::clicked, this, &MainWindow::on_task5PushBackButton_clicked);
    connect(m_task5PushFrontButton, &QPushButton::clicked, this, &MainWindow::on_task5PushFrontButton_clicked);
    connect(m_task5PopBackButton, &QPushButton::clicked, this, &MainWindow::on_task5PopBackButton_clicked);
    connect(m_task5PopFrontButton, &QPushButton::clicked, this, &MainWindow::on_task5PopFrontButton_clicked);
    connect(m_task5ClearButton, &QPushButton::clicked, this, &MainWindow::on_task5ClearButton_clicked);

    m_tabWidget->addTab(tab, "Задание 5: Дек");
}

void MainWindow::updateTask1Display()
{
    m_task1ListWidget->clear();
    m_task1Queue->forEach([this](int val) {
        m_task1ListWidget->addItem(QString::number(val));
    });
    m_task1SizeLabel->setText(QString("Размер: %1").arg(m_task1Queue->size()));
}

void MainWindow::updateTask2Display()
{
    m_task2TreeWidget->clear();
    m_task2Tree->inorder([this](int key, const QString& val) {
        QTreeWidgetItem* item = new QTreeWidgetItem();
        item->setText(0, QString::number(key));
        item->setText(1, val);
        m_task2TreeWidget->addTopLevelItem(item);
    });
    m_task2SizeLabel->setText(QString("Размер: %1").arg(m_task2Tree->size()));
}

void MainWindow::updateTask3Display()
{
    m_task3Memo->clear();
    char* info = m_task3Hash->printToMemo();

    char* line = strtok(info, "\n");
    while (line) {
        m_task3Memo->addItem(QString::fromUtf8(line));
        line = strtok(nullptr, "\n");
    }

    delete[] info;
    m_task3SizeLabel->setText(QString("Размер: %1").arg(m_task3Hash->size()));
}

void MainWindow::updateTask4Display()
{
    m_task4InfoLabel->setText(QString("Размер: %1, Вместимость: %2, Коэфф. загрузки: %3")
                                  .arg(m_task4Hash->size())
                                  .arg(m_task4Hash->capacity())
                                  .arg(m_task4Hash->getLoadFactor(), 0, 'f', 2));
}

void MainWindow::updateTask5Display()
{
    m_task5ListWidget->clear();
    for (size_t i = 0; i < m_task5Deque->size(); ++i)
        m_task5ListWidget->addItem(QString::number((*m_task5Deque)[i]));
    m_task5SizeLabel->setText(QString("Размер: %1").arg(m_task5Deque->size()));
}

void MainWindow::on_task1GenerateButton_clicked()
{
    int count = m_task1CountSpinBox->value();
    int min = m_task1MinSpinBox->value();
    int max = m_task1MaxSpinBox->value();
    m_task1Queue->generateRandomIntegers(count, min, max);
    updateTask1Display();
}

void MainWindow::on_task1RemoveNegativeButton_clicked()
{
    m_task1Queue->removeNegativeElements();
    updateTask1Display();
}

void MainWindow::on_task1ClearButton_clicked()
{
    m_task1Queue->clear();
    updateTask1Display();
}

void MainWindow::on_task2InsertButton_clicked()
{
    int key = m_task2KeySpinBox->value();
    QString val = m_task2ValueEdit->text();
    if (val.isEmpty()) {
        val = "value_" + QString::number(key);
    }
    m_task2Tree->insert(key, val);
    updateTask2Display();
}

void MainWindow::on_task2DeleteMaxLeftButton_clicked()
{
    m_task2Tree->deleteMaxFromLeftBranch();
    updateTask2Display();
}

void MainWindow::on_task2BalanceButton_clicked()
{
    m_task2Tree->balance();
    updateTask2Display();
}

void MainWindow::on_task2ClearButton_clicked()
{
    m_task2Tree->clear();
    updateTask2Display();
}

void MainWindow::on_task3InsertButton_clicked()
{
    int key = m_task3KeySpinBox->value();
    int val = m_task3ValueSpinBox->value();
    m_task3Hash->insert(key, val);
    updateTask3Display();
}

void MainWindow::on_task3CountAboveAverageButton_clicked()
{
    size_t cnt = m_task3Hash->countElementsAboveAverage();
    QMessageBox::information(this, "Результат", QString("Элементов выше среднего: %1").arg(cnt));
}

void MainWindow::on_task3ClearButton_clicked()
{
    m_task3Hash->clear();
    updateTask3Display();
}

void MainWindow::on_task4InsertButton_clicked()
{
    int key = m_task4KeySpinBox->value();
    QString val = m_task4ValueEdit->text();
    if (val.isEmpty()) {
        val = "value_" + QString::number(key);
    }
    if (!m_task4Hash->insert(key, val))
        QMessageBox::warning(this, "Предупреждение", "Хеш-таблица заполнена");
    updateTask4Display();
}

void MainWindow::on_task4CompareHashButton_clicked()
{
    int key = m_task4SearchKeySpinBox->value();
    long long t1 = m_task4Hash->searchTimeMultiplicative(key);
    long long t2 = m_task4Hash->searchTimeModular(key);
    QMessageBox::information(this, "Сравнение",
                             QString("Мультипликативный хеш: %1 нс\nМодульный хеш: %2 нс").arg(t1).arg(t2));
}

void MainWindow::on_task4ClearButton_clicked()
{
    m_task4Hash->clear();
    updateTask4Display();
}

void MainWindow::on_task5PushBackButton_clicked()
{
    int val = m_task5ValueSpinBox->value();
    m_task5Deque->push_back(val);
    updateTask5Display();
}

void MainWindow::on_task5PushFrontButton_clicked()
{
    int val = m_task5ValueSpinBox->value();
    m_task5Deque->push_front(val);
    updateTask5Display();
}

void MainWindow::on_task5PopBackButton_clicked()
{
    try {
        m_task5Deque->pop_back();
        updateTask5Display();
    }
    catch (...) {
        QMessageBox::warning(this, "Предупреждение", "Дек пуст");
    }
}

void MainWindow::on_task5PopFrontButton_clicked()
{
    try {
        m_task5Deque->pop_front();
        updateTask5Display();
    }
    catch (...) {
        QMessageBox::warning(this, "Предупреждение", "Дек пуст");
    }
}

void MainWindow::on_task5ClearButton_clicked()
{
    m_task5Deque->clear();
    updateTask5Display();
}