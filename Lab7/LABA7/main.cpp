#include "mainwindow.h"
#include <QApplication>
#include <cstdlib>
#include <ctime>

int main(int argc, char *argv[])
{
    srand(static_cast<unsigned int>(time(nullptr))); // Инициализация генератора случайных чисел

    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}