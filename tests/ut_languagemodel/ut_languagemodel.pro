TEMPLATE = app
TARGET = ut_languagemodel

QT += testlib dbus
QT -= gui
CONFIG += testcase link_pkgconfig
PKGCONFIG += nemodbus

# The model reads the fake /etc and /usr/share that the test writes below this directory
DEFINES += SYSTEMSETTINGS_TEST_ROOT=\\\"$$OUT_PWD/root\\\"

INCLUDEPATH += ../../src
SOURCES += ut_languagemodel.cpp ../../src/languagemodel.cpp ../../src/localeconfig.cpp
HEADERS += ../../src/languagemodel.h
