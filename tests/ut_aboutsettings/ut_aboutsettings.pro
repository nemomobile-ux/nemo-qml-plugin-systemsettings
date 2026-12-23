TEMPLATE = app
TARGET = ut_aboutsettings

QT += testlib dbus
QT -= gui
CONFIG += testcase link_pkgconfig
PKGCONFIG += qofono-qt$${QT_MAJOR_VERSION}

CONFIG(USE_SSU) {
    PKGCONFIG += ssu-sysinfo
    DEFINES += HAS_SSUSYSINFO
}

# aboutsettings.cpp and deviceinfo.cpp read the fake files that the test writes below this directory
DEFINES += SYSTEMSETTINGS_TEST_ROOT=\\\"$$OUT_PWD/root\\\"

INCLUDEPATH += ../../src
SOURCES += ut_aboutsettings.cpp ../../src/aboutsettings.cpp ../../src/deviceinfo.cpp
HEADERS += ../../src/aboutsettings.h ../../src/aboutsettings_p.h ../../src/deviceinfo.h
