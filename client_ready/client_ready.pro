QT       += core gui widgets network

CONFIG   += c++17

TARGET = Client
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    reg_and_auth.cpp \
    client.cpp

HEADERS += \
    mainwindow.h \
    reg_and_auth.h \
    client.h

FORMS += \
    mainwindow.ui \
    reg_and_auth.ui
