QT += core gui widgets

CONFIG += c++17
TEMPLATE = app
TARGET = LABA8_QMAKE

INCLUDEPATH += ../LABA8_LIB
LIBS += -L../lib -lLABA8_LIB

SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    mainwindow.h

FORMS += \
    mainwindow.ui
