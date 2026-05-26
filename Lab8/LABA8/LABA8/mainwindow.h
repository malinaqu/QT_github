#pragma once
#include <QMainWindow>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <memory>

#include "task3.h"
#include "task2_array.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    // Задание 1: BST
    using TreeType = Map<int, QString>;
    TreeType* bstMap;
    QGraphicsScene* bstScene;
    QGraphicsView* bstView;
    QLineEdit* bstKeyInput;
    QLineEdit* bstValueInput;
    QLabel* bstStatusLabel;

    // Задание 2: Heap
    using HeapType = BinaryHeapArray<int>;
    HeapType* heap;
    QGraphicsScene* heapScene;
    QGraphicsView* heapView;
    QLineEdit* heapInput;
    QLabel* heapStatusLabel;

    // Задание 3: Map & Set
    Map<int, QString>* mapData;
    Set<int>* setData;
    QTableWidget* mapTable;
    QTableWidget* setTable;
    QLineEdit* mapKeyInput;
    QLineEdit* mapValueInput;
    QLineEdit* setKeyInput;
    QLabel* mapStatusLabel;
    QLabel* setStatusLabel;

    void drawBST();
    void drawBSTNode(std::shared_ptr<typename TreeType::Node> node, qreal x, qreal y, qreal dx, qreal level);
    void drawHeap();
    void drawHeapNode(int index, qreal x, qreal y, qreal offset);
    void updateMapTable();
    void updateSetTable();

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // BST
    void onAddToBST();
    void onRemoveFromBST();
    void onFindInBST();

    // Heap
    void onAddToHeap();
    void onPopFromHeap();
    void onClearHeap();

    // Map
    void onMapInsert();
    void onMapErase();
    void onMapFind();

    // Set
    void onSetInsert();
    void onSetErase();
    void onSetFind();
};