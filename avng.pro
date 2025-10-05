TEMPLATE = app
TARGET = avng
CONFIG += c++20
QT = core gui

versionAtLeast(QT_VERSION, 6.3): QT += widgets

FORMS += \
    gui/boardwindow.ui \
    gui/patherrordialog.ui \
    gui/startwindow.ui

HEADERS += \
    board.h \
    coorIterator.hpp \
    fsUtils.h \
    parse/boardParser.h \
    parse/colorUtils.h \
    parse/counterParser.h \
    parse/image.h \
    parse/imageParser.h \
    parse/tableParser.h \
    parse/vector.h \
    parse/stb_image.h \
    gui/backend.h \
    gui/boardwindow.h \
    gui/basicFields.h \
    gui/fieldOpen.h \
    gui/fieldClosedMarkable.h \
    gui/fieldClosedForecast.h \
    gui/patherrordialog.h \
    gui/startwindow.h \
    gui/forecastThreads.h \
    solve/bignum.h \
    solve/binCoeffCounter.h \
    solve/forecaster.h \
    solve/forecasterCreator.h \
    solve/forecasterIterator.h \
    solve/sets.h \
    solve/diagnoser.h

SOURCES += \
    board.cpp \
    fsutils.cpp \
    parse/boardParser.cpp \
    parse/colorUtils.cpp \
    parse/counterParser.cpp \
    parse/image.cpp \
    parse/imageParser.cpp \
    parse/tableParser.cpp \
    parse/vector.cpp \
    gui/backend.cpp \
    gui/boardwindow.cpp \
    gui/basicFields.cpp \
    gui/fieldOpen.cpp \
    gui/fieldClosedMarkable.cpp \
    gui/fieldClosedForecast.cpp \
    gui/patherrordialog.cpp \
    gui/startwindow.cpp \
    gui/forecastThreads.cpp \
    solve/bignum.cpp \
    solve/binCoeffCounter.cpp \
    solve/forecaster.cpp \
    solve/forecasterCreator.cpp \
    solve/forecasterFields.cpp \
    solve/forecasterIterator.cpp \
    solve/sets.cpp \
    solve/diagnoser.cpp \
    mainGui.cpp
