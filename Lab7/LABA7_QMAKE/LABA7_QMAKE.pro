QT += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17
TEMPLATE = app
TARGET = LABA7_QMAKE

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    task1.cpp \
    task2.cpp \
    task3.cpp \
    task4.cpp \
    task5.cpp

HEADERS += \
    mainwindow.h \
    task1.h \
    task2.h \
    task3.h \
    task4.h \
    task5.h \
    projecttask.h \
    check_headers.h

FORMS += \
    mainwindow.ui
