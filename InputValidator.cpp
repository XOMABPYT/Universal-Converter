#include "InputValidator.h"

#include "Constants.h"

#include <cctype>

// =============================================================================
// InputValidator — ТВОЯ ЗАДАЧА (§11 ТЗ)
// =============================================================================
//
// validateBases:
// - pText, qText — только цифры 0-9, без пробелов.
// - 2 <= p, q <= 500.
// - Примеры ошибок из ТЗ:
//   «Ошибка: основание исходной системы должно быть целым числом от 2 до 500.»
//
// validateAll:
// 1. input не пуст.
// 2. Вызвать DigitTokenizer::tokenize.
// 3. Для каждой цифры в parsed: value < p.
// 4. Правила периода: если periodPart_ не пуст — fractionalPart_ может быть пуст?
//    По ТЗ период только у дроби: нужна точка; см. примеры §3.
// 5. При p <= 12 запись 0.[12] недопустима (12 >= p).
//
// Подсказка: parse int из строки вручную или через BigInteger(string) для p/q.

bool InputValidator::validateBases(const std::string& pText, const std::string& qText,
                                    int& p, int& q,
                                    std::string& errorMessage) {
    (void) pText;
    (void) qText;
    (void) p;
    (void) q;
    errorMessage = "InputValidator::validateBases: не реализовано";
    return false;
}

bool InputValidator::validateAll(const std::string& input, int p, int q,
                                  ParsedNumber& parsed,
                                  std::string& errorMessage,
                                  size_t& errorPosition) {
    (void) input;
    (void) p;
    (void) q;
    (void) parsed;
    errorMessage = "InputValidator::validateAll: не реализовано";
    errorPosition = 0;
    return false;
}
