QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = TypeTrace
TEMPLATE = app

CONFIG -= console

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
        main.cpp \
        mainwindow.cpp \
        renderer.cpp

HEADERS += \
        mainwindow.h \
        renderer.h

FORMS += \
        mainwindow.ui

RESOURCES += \
        resources.qrc

unix {
    LIBS += -lfreetype
    INCLUDEPATH += /usr/include/freetype2
}

win32 {
    LIBS += -lfreetype
    INCLUDEPATH += C:/msys64/mingw64/include/freetype2
}