#include "DigitTokenizer.h"

// =============================================================================
// DigitTokenizer — ТВОЯ ЗАДАЧА (§2–3 ТЗ)
// =============================================================================
//
// Алгоритм tokenize:
// 1. Пройти строку слева направо, pos = 0.
// 2. До точки — читать цифры целой части (хотя бы одна цифра обязательна в конце).
// 3. '.' — не более одной; после точки — дробная часть и/или период.
// 4. '(' — начало периода (только после точки); ')' — конец; после ')' символов быть не должно.
// 5. Обычная цифра: '0'-'9', 'A'-'Z' / 'a'-'z' -> 0..35.
// 6. [d] — одна цифра: внутри только десятичные цифры, значение d.
// 7. Запрещено: ".123", "123.", "123()", "123.()", "1.2.3", пустой период "0.()".
//
// readBracketDigit: от '[' до ']', собрать число d.
// readPlainDigit: один символ или буква.
//
// Пока не реализовано — заглушка для сборки проекта.

bool DigitTokenizer::readBracketDigit(const std::string& input, size_t& pos, int& value,
                                       std::string& errorMessage, size_t& errorPosition) {
    (void) input;
    (void) pos;
    (void) value;
    errorMessage = "DigitTokenizer::readBracketDigit: не реализовано";
    errorPosition = 0;
    return false;
}

bool DigitTokenizer::readPlainDigit(const std::string& input, size_t& pos, int& value) {
    (void) input;
    (void) pos;
    (void) value;
    return false;
}

bool DigitTokenizer::tokenize(const std::string& input,
                               ParsedNumber& out,
                               std::string& errorMessage,
                               size_t& errorPosition) {
    (void) input;
    out = ParsedNumber();
    errorMessage = "DigitTokenizer::tokenize: не реализовано";
    errorPosition = 0;
    return false;
}
