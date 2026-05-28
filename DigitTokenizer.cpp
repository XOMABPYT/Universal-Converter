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

bool DigitTokenizer::readBracketDigit(const std::string& input, size_t& pos, int& value, std::string& errorMessage, size_t& errorPosition) {
    ++pos;
    if (pos < input.size()) {
        if (input[pos] == ']') {
            errorPosition = pos;
            errorMessage = "В квадратных скобках пусто " + std::to_string(errorPosition);
            return false;
        }
    }
    for (;(pos < input.size()); ++pos) {
        if (input[pos] != ']') {
            if (input[pos] >= '0' && input[pos] <= '9') {
                value = value * 10 + input[pos] - '0';
            } else {
                errorPosition = pos;
                errorMessage = "В квадратных скобках не арабская цифра на позиции " + std::to_string(errorPosition);
                return false;
            }
        } else {
            break;
        }
    }
    if (pos == input.size() && input[pos - 1] != ']') {
        errorPosition = pos - 1;
        errorMessage = "Ошибка: квадратная скобка не закрылась";
        return false;
    }
    return true;
}

bool DigitTokenizer::readPlainDigit(const std::string& input, size_t& pos, int& value, std::string& errorMessage,
                               size_t& errorPosition) {
    if (input[pos] >= '0' && input[pos] <= '9') {
        value = input[pos] - '0';
        return true;
    }
        
    if ((input[pos] >= 'A' && input[pos] <= 'Z')) {
        value = input[pos] - 'A' + 10;
        return true;
    }

    if ((input[pos] >= 'a' && input[pos] <= 'z')) {
        value = input[pos] - 'a' + 10;
        return true;
    }

    errorPosition = pos;
    errorMessage = "Недопустимый символ на позиции " + std::to_string(errorPosition);
    return false;
}

bool DigitTokenizer::tokenize(const std::string& input,
                               ParsedNumber& out,
                               std::string& errorMessage,
                               size_t& errorPosition) {
    size_t poss = 0;
    bool haspoint = false;
    bool hasperiod = false;
    if (input.size() == 0) {
        errorMessage = "Ошибка: входная строка пустая";
        errorPosition = 0;
        return false;
    }

    for (size_t i = poss; i < input.size(); ++i) {
        int value = 0;
        if (input[i] == '.') {
            if (i == input.size() - 1) {
                errorPosition = i;
                errorMessage = "Ошибка: после точки нет других цифр";
                return false;
            }
            poss = i + 1;
            haspoint = true;
            break;
        }
        if (input[i] == '(') {
            errorPosition = i;
            errorMessage = "Ошибка: период начался до точки";
            return false;
        }
        if (input[i] == ')') {
            errorPosition = i;
            errorMessage = "Ошибка: период начался до точки";
            return false;
        }
        if (input[i] == '[') {
            int value = 0;
            if (readBracketDigit(input, i, value, errorMessage, errorPosition)) {
                out.integerPart_.push_back(DigitValue(value));
            } else {
                return false;
            }
            continue;
        }
        if (readPlainDigit(input, i, value, errorMessage, errorPosition)) {
            out.integerPart_.push_back(value);
        } else {
            return false;
        }
    }
    if (haspoint) {
        for (size_t i = poss; i < input.size(); ++i) {
            int value = 0;
            if (input[i] == '.') {
                errorPosition = i;
                errorMessage = "Ошибка: В строке больше одной точки";
                return false;
            }
            if (input[i] == '(') {
                hasperiod = true;
                poss = i + 1;
                break;
            }
            if (input[i] == ')') {
                errorPosition = i;
                errorMessage = "Ошибка: период закончился не начавшись";
                return false;
            }
            if (input[i] == '[') {
                int value = 0;
                if (readBracketDigit(input, i, value, errorMessage, errorPosition)) {
                    out.fractionalPart_.push_back(DigitValue(value));
                } else {
                    return false;
                }
                continue;
            }
            if (readPlainDigit(input, i, value, errorMessage, errorPosition)) {
                out.fractionalPart_.push_back(value);
            } else {
                return false;
            }
        }
        if (hasperiod) {
            for (size_t i = poss; i < input.size(); ++i) {
                int value = 0;
                if (input[i] == '.') {
                    errorPosition = i;
                    errorMessage = "Ошибка: В строке больше одной точки";
                    return false;
                }
                if (input[i] == '(') {
                    errorPosition = i;
                    errorMessage = "Ошибка: период начался дважды";
                    return false;
                }
                if (input[i] == ')') {
                    if (i != input.size() - 1) {
                        errorPosition = i;
                        errorMessage = "Ошибка: после периода есть другие цифры";
                        return false;
                    }
                    if (input[i-1] == '(') {
                        errorPosition = i;
                        errorMessage = "Ошибка: период пустой";
                        return false;
                    }
                }
                if (input[i] == '[') {
                    int value = 0;
                    if (readBracketDigit(input, i, value, errorMessage, errorPosition)) {
                        out.periodPart_.push_back(DigitValue(value));
                    } else {
                        return false;
                    }
                    continue;
                }
                if (readPlainDigit(input, i, value, errorMessage, errorPosition)) {
                    out.periodPart_.push_back(value);
                } else {
                    return false;
                }
            }
        }
    }

    return true;
}
