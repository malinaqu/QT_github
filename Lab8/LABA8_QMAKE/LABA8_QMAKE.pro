QT += core gui widgets

CONFIG += c++17
TEMPLATE = app
TARGET = LABA8_QMAKE

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    task1.cpp \
    task2_array.cpp \
    task3.cpp

HEADERS += \
    mainwindow.h \
    task1.h \
    task1_impl.h \
    task2_array.h \
    task2_list.h \
    task3.h

FORMS += \
    mainwindow.ui
