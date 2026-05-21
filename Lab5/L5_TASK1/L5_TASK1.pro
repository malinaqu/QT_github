QT += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TEMPLATE = app
TARGET = L5_TASK1

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    task1.cpp \
    task2.cpp \
    task2_string.cpp \
    task3.cpp

HEADERS += \
    mainwindow.h \
    task1.h \
    task2.h \
    task2_string.h \
    task3.h

FORMS += \
    mainwindow.ui

DISTFILES += \
    iarusski.txt
