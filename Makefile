# Сборка backend без Qt: make test
# Сборка GUI: qmake UniversalConverter.pro && make

CXX ?= c++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

BACKEND_SOURCES = \
	BigInteger.cpp \
	BigFraction.cpp \
	ConverterResult.cpp \
	DigitTokenizer.cpp \
	InputValidator.cpp \
	BaseParser.cpp \
	BaseFormatter.cpp \
	BaseConverter.cpp

BACKEND_HEADERS = \
	Constants.h \
	BigInteger.h \
	BigFraction.h \
	ConverterResult.h \
	DigitTokenizer.h \
	InputValidator.h \
	BaseParser.h \
	BaseFormatter.h \
	BaseConverter.h

.PHONY: all test clean

all: test

# Тесты BigInteger + BigFraction (+ заглушки конвертера)
test: main_console.cpp $(BACKEND_SOURCES) $(BACKEND_HEADERS)
	$(CXX) $(CXXFLAGS) -o $@ main_console.cpp $(BACKEND_SOURCES)
	./test

clean:
	rm -f test
