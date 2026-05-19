#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QSettings>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QGraphicsView>
#include <QMessageBox>
#include <QPainter>
#include <QMouseEvent>
#include <QEvent>
#include <QPushButton>

// Фигуры
#include "figure.h"
#include "circle.h"
#include "triangle.h"
#include "square.h"
#include "rectan.h"
#include "romb.h"
#include "star.h"
#include "line.h"
#include "poly.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    selectedItem = nullptr;

    animationTimer = new QTimer(this);
    animationItem = nullptr;
    animationMode = 0;
    animationCounter = 0;

    connect(animationTimer, SIGNAL(timeout()), this, SLOT(animationStep()));

    scene = new QGraphicsScene(this);

    ui->graphicsView->setScene(scene);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);

    scene->setSceneRect(0, 0, 780, 520);

    ui->graphicsView->setContextMenuPolicy(Qt::NoContextMenu);
    ui->graphicsView->viewport()->installEventFilter(this);

    createMenu();

    QList<QPushButton *> buttons = findChildren<QPushButton *>();

    for (QPushButton *button : buttons)
    {
        if (button->text() == "Info")
            connect(button, SIGNAL(clicked()), this, SLOT(showInfo()));

        if (button->text() == "Rotation")
            connect(button, SIGNAL(clicked()), this, SLOT(rotateSelected()));
    }

    loadState();
}

MainWindow::~MainWindow()
{
    saveState();
    delete ui;
}

void MainWindow::createMenu()
{
    menuBar()->clear();

    QMenu *menu = menuBar()->addMenu("Меню");

    QAction *circleAction = new QAction("Добавить круг", this);
    QAction *triangleAction = new QAction("Добавить треугольник", this);
    QAction *squareAction = new QAction("Добавить квадрат", this);
    QAction *rectangleAction = new QAction("Добавить прямоугольник", this);
    QAction *rombAction = new QAction("Добавить ромб", this);
    QAction *starAction = new QAction("Добавить пятиконечную звезду", this);
    QAction *hexagonAction = new QAction("Добавить шестиугольник", this);
    QAction *lineAction = new QAction("Добавить линию", this);

    QAction *infoAction = new QAction("Информация о фигуре", this);
    QAction *moveAction = new QAction("Плавно переместить выбранную", this);
    QAction *rotateAction = new QAction("Плавно повернуть выбранную", this);
    QAction *scaleAction = new QAction("Плавно увеличить выбранную", this);
    QAction *deleteAction = new QAction("Удалить выбранную фигуру", this);
    QAction *clearAction = new QAction("Очистить холст", this);

    QAction *saveAction = new QAction("Сохранить", this);
    QAction *loadAction = new QAction("Загрузить сохранённое", this);

    menu->addAction(circleAction);
    menu->addAction(triangleAction);
    menu->addAction(squareAction);
    menu->addAction(rectangleAction);
    menu->addAction(rombAction);
    menu->addAction(starAction);
    menu->addAction(hexagonAction);
    menu->addAction(lineAction);

    menu->addSeparator();

    menu->addAction(infoAction);
    menu->addAction(moveAction);
    menu->addAction(rotateAction);
    menu->addAction(scaleAction);
    menu->addAction(deleteAction);
    menu->addAction(clearAction);

    menu->addSeparator();

    menu->addAction(saveAction);
    menu->addAction(loadAction);

    connect(circleAction, SIGNAL(triggered()), this, SLOT(addCircle()));
    connect(triangleAction, SIGNAL(triggered()), this, SLOT(addTriangle()));
    connect(squareAction, SIGNAL(triggered()), this, SLOT(addSquare()));
    connect(rectangleAction, SIGNAL(triggered()), this, SLOT(addRectangle()));
    connect(rombAction, SIGNAL(triggered()), this, SLOT(addRomb()));
    connect(starAction, SIGNAL(triggered()), this, SLOT(addStar()));
    connect(hexagonAction, SIGNAL(triggered()), this, SLOT(addHexagon()));
    connect(lineAction, SIGNAL(triggered()), this, SLOT(addLine()));

    connect(infoAction, SIGNAL(triggered()), this, SLOT(showInfo()));
    connect(moveAction, SIGNAL(triggered()), this, SLOT(moveSelected()));
    connect(rotateAction, SIGNAL(triggered()), this, SLOT(rotateSelected()));
    connect(scaleAction, SIGNAL(triggered()), this, SLOT(scaleSelected()));
    connect(deleteAction, SIGNAL(triggered()), this, SLOT(deleteSelected()));
    connect(clearAction, SIGNAL(triggered()), this, SLOT(clearCanvas()));

    connect(saveAction, SIGNAL(triggered()), this, SLOT(saveNow()));
    connect(loadAction, SIGNAL(triggered()), this, SLOT(loadSaved()));
}

bool MainWindow::eventFilter(QObject *object, QEvent *event)
{
    if (object == ui->graphicsView->viewport() &&
        event->type() == QEvent::MouseButtonPress)
    {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);

        if (mouseEvent->button() == Qt::RightButton)
        {
            QList<QGraphicsItem *> itemsUnderMouse = ui->graphicsView->items(mouseEvent->pos());

            if (!itemsUnderMouse.isEmpty())
                selectItem(itemsUnderMouse.first());
            else
                selectItem(nullptr);

            return true;
        }
    }

    return QMainWindow::eventFilter(object, event);
}

void MainWindow::selectItem(QGraphicsItem *item)
{
    QList<QGraphicsItem *> allItems = scene->items();

    for (QGraphicsItem *currentItem : allItems)
    {
        currentItem->setSelected(false);
        currentItem->setOpacity(1.0);
    }

    scene->clearSelection();

    selectedItem = item;

    if (selectedItem != nullptr)
    {
        selectedItem->setSelected(true);
        selectedItem->setFocus();
        selectedItem->setOpacity(0.7);
    }
}

QGraphicsItem* MainWindow::createFigureByType(const QString &type)
{
    QGraphicsItem *item = nullptr;

    if (type == "circle")
        item = new Circle();
    else if (type == "triangle")
        item = new Triangle();
    else if (type == "square")
        item = new Square();
    else if (type == "rectan")
        item = new Rectan();
    else if (type == "romb")
        item = new Romb();
    else if (type == "star")
        item = new Star();
    else if (type == "hexagon")
        item = new Poly();
    else if (type == "line")
        item = new Line();

    if (item != nullptr)
    {
        item->setData(0, type);

        item->setFlags(QGraphicsItem::ItemIsMovable |
                       QGraphicsItem::ItemIsSelectable |
                       QGraphicsItem::ItemIsFocusable);
    }

    return item;
}

void MainWindow::addFigureToScene(const QString &type)
{
    QGraphicsItem *item = createFigureByType(type);

    if (item == nullptr)
    {
        QMessageBox::warning(this, "Ошибка", "Не удалось создать фигуру");
        return;
    }

    item->setPos(250, 200);
    scene->addItem(item);

    selectItem(item);

    saveState();
}

QGraphicsItem* MainWindow::getSelectedItem()
{
    if (selectedItem == nullptr)
    {
        QMessageBox::information(this, "Информация", "Сначала выберите фигуру правой кнопкой мыши");
        return nullptr;
    }

    if (selectedItem->scene() != scene)
    {
        selectedItem = nullptr;
        QMessageBox::information(this, "Информация", "Сначала выберите фигуру правой кнопкой мыши");
        return nullptr;
    }

    return selectedItem;
}

void MainWindow::addCircle()
{
    addFigureToScene("circle");
}

void MainWindow::addTriangle()
{
    addFigureToScene("triangle");
}

void MainWindow::addSquare()
{
    addFigureToScene("square");
}

void MainWindow::addRectangle()
{
    addFigureToScene("rectan");
}

void MainWindow::addRomb()
{
    addFigureToScene("romb");
}

void MainWindow::addStar()
{
    addFigureToScene("star");
}

void MainWindow::addHexagon()
{
    addFigureToScene("hexagon");
}

void MainWindow::addLine()
{
    addFigureToScene("line");
}

void MainWindow::showInfo()
{
    QGraphicsItem *item = getSelectedItem();

    if (item == nullptr)
        return;

    Figure *figure = dynamic_cast<Figure *>(item);

    if (figure == nullptr)
    {
        QMessageBox::warning(this, "Ошибка", "Невозможно получить информацию о фигуре");
        return;
    }

    QMessageBox::information(this, "Информация о фигуре", figure->infoString());
}

void MainWindow::moveSelected()
{
    QGraphicsItem *item = getSelectedItem();

    if (item == nullptr)
        return;

    startAnimation(item, 1);
}

void MainWindow::rotateSelected()
{
    QGraphicsItem *item = getSelectedItem();

    if (item == nullptr)
        return;

    startAnimation(item, 2);
}

void MainWindow::scaleSelected()
{
    QGraphicsItem *item = getSelectedItem();

    if (item == nullptr)
        return;

    startAnimation(item, 3);
}

void MainWindow::startAnimation(QGraphicsItem *item, int mode)
{
    if (item == nullptr)
        return;

    if (animationTimer->isActive())
        animationTimer->stop();

    animationItem = item;
    animationMode = mode;
    animationCounter = 0;

    animationTimer->start(30);
}

void MainWindow::animationStep()
{
    if (animationItem == nullptr)
    {
        animationTimer->stop();
        return;
    }

    if (animationCounter >= 20)
    {
        animationTimer->stop();
        saveState();
        return;
    }

    if (animationMode == 1)
    {
        animationItem->moveBy(3, 0);
    }
    else if (animationMode == 2)
    {
        animationItem->setRotation(animationItem->rotation() + 3);
    }
    else if (animationMode == 3)
    {
        animationItem->setScale(animationItem->scale() + 0.02);
    }

    animationCounter++;
}

void MainWindow::deleteSelected()
{
    QGraphicsItem *item = getSelectedItem();

    if (item == nullptr)
        return;

    scene->removeItem(item);
    delete item;

    selectedItem = nullptr;

    saveState();
}

void MainWindow::clearCanvas()
{
    QMessageBox::StandardButton reply;

    reply = QMessageBox::question(this,
                                  "Очистить холст",
                                  "Удалить все фигуры с холста?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes)
    {
        scene->clear();
        selectedItem = nullptr;
        saveState();
    }
}

void MainWindow::saveNow()
{
    saveState();
    QMessageBox::information(this, "Сохранение", "Фигуры сохранены");
}

void MainWindow::loadSaved()
{
    scene->clear();
    selectedItem = nullptr;
    loadState();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    saveState();
    event->accept();
}

void MainWindow::saveState()
{
    QSettings settings("BSUIR", "Lab2Shapes");

    settings.clear();

    settings.beginGroup("Window");
    settings.setValue("geometry", saveGeometry());
    settings.endGroup();

    QList<QGraphicsItem *> items = scene->items();

    settings.beginWriteArray("Shapes");

    int index = 0;

    for (QGraphicsItem *item : items)
    {
        QString type = item->data(0).toString();

        if (type.isEmpty())
            continue;

        settings.setArrayIndex(index);

        settings.setValue("type", type);
        settings.setValue("x", item->x());
        settings.setValue("y", item->y());
        settings.setValue("rotation", item->rotation());
        settings.setValue("scale", item->scale());
        settings.setValue("z", item->zValue());

        index++;
    }

    settings.endArray();
}

void MainWindow::loadState()
{
    QSettings settings("BSUIR", "Lab2Shapes");

    QByteArray geometry = settings.value("Window/geometry").toByteArray();

    if (!geometry.isEmpty())
        restoreGeometry(geometry);

    int size = settings.beginReadArray("Shapes");

    for (int i = 0; i < size; ++i)
    {
        settings.setArrayIndex(i);

        QString type = settings.value("type").toString();

        QGraphicsItem *item = createFigureByType(type);

        if (item != nullptr)
        {
            item->setPos(settings.value("x", 0).toDouble(),
                         settings.value("y", 0).toDouble());

            item->setRotation(settings.value("rotation", 0).toDouble());
            item->setScale(settings.value("scale", 1).toDouble());
            item->setZValue(settings.value("z", 0).toDouble());

            item->setSelected(false);
            item->setOpacity(1.0);

            scene->addItem(item);
        }
    }

    settings.endArray();

    selectedItem = nullptr;
}
