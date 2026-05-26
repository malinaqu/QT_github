#include "mainwindow.h"
#include "recursions.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QDir>
#include <QFileInfo>
#include <QDesktopServices>
#include <QUrl>
#include <QHeaderView>
#include <QFileInfoList>
#include <stdexcept>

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

    tabs->addTab(createDecimalTab(), "1. Decimal → Binary");
    tabs->addTab(createAckermannTab(), "2. Ackermann");
    tabs->addTab(createReverseTab(), "3. Reverse number");
    tabs->addTab(createHanoiTab(), "4. Hanoi");
    tabs->addTab(createFolderTab(), "5. Folders");

    setCentralWidget(tabs);
    setWindowTitle("Лабораторная работа 3 — Рекурсия");
    resize(1000, 700);
}

QWidget *MainWindow::createDecimalTab()
{
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);

    decimalEdit = new QLineEdit(this);
    decimalEdit->setPlaceholderText("Введите десятичное число, например 66 или 10.625");

    QPushButton *button = new QPushButton("Перевести", this);
    binaryResultLabel = new QLabel("Результат: -", this);
    binaryHistoryEdit = new QTextEdit(this);
    binaryHistoryEdit->setReadOnly(true);

    QPushButton *clearButton = new QPushButton("Очистить историю", this);

    layout->addWidget(decimalEdit);
    layout->addWidget(button);
    layout->addWidget(binaryResultLabel);
    layout->addWidget(binaryHistoryEdit);
    layout->addWidget(clearButton);

    connect(button, SIGNAL(clicked()), this, SLOT(calculateBinary()));
    connect(decimalEdit, SIGNAL(returnPressed()), this, SLOT(calculateBinary()));
    connect(clearButton, &QPushButton::clicked, binaryHistoryEdit, &QTextEdit::clear);

    return page;
}

QWidget *MainWindow::createAckermannTab()
{
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);
    QFormLayout *form = new QFormLayout();

    ackermannMEdit = new QLineEdit(this);
    ackermannNEdit = new QLineEdit(this);
    ackermannMEdit->setPlaceholderText("m, например 2");
    ackermannNEdit->setPlaceholderText("n, например 2");

    form->addRow("m:", ackermannMEdit);
    form->addRow("n:", ackermannNEdit);

    QPushButton *button = new QPushButton("Вычислить A(m, n)", this);
    ackermannResultLabel = new QLabel("Результат: -", this);

    layout->addLayout(form);
    layout->addWidget(button);
    layout->addWidget(ackermannResultLabel);
    layout->addStretch();

    connect(button, SIGNAL(clicked()), this, SLOT(calculateAckermann()));

    return page;
}

QWidget *MainWindow::createReverseTab()
{
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);

    reverseEdit = new QLineEdit(this);
    reverseEdit->setPlaceholderText("Введите натуральное число без нулей, например 972");

    QPushButton *button = new QPushButton("Перевернуть", this);
    reverseResultLabel = new QLabel("Результат: -", this);
    reverseHistoryEdit = new QTextEdit(this);
    reverseHistoryEdit->setReadOnly(true);

    layout->addWidget(reverseEdit);
    layout->addWidget(button);
    layout->addWidget(reverseResultLabel);
    layout->addWidget(reverseHistoryEdit);

    connect(button, SIGNAL(clicked()), this, SLOT(calculateReverse()));
    connect(reverseEdit, SIGNAL(returnPressed()), this, SLOT(calculateReverse()));

    return page;
}

QWidget *MainWindow::createHanoiTab()
{
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);

    hanoiSpinBox = new QSpinBox(this);
    hanoiSpinBox->setMinimum(1);
    hanoiSpinBox->setMaximum(15);
    hanoiSpinBox->setValue(3);

    QPushButton *button = new QPushButton("Решить", this);
    QPushButton *clearButton = new QPushButton("Очистить", this);
    hanoiInfoLabel = new QLabel("Количество ходов: -", this);
    hanoiStepsEdit = new QTextEdit(this);
    hanoiStepsEdit->setReadOnly(true);

    layout->addWidget(new QLabel("Количество колец:", this));
    layout->addWidget(hanoiSpinBox);
    layout->addWidget(button);
    layout->addWidget(clearButton);
    layout->addWidget(hanoiInfoLabel);
    layout->addWidget(hanoiStepsEdit);

    connect(button, SIGNAL(clicked()), this, SLOT(solveHanoi()));
    connect(clearButton, &QPushButton::clicked, hanoiStepsEdit, &QTextEdit::clear);

    return page;
}

QWidget *MainWindow::createFolderTab()
{
    QWidget *page = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(page);
    QHBoxLayout *topLayout = new QHBoxLayout();

    folderPathEdit = new QLineEdit(this);
    folderPathEdit->setPlaceholderText("Путь к папке");

    QPushButton *chooseButton = new QPushButton("Обзор", this);
    QPushButton *scanButton = new QPushButton("Сканировать", this);
    openSelectedFileButton = new QPushButton("Открыть выбранный файл", this);
    openSelectedFileButton->setEnabled(false);

    topLayout->addWidget(folderPathEdit);
    topLayout->addWidget(chooseButton);
    topLayout->addWidget(scanButton);
    topLayout->addWidget(openSelectedFileButton);

    folderStatsLabel = new QLabel("Папок: 0, файлов: 0", this);

    folderTree = new QTreeWidget(this);
    folderTree->setColumnCount(3);
    folderTree->setHeaderLabels(QStringList() << "Имя" << "Размер" << "Полный путь");
    folderTree->header()->setSectionResizeMode(QHeaderView::Stretch);

    layout->addLayout(topLayout);
    layout->addWidget(folderStatsLabel);
    layout->addWidget(folderTree);

    connect(chooseButton, SIGNAL(clicked()), this, SLOT(chooseFolder()));
    connect(scanButton, SIGNAL(clicked()), this, SLOT(scanFolder()));
    connect(openSelectedFileButton, SIGNAL(clicked()), this, SLOT(openSelectedFile()));
    connect(folderTree, SIGNAL(itemSelectionChanged()), this, SLOT(onTreeItemChanged()));
    connect(folderTree, SIGNAL(itemDoubleClicked(QTreeWidgetItem*,int)), this, SLOT(openFileByDoubleClick(QTreeWidgetItem*,int)));

    return page;
}

void MainWindow::calculateBinary()
{
    bool ok = false;
    double number = decimalEdit->text().replace(',', '.').toDouble(&ok);

    if (!ok)
    {
        QMessageBox::warning(this, "Ошибка", "Введите корректное число");
        return;
    }

    QString result = Recursions::decimalToBinary(number);
    binaryResultLabel->setText("Результат: " + result);
    binaryHistoryEdit->append(QString::number(number) + " -> " + result);
}

void MainWindow::calculateAckermann()
{
    bool okM = false;
    bool okN = false;

    int m = ackermannMEdit->text().toInt(&okM);
    int n = ackermannNEdit->text().toInt(&okN);

    if (!okM || !okN || m < 0 || n < 0)
    {
        QMessageBox::warning(this, "Ошибка", "Введите неотрицательные целые m и n");
        return;
    }

    try
    {
        unsigned long long result = Recursions::ackermann(static_cast<unsigned int>(m), static_cast<unsigned int>(n));
        ackermannResultLabel->setText(QString("A(%1, %2) = %3").arg(m).arg(n).arg(result));
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::calculateReverse()
{
    bool ok = false;
    long long number = reverseEdit->text().toLongLong(&ok);

    if (!ok)
    {
        QMessageBox::warning(this, "Ошибка", "Введите корректное натуральное число");
        return;
    }

    try
    {
        long long result = Recursions::reverseNumber(number);
        reverseResultLabel->setText("Результат: " + QString::number(result));
        reverseHistoryEdit->append(QString::number(number) + " -> " + QString::number(result));
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::solveHanoi()
{
    int rings = hanoiSpinBox->value();

    QStringList steps = Recursions::hanoi(rings);
    hanoiInfoLabel->setText(QString("Количество ходов: %1").arg(Recursions::hanoiMovesCount(rings)));
    hanoiStepsEdit->setText(steps.join("\n"));
}

void MainWindow::chooseFolder()
{
    QString path = QFileDialog::getExistingDirectory(this, "Выберите папку");

    if (!path.isEmpty())
    {
        folderPathEdit->setText(path);
    }
}

void MainWindow::addFolderToTree(const QString &path, QTreeWidgetItem *parentItem)
{
    QDir dir(path);
    QFileInfoList entries = dir.entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot,
                                              QDir::DirsFirst | QDir::Name);

    for (const QFileInfo &entry : entries)
    {
        QTreeWidgetItem *item = new QTreeWidgetItem(parentItem);

        if (entry.isDir())
        {
            item->setText(0, "[папка] " + entry.fileName());
            item->setText(1, "");
            item->setText(2, entry.absoluteFilePath());
            addFolderToTree(entry.absoluteFilePath(), item);
        }
        else if (entry.isFile())
        {
            item->setText(0, "[файл] " + entry.fileName());
            item->setText(1, QString::number(entry.size()) + " байт");
            item->setText(2, entry.absoluteFilePath());
        }
    }
}

void MainWindow::scanFolder()
{
    QString path = folderPathEdit->text().trimmed();

    try
    {
        FolderStats stats = Recursions::countFolder(path);

        folderTree->clear();
        QTreeWidgetItem *root = new QTreeWidgetItem(folderTree);
        root->setText(0, "[папка] " + QFileInfo(path).fileName());
        root->setText(2, path);
        addFolderToTree(path, root);
        folderTree->expandItem(root);

        folderStatsLabel->setText(QString("Папок: %1, файлов: %2").arg(stats.folders).arg(stats.files));
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::onTreeItemChanged()
{
    QTreeWidgetItem *item = folderTree->currentItem();

    if (!item)
    {
        openSelectedFileButton->setEnabled(false);
        return;
    }

    QFileInfo info(item->text(2));
    openSelectedFileButton->setEnabled(info.isFile());
}

void MainWindow::openSelectedFile()
{
    QTreeWidgetItem *item = folderTree->currentItem();

    if (!item)
    {
        return;
    }

    QFileInfo info(item->text(2));

    if (info.isFile())
    {
        QDesktopServices::openUrl(QUrl::fromLocalFile(info.absoluteFilePath()));
    }
}

void MainWindow::openFileByDoubleClick(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(column);

    if (!item)
    {
        return;
    }

    QFileInfo info(item->text(2));

    if (info.isFile())
    {
        QDesktopServices::openUrl(QUrl::fromLocalFile(info.absoluteFilePath()));
    }
}
