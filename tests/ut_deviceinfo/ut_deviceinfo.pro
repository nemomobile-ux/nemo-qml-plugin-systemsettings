TEMPLATE = app
TARGET = ut_deviceinfo

QT += testlib dbus
QT -= gui
CONFIG += testcase link_pkgconfig
PKGCONFIG += qofono-qt$${QT_MAJOR_VERSION}

CONFIG(USE_SSU) {
    PKGCONFIG += ssu-sysinfo
    DEFINES += HAS_SSUSYSINFO
}

# deviceinfo.cpp reads the fake sysfs that the test writes below this directory
DEFINES += SYSTEMSETTINGS_TEST_ROOT=\\\"$$OUT_PWD/root\\\"

INCLUDEPATH += ../../src
SOURCES += ut_deviceinfo.cpp ../../src/deviceinfo.cpp
HEADERS += ../../src/deviceinfo.h
