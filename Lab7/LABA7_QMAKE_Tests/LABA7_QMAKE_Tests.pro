QT += testlib core

CONFIG += console c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = LABA7_QMAKE_Tests

SOURCES += \
    tst_laba7.cpp

HEADERS += \
    task1.h \
    task2.h \
    task3.h \
    task4.h \
    task5.h \
    projecttask.h \
    check_headers.h
