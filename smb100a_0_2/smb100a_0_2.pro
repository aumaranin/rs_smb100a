QT       += core gui widgets network

CONFIG += c++17

CONFIG -= debug_and_release debug_and_release_target

SOURCES += \
    main.cpp \
    smb100a.cpp \
    smb100agui.cpp \
    infogui.cpp \
    logform.cpp

HEADERS += \
    smb100a.h \
    smb100agui.h \
    logform.h \
    infogui.h

FORMS += \
    smb100agui.ui \
    logform.ui \
    infogui.ui

RESOURCES += \
    res.qrc
