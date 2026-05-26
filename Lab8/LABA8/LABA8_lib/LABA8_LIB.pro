QT -= gui
CONFIG += c++17 staticlib
TEMPLATE = lib
TARGET = LABA8_LIB
DESTDIR = ../lib

SOURCES += \
    laba8lib.cpp

HEADERS += \
    task1.h \
    task1_impl.h \
    task2_array.h \
    task2_list.h \
    task3.h
