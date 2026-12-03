QT       += core gui sql widgets
CONFIG   += c++11
TARGET    = HospitalDB
TEMPLATE  = app

SOURCES += main.cpp \
           database.cpp \
           mainwindow.cpp \
           patientdialog.cpp

HEADERS += database.h \
           mainwindow.h \
           patientdialog.h
