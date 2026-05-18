#ifndef INPUTVALIDATOR_H
#define INPUTVALIDATOR_H

#include <string>

#include "DigitTokenizer.h"

// Проверка корректности p, q и строки input(§11 ТЗ).
class InputValidator {
public:
    // Проверить только основания (строки из UI или файла).
    static bool validateBases(const std::string& pText, const std::string& qText,
                               int& p, int& q,
                               std::string& errorMessage);

    // Полная проверка: p, q, input + разбор цифр (значение < p).
    static bool validateAll(const std::string& input, int p, int q,
                            ParsedNumber& parsed,
                            std::string& errorMessage,
                            size_t& errorPosition);
};

#endif
