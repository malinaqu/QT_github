#include "mainwindow.h"
#include <QApplication>
#include <QFileDialog>
#include <QDir>
#include <QHBoxLayout>
#include <QInputDialog>
#include <fstream>

QString MainWindow::getFileName(const QString &suffix) {
    return QDir::currentPath() + "/sashaakulichlab" + suffix;
}

void MainWindow::log(const QString &text) {
    if(logBox) {
        logBox->append(text);
        logBox->repaint();
        qApp->processEvents();
    }
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Лабораторная 6: Файлы");
    resize(900, 700);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    QLabel *title = new QLabel("Панель управления файлами");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 18px; font-weight: bold;");
    mainLayout->addWidget(title);

    QHBoxLayout *contentLayout = new QHBoxLayout();

    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setMinimumWidth(300);
    QWidget *buttonsWidget = new QWidget();
    QVBoxLayout *btnLayout = new QVBoxLayout(buttonsWidget);
    btnLayout->setAlignment(Qt::AlignTop);

    QPushButton *btnTask1 = new QPushButton("Задание 1: Структуры");
    connect(btnTask1, &QPushButton::clicked, this, &MainWindow::runTask1);
    btnLayout->addWidget(btnTask1);

    btnLayout->addSpacing(15);

    QLabel *lblTask2 = new QLabel("Задание 2: Работа с файлами");
    lblTask2->setStyleSheet("font-weight: bold;");
    btnLayout->addWidget(lblTask2);

    QLabel *lblNote = new QLabel("Файлы: sashaakulichlab*.txt/.bin");
    lblNote->setStyleSheet("font-size: 10px; color: gray;");
    btnLayout->addWidget(lblNote);

    btnLayout->addSpacing(10);

    QPushButton *btn2_1 = new QPushButton("1. Записать абзац (посимвольно)");
    connect(btn2_1, &QPushButton::clicked, this, &MainWindow::task2_WriteParagraph);
    btnLayout->addWidget(btn2_1);

    QPushButton *btn2_2 = new QPushButton("2. Прочитать абзац");
    connect(btn2_2, &QPushButton::clicked, this, &MainWindow::task2_ReadParagraph);
    btnLayout->addWidget(btn2_2);

    QPushButton *btn2_3 = new QPushButton("3. Записать массив char");
    connect(btn2_3, &QPushButton::clicked, this, &MainWindow::task2_WriteArray);
    btnLayout->addWidget(btn2_3);

    QPushButton *btn2_4 = new QPushButton("4. Прочитать массив char");
    connect(btn2_4, &QPushButton::clicked, this, &MainWindow::task2_ReadArray);
    btnLayout->addWidget(btn2_4);

    QPushButton *btn2_5 = new QPushButton("5. Дозаписать структуру в txt");
    connect(btn2_5, &QPushButton::clicked, this, &MainWindow::task2_WriteStructText);
    btnLayout->addWidget(btn2_5);

    QPushButton *btn2_6 = new QPushButton("6. Прочитать структуры из txt");
    connect(btn2_6, &QPushButton::clicked, this, &MainWindow::task2_ReadStructText);
    btnLayout->addWidget(btn2_6);

    QPushButton *btn2_7 = new QPushButton("7. Дозаписать структуру в bin");
    connect(btn2_7, &QPushButton::clicked, this, &MainWindow::task2_WriteStructBin);
    btnLayout->addWidget(btn2_7);

    QPushButton *btn2_8 = new QPushButton("8. Прочитать структуры из bin");
    connect(btn2_8, &QPushButton::clicked, this, &MainWindow::task2_ReadStructBin);
    btnLayout->addWidget(btn2_8);

    QPushButton *btn2_9 = new QPushButton("9. Дозаписать предложение");
    connect(btn2_9, &QPushButton::clicked, this, &MainWindow::task2_WriteLine);
    btnLayout->addWidget(btn2_9);

    QPushButton *btn2_10 = new QPushButton("10. Прочитать предложения");
    connect(btn2_10, &QPushButton::clicked, this, &MainWindow::task2_ReadLines);
    btnLayout->addWidget(btn2_10);

    btnLayout->addSpacing(15);

    QPushButton *btnExit = new QPushButton("Выход");
    connect(btnExit, &QPushButton::clicked, this, &MainWindow::exitApp);
    btnLayout->addWidget(btnExit);

    btnLayout->addStretch();

    scrollArea->setWidget(buttonsWidget);
    scrollArea->setWidgetResizable(true);

    contentLayout->addWidget(scrollArea);

    QWidget *logContainer = new QWidget();
    QVBoxLayout *logLayout = new QVBoxLayout(logContainer);
    logLayout->setContentsMargins(0, 0, 0, 0);

    QLabel *logLabel = new QLabel("Результат:");
    logLabel->setStyleSheet("font-weight: bold;");
    logLayout->addWidget(logLabel);

    logBox = new QTextEdit();
    logBox->setReadOnly(true);
    logBox->setFont(QFont("Courier New", 10));
    logBox->setPlaceholderText("Результаты будут отображаться здесь");
    logLayout->addWidget(logBox);

    contentLayout->addWidget(logContainer, 1);

    mainLayout->addLayout(contentLayout);
}

MainWindow::~MainWindow() {}

void MainWindow::runTask1() {
    log("Задание 1: Структуры, указатели, ссылки");

    Firm f1 = {101, 5000.50, 'A', true, "OOO Romashka", {1, 2, 3}};
    log("1. Явная инициализация:");
    log(QString("   ID: %1, Budget: %2, Rating: %3, Open: %4, Name: %5, Codes: [%6,%7,%8]")
            .arg(f1.id).arg(f1.budget).arg(f1.rating)
            .arg(f1.isOpen ? "Yes" : "No")
            .arg(f1.name)
            .arg(f1.codes[0]).arg(f1.codes[1]).arg(f1.codes[2]));

    Firm f2;
    f2.id = 102;
    f2.budget = 7500.0;
    f2.rating = 'B';
    f2.isOpen = false;
    strcpy(f2.name, "ZAO Vektor");
    f2.codes[0] = 5; f2.codes[1] = 6; f2.codes[2] = 7;

    log("2. Присваивание по полям:");
    log(QString("   ID: %1, Budget: %2, Rating: %3, Open: %4, Name: %5")
            .arg(f2.id).arg(f2.budget).arg(f2.rating)
            .arg(f2.isOpen ? "Yes" : "No")
            .arg(f2.name));

    log("3. Ввод данных пользователем:");
    bool ok;
    Firm f3;
    f3.id = QInputDialog::getInt(this, "Ввод структуры", "Введите ID фирмы:", 0, 0, 10000, 1, &ok);
    if(!ok) { log("   Отменено"); return; }

    f3.budget = QInputDialog::getDouble(this, "Ввод структуры", "Введите бюджет:", 0.0, 0.0, 1000000.0, 2, &ok);
    if(!ok) { log("   Отменено"); return; }

    QString ratingStr = QInputDialog::getText(this, "Ввод структуры", "Введите рейтинг (1 символ):");
    f3.rating = ratingStr.isEmpty() ? ' ' : ratingStr[0].toLatin1();

    f3.isOpen = QInputDialog::getItem(this, "Ввод структуры", "Фирма открыта?", {"Да", "Нет"}, 0, false, &ok) == "Да";
    if(!ok) { log("   Отменено"); return; }

    QString nameStr = QInputDialog::getText(this, "Ввод структуры", "Введите название фирмы:");
    QByteArray ba = nameStr.toUtf8();
    strncpy(f3.name, ba.constData(), sizeof(f3.name) - 1);
    f3.name[sizeof(f3.name) - 1] = '\0';

    f3.codes[0] = 0; f3.codes[1] = 0; f3.codes[2] = 0;

    log(QString("   Введено: ID=%1, Budget=%2, Rating=%3, Open=%4, Name=%5, Codes=[%6,%7,%8]")
            .arg(f3.id).arg(f3.budget).arg(f3.rating)
            .arg(f3.isOpen ? "Yes" : "No")
            .arg(f3.name)
            .arg(f3.codes[0]).arg(f3.codes[1]).arg(f3.codes[2]));

    log("4. Работа с указателем:");
    Firm f4;
    Firm *ptrF4 = &f4;
    ptrF4->id = 400;
    ptrF4->budget = 999.99;
    ptrF4->rating = 'S';
    ptrF4->isOpen = true;
    strcpy(ptrF4->name, "Pointer Firm");
    ptrF4->codes[0] = 11; ptrF4->codes[1] = 22; ptrF4->codes[2] = 33;

    log(QString("   Через указатель: ID=%1, Name=%2, Rating=%3")
            .arg(ptrF4->id).arg(ptrF4->name).arg(ptrF4->rating));

    log("5. Работа со ссылкой:");
    Firm f5;
    Firm &refF5 = f5;
    refF5.id = 500;
    refF5.budget = 123.45;
    refF5.rating = 'Z';
    refF5.isOpen = false;
    strcpy(refF5.name, "Reference Firm");
    refF5.codes[0] = 77; refF5.codes[1] = 88; refF5.codes[2] = 99;

    log(QString("   Через ссылку: ID=%1, Name=%2, Budget=%3")
            .arg(refF5.id).arg(refF5.name).arg(refF5.budget));

    log("Задание 1 выполнено");
}

void MainWindow::task2_WriteParagraph() {
    log("Пункт 2.1: Запись абзаца посимвольно");
    QString text = QInputDialog::getMultiLineText(this, "Ввод текста", "Введите абзац текста:");
    if (text.isEmpty()) { log("   Ввод отменен"); return; }

    std::ofstream outFile(getFileName(".txt").toLocal8Bit().constData(), std::ios::out);
    if (!outFile) { log("   Ошибка открытия файла"); return; }

    for (const QChar &ch : text) {
        outFile.put(ch.unicode());
    }
    outFile.close();
    log(QString("   Текст сохранен в %1").arg(getFileName(".txt")));
    log(QString("   Символов: %1").arg(text.length()));
}

void MainWindow::task2_ReadParagraph() {
    log("Пункт 2.2: Чтение абзаца посимвольно");

    std::ifstream inFile(getFileName(".txt").toLocal8Bit().constData(), std::ios::in);
    if (!inFile) { log("   Ошибка: файл не найден"); return; }

    QString result;
    char ch;
    while (inFile.get(ch)) {
        result += QChar(ch);
    }
    inFile.close();

    log("   Прочитано:");
    log("   " + result);
    log(QString("   Символов: %1").arg(result.length()));
}

void MainWindow::task2_WriteArray() {
    log("Пункт 2.3: Запись массива char");
    bool ok;
    int size = QInputDialog::getInt(this, "Массив", "Размер массива:", 5, 1, 100, 1, &ok);
    if (!ok) { log("   Отменено"); return; }

    char *arr = new char[size];
    for(int i = 0; i < size; ++i) {
        QString val = QInputDialog::getText(this, "Элемент " + QString::number(i), "Символ:");
        arr[i] = val.isEmpty() ? ' ' : val[0].toLatin1();
    }

    std::ofstream outFile(getFileName("_0.txt").toLocal8Bit().constData(), std::ios::out);
    if (!outFile) { log("   Ошибка файла"); delete[] arr; return; }

    for(int i = 0; i < size; ++i) {
        outFile << arr[i];
        if(i < size - 1) outFile << '{';
    }
    outFile.close();
    delete[] arr;

    log(QString("   Массив сохранен в %1").arg(getFileName("_0.txt")));
}

void MainWindow::task2_ReadArray() {
    log("Пункт 2.4: Чтение массива char");
    std::ifstream inFile(getFileName("_0.txt").toLocal8Bit().constData(), std::ios::in);
    if (!inFile) { log("   Ошибка: файл не найден"); return; }

    char ch;
    QString result;
    int count = 0;

    while (inFile >> ch) {
        if (ch != '{') {
            result += QString("'%1'(%2) ").arg(ch).arg((int)ch);
            count++;
        }
    }
    inFile.close();

    log("   Прочитано:");
    log("   " + result);
    log(QString("   Элементов: %1").arg(count));
}

void MainWindow::task2_WriteStructText() {
    log("Пункт 2.5: Дозапись структуры в текстовый файл");
    Firm f;

    bool ok;
    f.id = QInputDialog::getInt(this, "Структура", "ID:", 1, 0, 10000, 1, &ok);
    if (!ok) return;

    f.budget = QInputDialog::getDouble(this, "Структура", "Бюджет:", 100.0, 0.0, 1000000.0, 2, &ok);
    if (!ok) return;

    QString r = QInputDialog::getText(this, "Структура", "Рейтинг:");
    f.rating = r.isEmpty() ? ' ' : r[0].toLatin1();

    f.isOpen = QInputDialog::getItem(this, "Структура", "Открыта?", {"Да", "Нет"}, 0, false, &ok) == "Да";

    QString nameStr = QInputDialog::getText(this, "Структура", "Название:");
    strcpy(f.name, nameStr.toLocal8Bit().constData());

    f.codes[0] = QInputDialog::getInt(this, "Структура", "Код 1:", 1);
    f.codes[1] = QInputDialog::getInt(this, "Структура", "Код 2:", 2);
    f.codes[2] = QInputDialog::getInt(this, "Структура", "Код 3:", 3);

    std::ofstream outFile(getFileName("_1.txt").toLocal8Bit().constData(), std::ios::app);
    if (!outFile) { log("   Ошибка файла"); return; }

    outFile << f.id << " " << f.budget << " " << f.rating << " "
            << (f.isOpen ? 1 : 0) << " " << f.name << " "
            << f.codes[0] << " " << f.codes[1] << " " << f.codes[2] << std::endl;

    outFile.close();
    log(QString("   Структура дозаписана в %1").arg(getFileName("_1.txt")));
}

void MainWindow::task2_ReadStructText() {
    log("Пункт 2.6: Чтение структур из текстового файла");
    std::ifstream inFile(getFileName("_1.txt").toLocal8Bit().constData(), std::ios::in);
    if (!inFile) { log("   Ошибка: файл не найден"); return; }

    Firm f;
    int count = 0;

    log("   Прочитанные структуры:");

    while (inFile >> f.id >> f.budget >> f.rating >> f.isOpen >> f.name
           >> f.codes[0] >> f.codes[1] >> f.codes[2]) {
        count++;
        log(QString("   %1. ID=%2, Budget=%3, Rating=%4, Open=%5, Name=%6")
                .arg(count).arg(f.id).arg(f.budget).arg(f.rating)
                .arg(f.isOpen ? "Yes" : "No").arg(f.name));
    }

    inFile.close();
    log(QString("   Всего структур: %1").arg(count));
}

void MainWindow::task2_WriteStructBin() {
    log("Пункт 2.7: Дозапись структуры в бинарный файл");
    Firm f;

    bool ok;
    f.id = QInputDialog::getInt(this, "Бинарный", "ID:", 999, 0, 10000, 1, &ok);
    if (!ok) return;

    f.budget = QInputDialog::getDouble(this, "Бинарный", "Бюджет:", 555.55, 0.0, 1000000.0, 2, &ok);
    if (!ok) return;

    QString r = QInputDialog::getText(this, "Бинарный", "Рейтинг:");
    f.rating = r.isEmpty() ? 'X' : r[0].toLatin1();

    f.isOpen = QInputDialog::getItem(this, "Бинарный", "Открыта?", {"Да", "Нет"}, 0, false, &ok) == "Нет";

    QString nameStr = QInputDialog::getText(this, "Бинарный", "Название:");
    strcpy(f.name, nameStr.toLocal8Bit().constData());

    f.codes[0] = 10; f.codes[1] = 20; f.codes[2] = 30;

    std::ofstream outFile(getFileName("_2.bin").toLocal8Bit().constData(), std::ios::binary | std::ios::app);
    if (!outFile) { log("   Ошибка файла"); return; }

    outFile.write((char*)&f, sizeof(Firm));
    outFile.close();

    log(QString("   Структура записана в %1").arg(getFileName("_2.bin")));
    log(QString("   Размер: %1 байт").arg(sizeof(Firm)));
}

void MainWindow::task2_ReadStructBin() {
    log("Пункт 2.8: Чтение структур из бинарного файла");
    std::ifstream inFile(getFileName("_2.bin").toLocal8Bit().constData(), std::ios::binary);
    if (!inFile) { log("   Ошибка: файл не найден"); return; }

    Firm f;
    int count = 0;

    log("   Прочитанные структуры:");

    while (inFile.read((char*)&f, sizeof(Firm))) {
        count++;
        log(QString("   %1. ID=%2, Budget=%3, Rating=%4, Name=%5")
                .arg(count).arg(f.id).arg(f.budget).arg(f.rating).arg(f.name));
    }

    inFile.close();
    log(QString("   Всего структур: %1").arg(count));
}

void MainWindow::task2_WriteLine() {
    log("Пункт 2.9: Дозапись предложения");
    QString sentence = QInputDialog::getText(this, "Предложение", "Введите текст:");
    if (sentence.isEmpty()) { log("   Отменено"); return; }

    std::ofstream outFile(getFileName("_3.txt").toLocal8Bit().constData(), std::ios::app);
    if (!outFile) { log("   Ошибка файла"); return; }

    outFile << sentence.toStdString() << std::endl;
    outFile.close();

    log(QString("   Предложение добавлено в %1").arg(getFileName("_3.txt")));
}

void MainWindow::task2_ReadLines() {
    log("Пункт 2.10: Чтение построчно");
    std::ifstream inFile(getFileName("_3.txt").toLocal8Bit().constData(), std::ios::in);
    if (!inFile) { log("   Ошибка: файл не найден"); return; }

    std::string line;
    int count = 0;

    log("   Строки из файла:");

    while (std::getline(inFile, line)) {
        count++;
        log(QString("   %1. %2").arg(count).arg(QString::fromStdString(line)));
    }

    inFile.close();
    log(QString("   Всего строк: %1").arg(count));
}

void MainWindow::exitApp() {
    log("Завершение работы");
    qApp->quit();
}