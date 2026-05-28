#ifndef DIGITTOKENIZER_H
#define DIGITTOKENIZER_H

#include <string>
#include <vector>

// Одна цифра в системе счисления с основанием p(значение уже разобрано).
struct DigitValue {
    int value_ = 0;

    DigitValue (int value) : value_(value) {}
};

// Разбор строки input на части (§2–3 ТЗ).
// Пример: "1.A(B)" -> целая [1], дробная [10], период [11] при p=16.
struct ParsedNumber {
    std::vector<DigitValue> integerPart_;
    std::vector<DigitValue> fractionalPart_;
    std::vector<DigitValue> periodPart_;
};

// Лексический разбор: символы -> цифры, точка, скобки периода.
// Не проверяет основание p — это делает InputValidator / BaseParser.
class DigitTokenizer {
public:
    // Разобрать input. При ошибке вернуть false и записать errorMessage.
    // errorPosition — индекс символа (0-based) для сообщения «в позиции N».
    static bool tokenize(const std::string& input,
                          ParsedNumber& out,
                          std::string& errorMessage,
                          size_t& errorPosition);

private:
    static bool readBracketDigit(const std::string& input, size_t& pos, int& value,
                                  std::string& errorMessage, size_t& errorPosition);

    static bool readPlainDigit(const std::string& input, size_t& pos, int& value,
                                      std::string& errorMessage, size_t& errorPosition);
};

#endif
