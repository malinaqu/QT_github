QT += testlib core

CONFIG += console c++17
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += \
    tst_testdate.cpp \
    date.cpp

HEADERS += \
    date.h
