QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    workrecord.cpp \
    workfilemanager.cpp

HEADERS += \
    mainwindow.h \
    workrecord.h \
    workfilemanager.h

FORMS += \
    mainwindow.ui
