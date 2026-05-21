QT += core testlib

CONFIG += console c++17
CONFIG -= app_bundle

TEMPLATE = app
TARGET = LABA6_QMAKE_Tests

SOURCES += \
    tst_laba6.cpp \
    firmfilelogic.cpp

HEADERS += \
    firmfilelogic.h
