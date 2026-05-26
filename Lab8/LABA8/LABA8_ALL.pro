TEMPLATE = subdirs
CONFIG += ordered

SUBDIRS += \
    LABA8_LIB \
    LABA8_QMAKE \
    LABA8_QMAKE_Tests

LABA8_QMAKE.depends = LABA8_LIB
LABA8_QMAKE_Tests.depends = LABA8_LIB
