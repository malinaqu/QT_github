#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QTimer>
#include <QPushButton>
#include <QCloseEvent>

#include "plane.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void startMove();
    void stopMove();
    void resetPlane();
    void showChassis();
    void hideChassis();

private:
    Ui::MainWindow *ui;

    QGraphicsScene *scene;
    QTimer *mTimer;
    Plane *plane;

    QPushButton *btnStart;
    QPushButton *btnStop;
    QPushButton *btnReset;
    QPushButton *btnShowChassis;
    QPushButton *btnHideChassis;

    void saveState();
    void loadState();
};

#endif // MAINWINDOW_H
