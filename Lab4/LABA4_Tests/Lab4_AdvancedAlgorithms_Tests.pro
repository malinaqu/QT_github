QT += testlib core

CONFIG += console c++17
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += \
    tst_algorithms.cpp \
    algorithms.cpp

HEADERS += \
    algorithms.h \
    myvector.h \
    mypair.h
