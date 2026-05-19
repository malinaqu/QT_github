QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    algorithms.cpp

HEADERS += \
    mainwindow.h \
    algorithms.h \
    myvector.h \
    mypair.h
