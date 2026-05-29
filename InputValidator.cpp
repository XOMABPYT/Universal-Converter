#include "InputValidator.h"

#include "Constants.h"

#include <cctype>

static bool parseBaseText(const std::string& text, int& value) {
    if (text.empty()) {
        return false;
    }
    long long cur = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        if (!(text[i] >= '0' && text[i] <= '9')) {
            return false;
        }
        cur = cur * 10 + (text[i] - '0');
        if (cur > Constants::MAX_BASE) {
            return false;
        }
    }
    value = static_cast<int>(cur);
    return true;
}

bool InputValidator::validateBases(const std::string& pText, const std::string& qText,
                                   int& p, int& q,
                                   std::string& errorMessage) {
    if (!parseBaseText(pText, p) || p < Constants::MIN_BASE || p > Constants::MAX_BASE) {
        errorMessage = "Ошибка: основание исходной системы должно быть целым числом от 2 до 500.";
        return false;
    }
    if (!parseBaseText(qText, q) || q < Constants::MIN_BASE || q > Constants::MAX_BASE) {
        errorMessage = "Ошибка: основание целевой системы должно быть целым числом от 2 до 500.";
        return false;
    }
    return true;
}

bool InputValidator::validateAll(const std::string& input, int p, int q,
                                 ParsedNumber& parsed,
                                 std::string& errorMessage,
                                 size_t& errorPosition) {
    if (p < Constants::MIN_BASE || p > Constants::MAX_BASE || q < Constants::MIN_BASE || q > Constants::MAX_BASE) {
        errorMessage = "Ошибка: основания систем должны быть в диапазоне от 2 до 500.";
        errorPosition = 0;
        return false;
    }

    if (input.empty()) {
        errorMessage = "Ошибка: входная строка пуста.";
        errorPosition = 0;
        return false;
    }

    for (size_t i = 0; i < input.size(); ++i) {
        if (std::isspace(static_cast<unsigned char>(input[i]))) {
            errorPosition = i;
            errorMessage = "Ошибка: пробелы внутри числа не допускаются.";
            return false;
        }
    }

    parsed = ParsedNumber();
    if (!DigitTokenizer::tokenize(input, parsed, errorMessage, errorPosition)) {
        return false;
    }

    for (size_t i = 0; i < parsed.integerPart_.size(); ++i) {
        if (parsed.integerPart_[i].value_ >= p) {
            errorPosition = 0;
            errorMessage = "Ошибка: цифра недопустима в системе счисления с данным основанием.";
            return false;
        }
    }
    for (size_t i = 0; i < parsed.fractionalPart_.size(); ++i) {
        if (parsed.fractionalPart_[i].value_ >= p) {
            errorPosition = 0;
            errorMessage = "Ошибка: цифра недопустима в системе счисления с данным основанием.";
            return false;
        }
    }
    for (size_t i = 0; i < parsed.periodPart_.size(); ++i) {
        if (parsed.periodPart_[i].value_ >= p) {
            errorPosition = 0;
            errorMessage = "Ошибка: цифра недопустима в системе счисления с данным основанием.";
            return false;
        }
    }

    return true;
}
