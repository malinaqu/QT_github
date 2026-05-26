QT += testlib core

CONFIG += console c++17
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += \
    tst_recursions.cpp \
    recursions.cpp

HEADERS += \
    recursions.h
