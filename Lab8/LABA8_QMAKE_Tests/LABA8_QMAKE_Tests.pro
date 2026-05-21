QT += core testlib

CONFIG += console c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = LABA8_QMAKE_Tests

SOURCES += \
    tst_laba8.cpp

HEADERS += \
    task1.h \
    task1_impl.h \
    task2_array.h \
    task2_list.h \
    task3.h
