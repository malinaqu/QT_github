QT += testlib core

CONFIG += console c++17
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += \
    tst_testworkrecord.cpp \
    workrecord.cpp \
    workfilemanager.cpp

HEADERS += \
    workrecord.h \
    workfilemanager.h
