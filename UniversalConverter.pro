QT += widgets
CONFIG += c++17
TARGET = UniversalConverter
TEMPLATE = app

# Backend (без float, своя длинная арифметика)
SOURCES += \
    main.cpp \
    MainWindow.cpp \
    BigInteger.cpp \
    BigFraction.cpp \
    ConverterResult.cpp \
    DigitTokenizer.cpp \
    InputValidator.cpp \
    BaseParser.cpp \
    BaseFormatter.cpp \
    BaseConverter.cpp

HEADERS += \
    MainWindow.h \
    qt_arm_yield_fix.h \
    Constants.h \
    BigInteger.h \
    BigFraction.h \
    ConverterResult.h \
    DigitTokenizer.h \
    InputValidator.h \
    BaseParser.h \
    BaseFormatter.h \
    BaseConverter.h
