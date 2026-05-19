QT       += core

CONFIG += console c++11
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += \
    main.cpp \
    expression.cpp \
    number.cpp \
    binaryoperation.cpp \
    check_equals.cpp

HEADERS += \
    expression.h \
    number.h \
    binaryoperation.h \
    check_equals.h
