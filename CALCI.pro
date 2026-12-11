#.pro tells, which modules our application needs
#_________________________________________________
# Qt means qt modules used by the project,
# +=means adding modules to project ,
# CORE - provides basic features such as strings,Files and signals and slots, which helps different parts of program to communicate.(BASIC PROGRAM OPERATIONS)
# gui provides features For graphical user interface - windows ,buttons,text displays(WINDOW).

QT       += core gui

# add the widgets module when qt module is > 4, like 5,6. : condition true - qt adds widgets module to project(buttons,labels,text boxes and windows)
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets


# config - contains project build settings
# Tell the qt to compile our project using the c++11 standard
# use C++11 features while writing the program.
CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

# which source files using in project? adding source files to list,
#tells qt which c++ files it need to compile
#main- starting point , mainwindow- control calci window and its operations
SOURCES += \
            main.cpp \
            mainwindow.cpp


# header file that declare - mainwindow class - its variables, functions declrtns.
HEADERS += \ mainwindow.h


#tells qt which ui design files are used in project ,
# Forms - list of user interface files.
FORMS += \
    mainwindow.ui

# Default rules for deployment.
#qnx: target.path = /tmp/$${TARGET}/bin
#else: unix:!android: target.path = /opt/$${TARGET}/bin
#!isEmpty(target.path): INSTALLS += target
