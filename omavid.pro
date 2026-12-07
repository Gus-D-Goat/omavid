QT += core gui qml quick quickcontrols2 multimedia

CONFIG += c++17 release
TARGET = omavid
TEMPLATE = app

HEADERS += \
    src/filepicker.h \
    src/ffmpeg.h \
    src/clip.h \
    src/thumbworker.h \
    src/thumbprovider.h \
    src/backend.h

SOURCES += \
    src/main.cpp \
    src/ffmpeg.cpp \
    src/clip.cpp \
    src/thumbworker.cpp \
    src/thumbprovider.cpp \
    src/backend.cpp

RESOURCES += src/resources.qrc

linux {
    QT += dbus
    HEADERS += src/portalfilepicker.h
    SOURCES += src/portalfilepicker.cpp
}

win32 {
    QT += widgets
    HEADERS += src/nativefilepicker.h
    SOURCES += src/nativefilepicker.cpp
    RC_FILE = pkgbuild/omavid.rc
}
