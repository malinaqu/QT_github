#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QSpinBox>
#include <QTreeWidget>
#include <QTabWidget>

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    QTabWidget *tabs;

    QLineEdit *decimalEdit;
    QLabel *binaryResultLabel;
    QTextEdit *binaryHistoryEdit;

    QLineEdit *ackermannMEdit;
    QLineEdit *ackermannNEdit;
    QLabel *ackermannResultLabel;

    QLineEdit *reverseEdit;
    QLabel *reverseResultLabel;
    QTextEdit *reverseHistoryEdit;

    QSpinBox *hanoiSpinBox;
    QLabel *hanoiInfoLabel;
    QTextEdit *hanoiStepsEdit;

    QLineEdit *folderPathEdit;
    QPushButton *openSelectedFileButton;
    QLabel *folderStatsLabel;
    QTreeWidget *folderTree;

    void createInterface();
    QWidget *createDecimalTab();
    QWidget *createAckermannTab();
    QWidget *createReverseTab();
    QWidget *createHanoiTab();
    QWidget *createFolderTab();

    void addFolderToTree(const QString &path, QTreeWidgetItem *parentItem);

private slots:
    void calculateBinary();
    void calculateAckermann();
    void calculateReverse();
    void solveHanoi();
    void chooseFolder();
    void scanFolder();
    void openSelectedFile();
    void onTreeItemChanged();
    void openFileByDoubleClick(QTreeWidgetItem *item, int column);

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
};

#endif // MAINWINDOW_H
