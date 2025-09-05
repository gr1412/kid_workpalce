QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    login.cpp \
    main.cpp \
    main_widget.cpp \
    mainwindow.cpp \
    zhuce.cpp

HEADERS += \
    login.h \
    main_widget.h \
    mainwindow.h \
    zhuce.h

#QMAKE_USE +=mysql
OTHER_FILES += mysql.json

INCLUDEPATH += "D:/ProgramData/mysql-9.2.0-winx64/include"
LIBS += "D:/ProgramData/mysql-9.2.0-winx64/lib/libmysql.lib"

DESTDIR = D:/Code/QT/QT_test/test/lib

FORMS += \
    login.ui \
    main_widget.ui \
    mainwindow.ui \
    zhuce.ui

TRANSLATIONS += \
    test_zh_CN.ts
CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


