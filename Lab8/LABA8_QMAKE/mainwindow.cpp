#include "mainwindow.h"
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QGraphicsLineItem>
#include <QPainter>
#include <QColor>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Лабораторная работа №8: Структуры данных");
    setMinimumSize(1000, 700);

    // Инициализация структур
    bstMap = new TreeType();
    heap = new HeapType();
    mapData = new Map<int, QString>();
    setData = new Set<int>();

    QWidget* central = new QWidget();
    central->setStyleSheet(
        "QWidget { background-color: #FFFFFF; color: #000000; font-family: 'Segoe UI'; }"
        "QTabWidget::pane { border: 1px solid #000000; background-color: #FFFFFF; }"
        "QTabBar::tab { background-color: #F3F3F3; color: #000000; border: 1px solid #000000; padding: 8px 14px; }"
        "QTabBar::tab:selected { background-color: #000000; color: #FFFFFF; }"
        "QGroupBox { border: 1px solid #000000; border-radius: 4px; margin-top: 8px; padding: 8px; font-weight: bold; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 8px; padding: 0 4px; background-color: #FFFFFF; color: #000000; }"
        "QLineEdit { background-color: #FFFFFF; color: #000000; border: 1px solid #000000; padding: 4px; }"
        "QPushButton { background-color: #000000; color: #FFFFFF; border: 1px solid #000000; padding: 6px 12px; border-radius: 3px; font-weight: bold; }"
        "QPushButton:hover { background-color: #333333; }"
        "QPushButton:pressed { background-color: #666666; }"
        "QLabel { color: #000000; }"
        "QTableWidget { background-color: #FFFFFF; color: #000000; gridline-color: #000000; border: 1px solid #000000; }"
        "QHeaderView::section { background-color: #000000; color: #FFFFFF; border: 1px solid #000000; padding: 4px; }"
        "QGraphicsView { background-color: #FFFFFF; border: 1px solid #000000; }"
    );
    QVBoxLayout* mainLayout = new QVBoxLayout(central);
    setCentralWidget(central);

    QTabWidget* tabs = new QTabWidget();
    mainLayout->addWidget(tabs);


    QWidget* bstTab = new QWidget();
    QVBoxLayout* bstLayout = new QVBoxLayout(bstTab);

    QGroupBox* bstCtrl = new QGroupBox("Задание 1: Бинарное дерево поиска");
    QHBoxLayout* bstRow = new QHBoxLayout();
    bstRow->addWidget(new QLabel("Ключ:"));
    bstKeyInput = new QLineEdit(); bstKeyInput->setFixedWidth(80); bstRow->addWidget(bstKeyInput);
    bstRow->addWidget(new QLabel("Значение:"));
    bstValueInput = new QLineEdit(); bstValueInput->setFixedWidth(120); bstRow->addWidget(bstValueInput);
    QPushButton* btnAdd = new QPushButton("Добавить"); bstRow->addWidget(btnAdd);
    QPushButton* btnFind = new QPushButton("Найти"); bstRow->addWidget(btnFind);
    QPushButton* btnRem = new QPushButton("Удалить"); bstRow->addWidget(btnRem);
    bstCtrl->setLayout(bstRow);
    bstLayout->addWidget(bstCtrl);

    bstStatusLabel = new QLabel("Готово");
    bstStatusLabel->setStyleSheet("background:#FFFFFF; color:#000000; border:1px solid #000000; padding:5px; border-radius:4px;");
    bstLayout->addWidget(bstStatusLabel);

    bstScene = new QGraphicsScene();
    bstView = new QGraphicsView(bstScene);
    bstView->setRenderHint(QPainter::Antialiasing);
    bstLayout->addWidget(bstView);
    tabs->addTab(bstTab, "1. Дерево (BST)");


    QWidget* heapTab = new QWidget();
    QVBoxLayout* heapLayout = new QVBoxLayout(heapTab);

    QGroupBox* heapCtrl = new QGroupBox("Задание 2: Бинарная куча");
    QHBoxLayout* heapRow = new QHBoxLayout();
    heapRow->addWidget(new QLabel("Значение:"));
    heapInput = new QLineEdit(); heapInput->setFixedWidth(100); heapRow->addWidget(heapInput);
    QPushButton* btnPush = new QPushButton("Добавить"); heapRow->addWidget(btnPush);
    QPushButton* btnPop = new QPushButton("Удалить макс"); heapRow->addWidget(btnPop);
    QPushButton* btnClr = new QPushButton("Очистить"); heapRow->addWidget(btnClr);
    heapCtrl->setLayout(heapRow);
    heapLayout->addWidget(heapCtrl);

    heapStatusLabel = new QLabel("Готово");
    heapStatusLabel->setStyleSheet("background:#FFFFFF; color:#000000; border:1px solid #000000; padding:5px; border-radius:4px;");
    heapLayout->addWidget(heapStatusLabel);

    heapScene = new QGraphicsScene();
    heapView = new QGraphicsView(heapScene);
    heapView->setRenderHint(QPainter::Antialiasing);
    heapLayout->addWidget(heapView);
    tabs->addTab(heapTab, "2. Куча (Heap)");

    QWidget* mapSetTab = new QWidget();
    QVBoxLayout* msLayout = new QVBoxLayout(mapSetTab);

    // Map
    QGroupBox* mapGrp = new QGroupBox("Задание 3: Map (аналог std::map)");
    QVBoxLayout* mapV = new QVBoxLayout(mapGrp);
    QHBoxLayout* mapR = new QHBoxLayout();
    mapR->addWidget(new QLabel("Ключ:")); mapKeyInput = new QLineEdit(); mapKeyInput->setFixedWidth(80); mapR->addWidget(mapKeyInput);
    mapR->addWidget(new QLabel("Значение:")); mapValueInput = new QLineEdit(); mapValueInput->setFixedWidth(120); mapR->addWidget(mapValueInput);
    QPushButton* bMins = new QPushButton("Вставить"); mapR->addWidget(bMins);
    QPushButton* bMfind = new QPushButton("Найти"); mapR->addWidget(bMfind);
    QPushButton* bMera = new QPushButton("Удалить"); mapR->addWidget(bMera);
    mapV->addLayout(mapR);
    mapStatusLabel = new QLabel("Готово"); mapStatusLabel->setStyleSheet("background:#FFFFFF; color:#000000; border:1px solid #000000; padding:5px; border-radius:4px;");
    mapV->addWidget(mapStatusLabel);
    mapTable = new QTableWidget(); mapTable->setColumnCount(2); mapTable->setHorizontalHeaderLabels({"Ключ", "Значение"});
    mapTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); mapTable->setMaximumHeight(150);
    mapV->addWidget(mapTable);
    msLayout->addWidget(mapGrp);

    // Set
    QGroupBox* setGrp = new QGroupBox("Задание 3: Set (аналог std::set)");
    QVBoxLayout* setV = new QVBoxLayout(setGrp);
    QHBoxLayout* setR = new QHBoxLayout();
    setR->addWidget(new QLabel("Ключ:")); setKeyInput = new QLineEdit(); setKeyInput->setFixedWidth(100); setR->addWidget(setKeyInput);
    QPushButton* bSins = new QPushButton("Вставить"); setR->addWidget(bSins);
    QPushButton* bSfind = new QPushButton("Найти"); setR->addWidget(bSfind);
    QPushButton* bSera = new QPushButton("Удалить"); setR->addWidget(bSera);
    setV->addLayout(setR);
    setStatusLabel = new QLabel("Готово"); setStatusLabel->setStyleSheet("background:#FFFFFF; color:#000000; border:1px solid #000000; padding:5px; border-radius:4px;");
    setV->addWidget(setStatusLabel);
    setTable = new QTableWidget(); setTable->setColumnCount(1); setTable->setHorizontalHeaderLabels({"Элемент"});
    setTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); setTable->setMaximumHeight(150);
    setV->addWidget(setTable);
    msLayout->addWidget(setGrp);

    tabs->addTab(mapSetTab, "3. Map и Set");

    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::onAddToBST);
    connect(btnFind, &QPushButton::clicked, this, &MainWindow::onFindInBST);
    connect(btnRem, &QPushButton::clicked, this, &MainWindow::onRemoveFromBST);
    connect(btnPush, &QPushButton::clicked, this, &MainWindow::onAddToHeap);
    connect(btnPop, &QPushButton::clicked, this, &MainWindow::onPopFromHeap);
    connect(btnClr, &QPushButton::clicked, this, &MainWindow::onClearHeap);
    connect(bMins, &QPushButton::clicked, this, &MainWindow::onMapInsert);
    connect(bMfind, &QPushButton::clicked, this, &MainWindow::onMapFind);
    connect(bMera, &QPushButton::clicked, this, &MainWindow::onMapErase);
    connect(bSins, &QPushButton::clicked, this, &MainWindow::onSetInsert);
    connect(bSfind, &QPushButton::clicked, this, &MainWindow::onSetFind);
    connect(bSera, &QPushButton::clicked, this, &MainWindow::onSetErase);
}

MainWindow::~MainWindow() {
    delete bstMap;
    delete heap;
    delete mapData;
    delete setData;
}


void MainWindow::drawBSTNode(std::shared_ptr<typename TreeType::Node> node, qreal x, qreal y, qreal dx, qreal level) {
    if (!node) return;
    qreal r = 20;
    auto* el = bstScene->addEllipse(x-r, y-r, 2*r, 2*r, QPen(Qt::black), QBrush(Qt::white));
    el->setZValue(1);
    QString txt = QString("%1 : %2").arg(node->data.first).arg(node->data.second);
    auto* t = bstScene->addText(txt);
    t->setDefaultTextColor(Qt::black); t->setFont(QFont("Segoe UI", 9));
    QRectF br = t->boundingRect(); t->setPos(x-br.width()/2, y-br.height()/2); t->setZValue(2);

    qreal ny = y + 60;
    if (node->left) { bstScene->addLine(x,y, x-dx,ny, QPen(Qt::black,2)); drawBSTNode(node->left, x-dx, ny, dx/2.2, level+1); }
    if (node->right){ bstScene->addLine(x,y, x+dx,ny, QPen(Qt::black,2)); drawBSTNode(node->right,x+dx, ny, dx/2.2, level+1); }
}

void MainWindow::drawBST() {
    bstScene->clear();
    if (!bstMap->empty()) {
        drawBSTNode(bstMap->getRoot(), 0, 0, 150, 0);
        bstView->fitInView(bstScene->itemsBoundingRect().adjusted(-20,-20,20,20), Qt::KeepAspectRatio);
    }
}

void MainWindow::onAddToBST() {
    bool ok; int k = bstKeyInput->text().toInt(&ok);
    if (!ok) { bstStatusLabel->setText("Ключ должен быть числом!"); return; }
    if (bstMap->add(k, bstValueInput->text())) {
        bstStatusLabel->setText("Добавлено"); drawBST(); bstKeyInput->clear(); bstValueInput->clear();
    } else bstStatusLabel->setText("Ключ уже существует");
}
void MainWindow::onRemoveFromBST() {
    bool ok; int k = bstKeyInput->text().toInt(&ok);
    if (!ok) { bstStatusLabel->setText("Ошибка ввода"); return; }
    if (bstMap->remove(k)) { bstStatusLabel->setText("Удалено"); drawBST(); }
    else bstStatusLabel->setText("Не найдено");
}
void MainWindow::onFindInBST() {
    bool ok; int k = bstKeyInput->text().toInt(&ok);
    if (!ok) { bstStatusLabel->setText("Ошибка ввода"); return; }
    QString v;
    if (bstMap->find(k, v)) bstStatusLabel->setText(QString("Найдено: %1 -> %2").arg(k).arg(v));
    else bstStatusLabel->setText("Не найдено");
}


void MainWindow::drawHeapNode(int idx, qreal x, qreal y, qreal off) {
    if (idx >= (int)heap->size()) return;
    auto arr = heap->toArray();
    qreal r = 20;
    auto* el = heapScene->addEllipse(x-r, y-r, 2*r, 2*r, QPen(Qt::black), QBrush(Qt::white));
    el->setZValue(1);
    auto* t = heapScene->addText(QString::number(arr[idx]));
    t->setDefaultTextColor(Qt::black); t->setFont(QFont("Segoe UI", 11, QFont::Bold));
    QRectF br = t->boundingRect(); t->setPos(x-br.width()/2, y-br.height()/2); t->setZValue(2);

    int L = 2*idx+1, R = 2*idx+2; qreal ny = y+60;
    if (L < (int)heap->size()) { heapScene->addLine(x,y, x-off,ny, QPen(Qt::black,2)); drawHeapNode(L, x-off, ny, off/2.2); }
    if (R < (int)heap->size()) { heapScene->addLine(x,y, x+off,ny, QPen(Qt::black,2)); drawHeapNode(R, x+off, ny, off/2.2); }
}

void MainWindow::drawHeap() {
    heapScene->clear();
    if (!heap->empty()) {
        drawHeapNode(0, 0, 0, 150);
        heapView->fitInView(heapScene->itemsBoundingRect().adjusted(-20,-20,20,20), Qt::KeepAspectRatio);
    }
}

void MainWindow::onAddToHeap() {
    bool ok; int v = heapInput->text().toInt(&ok);
    if (!ok) { heapStatusLabel->setText("Введите число"); return; }
    heap->push(v); heapStatusLabel->setText(QString("Добавлено: %1").arg(v)); drawHeap(); heapInput->clear();
}
void MainWindow::onPopFromHeap() {
    if (heap->empty()) { heapStatusLabel->setText("Куча пуста"); return; }
    int m = heap->top(); heap->pop(); heapStatusLabel->setText(QString("Удален максимум: %1").arg(m)); drawHeap();
}
void MainWindow::onClearHeap() {
    heap->clear(); heapStatusLabel->setText("Очищено"); drawHeap();
}

void MainWindow::updateMapTable() {
    mapTable->setRowCount(0);
    for (const auto& p : *mapData) {
        int r = mapTable->rowCount(); mapTable->insertRow(r);
        mapTable->setItem(r, 0, new QTableWidgetItem(QString::number(p.first)));
        mapTable->setItem(r, 1, new QTableWidgetItem(p.second));
    }
}
void MainWindow::onMapInsert() {
    bool ok; int k = mapKeyInput->text().toInt(&ok);
    if (!ok) { mapStatusLabel->setText("Ошибка"); return; }
    mapData->insert({k, mapValueInput->text()}); updateMapTable();
    mapStatusLabel->setText("Вставлено"); mapKeyInput->clear(); mapValueInput->clear();
}
void MainWindow::onMapErase() {
    bool ok; int k = mapKeyInput->text().toInt(&ok);
    if (!ok) { mapStatusLabel->setText("Ошибка"); return; }
    if (mapData->erase(k)) { updateMapTable(); mapStatusLabel->setText("Удалено"); }
    else mapStatusLabel->setText("Не найдено");
}
void MainWindow::onMapFind() {
    bool ok; int k = mapKeyInput->text().toInt(&ok);
    if (!ok) { mapStatusLabel->setText("Ошибка"); return; }
    mapStatusLabel->setText(mapData->contains(k) ? "Найдено" : "Не найдено");
}


void MainWindow::updateSetTable() {
    setTable->setRowCount(0);
    for (const auto& p : *setData) {
        int r = setTable->rowCount(); setTable->insertRow(r);
        setTable->setItem(r, 0, new QTableWidgetItem(QString::number(p.first)));
    }
}
void MainWindow::onSetInsert() {
    bool ok; int k = setKeyInput->text().toInt(&ok);
    if (!ok) { setStatusLabel->setText("Ошибка"); return; }
    setData->insert(k); updateSetTable();
    setStatusLabel->setText("Вставлено"); setKeyInput->clear();
}
void MainWindow::onSetErase() {
    bool ok; int k = setKeyInput->text().toInt(&ok);
    if (!ok) { setStatusLabel->setText("Ошибка"); return; }
    if (setData->erase(k)) { updateSetTable(); setStatusLabel->setText("Удалено"); }
    else setStatusLabel->setText("Не найдено");
}
void MainWindow::onSetFind() {
    bool ok; int k = setKeyInput->text().toInt(&ok);
    if (!ok) { setStatusLabel->setText("Ошибка"); return; }
    setStatusLabel->setText(setData->contains(k) ? "Найдено" : "Не найдено");
}