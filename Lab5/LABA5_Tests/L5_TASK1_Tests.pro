QT += testlib core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += console c++17
CONFIG -= app_bundle

TEMPLATE = app
TARGET = L5_TASK1_Tests

SOURCES += \
    tst_lab5.cpp \
    task2_string.cpp \
    task3.cpp

HEADERS += \
    task2_string.h \
    task3.h
