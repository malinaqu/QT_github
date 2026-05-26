#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QPen>
#include <QPainter>
#include <QSettings>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    scene = new QGraphicsScene(this);

    ui->graphicsView->setScene(scene);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);

    scene->setSceneRect(-300, -150, 900, 350);

    QPen mypen(Qt::blue);
    mypen.setWidth(1);

    QLineF rightLine(800, -300, 800, 300);
    scene->addLine(rightLine, mypen);

    plane = new Plane();
    scene->addItem(plane);

    mTimer = new QTimer(this);
    connect(mTimer, SIGNAL(timeout()), scene, SLOT(advance()));

    btnStart = new QPushButton("Старт", this);
    btnStop = new QPushButton("Стоп", this);
    btnReset = new QPushButton("Сброс", this);
    btnShowChassis = new QPushButton("Выпустить шасси", this);
    btnHideChassis = new QPushButton("Убрать шасси", this);

    btnStart->setGeometry(20, 20, 120, 30);
    btnStop->setGeometry(150, 20, 120, 30);
    btnReset->setGeometry(280, 20, 120, 30);
    btnShowChassis->setGeometry(410, 20, 160, 30);
    btnHideChassis->setGeometry(580, 20, 140, 30);

    connect(btnStart, SIGNAL(clicked()), this, SLOT(startMove()));
    connect(btnStop, SIGNAL(clicked()), this, SLOT(stopMove()));
    connect(btnReset, SIGNAL(clicked()), this, SLOT(resetPlane()));
    connect(btnShowChassis, SIGNAL(clicked()), this, SLOT(showChassis()));
    connect(btnHideChassis, SIGNAL(clicked()), this, SLOT(hideChassis()));

    loadState();
}

MainWindow::~MainWindow()
{
    saveState();
    delete ui;
}

void MainWindow::startMove()
{
    mTimer->start(100);
}

void MainWindow::stopMove()
{
    mTimer->stop();
}

void MainWindow::resetPlane()
{
    mTimer->stop();
    plane->setPos(0, 0);
    plane->hideChassis();
}

void MainWindow::showChassis()
{
    plane->showChassis();
}

void MainWindow::hideChassis()
{
    plane->hideChassis();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    saveState();
    event->accept();
}

void MainWindow::saveState()
{
    QSettings settings("BSUIR", "PlaneLab1");

    settings.setValue("planeX", plane->x());
    settings.setValue("planeY", plane->y());
    settings.setValue("chassis", plane->isChassisVisible());
}

void MainWindow::loadState()
{
    QSettings settings("BSUIR", "PlaneLab1");

    qreal x = settings.value("planeX", 0).toDouble();
    qreal y = settings.value("planeY", 0).toDouble();
    bool chassis = settings.value("chassis", false).toBool();

    plane->setPos(x, y);
    plane->setChassisVisible(chassis);
}
