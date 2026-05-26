#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include <QLineEdit>
#include <QSpinBox>
#include <QTableWidget>
#include <QTabWidget>

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    QTabWidget *tabs;

    QLineEdit *sortArrayEdit;
    QLineEdit *sortSearchEdit;
    QTextEdit *sortOutput;

    QLineEdit *interpolationArrayEdit;
    QLineEdit *interpolationSearchEdit;
    QLineEdit *interpolationModEdit;
    QTextEdit *interpolationOutput;

    QLineEdit *medianArrayEdit;
    QTextEdit *medianOutput;

    QTextEdit *vectorOutput;

    QTableWidget *matrixIntTable;
    QTableWidget *matrixPairTable;
    QTextEdit *pairOutput;

    void createInterface();
    QWidget *createSortingTab();
    QWidget *createInterpolationTab();
    QWidget *createMedianTab();
    QWidget *createVectorTab();
    QWidget *createPairTab();

    QVector<int> parseIntVector(const QString &text) const;
    void fillIntTable(QTableWidget *table, const QVector<QVector<int>> &matrix);
    void fillPairTable(QTableWidget *table);

private slots:
    void runSorts();
    void runInterpolationSort();
    void runMedians();
    void runVectorDemo();
    void runPairDemo();

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
};

#endif // MAINWINDOW_H
