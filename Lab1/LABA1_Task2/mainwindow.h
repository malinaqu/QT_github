#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QCloseEvent>
#include <QTimer>
#include <QString>
#include <QObject>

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
    bool eventFilter(QObject *object, QEvent *event) override;

private slots:
    void addCircle();
    void addTriangle();
    void addSquare();
    void addRectangle();
    void addRomb();
    void addStar();
    void addHexagon();
    void addLine();

    void showInfo();
    void moveSelected();
    void rotateSelected();
    void scaleSelected();
    void deleteSelected();
    void clearCanvas();

    void saveNow();
    void loadSaved();

    void animationStep();

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene;

    QGraphicsItem *selectedItem;

    QTimer *animationTimer;
    QGraphicsItem *animationItem;
    int animationMode;
    int animationCounter;

    void createMenu();

    QGraphicsItem* createFigureByType(const QString &type);
    void addFigureToScene(const QString &type);

    void selectItem(QGraphicsItem *item);
    QGraphicsItem* getSelectedItem();

    void startAnimation(QGraphicsItem *item, int mode);

    void saveState();
    void loadState();
};

#endif // MAINWINDOW_H
