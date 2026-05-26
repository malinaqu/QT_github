QT += core testlib

CONFIG += console c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = LABA8_QMAKE_Tests

INCLUDEPATH += ../LABA8_LIB
LIBS += -L../lib -lLABA8_LIB

SOURCES += \
    tst_laba8.cpp
