#include "BaseFormatter.h"

#include "Constants.h"

#include <map>

// =============================================================================
// BaseFormatter — ТВОЯ ЗАДАЧА (§4, §5, §12 ТЗ)
// =============================================================================
//
// format(value, q):
// 1. num/den уже сокращены.
// 2. intPart = num / den, rem = num % den.
// 3. Если value == 0 -> output "0" (§4).
// 4. output = formatInteger(intPart, q).
// 5. Если rem != 0: output += "." + formatFractional(rem, den, q, ...).
//
// formatFractional(алгоритм §12):
//   map<BigInteger, size_t> seen;
//   while rem != 0 и длина < MAX_OUTPUT_LENGTH:
//     если rem в seen -> период с seen[rem] до конца, обернуть в ()
//     seen[rem] = текущая_длина
//     rem = rem * q
//     digit = rem / den,  rem = rem % den
//     добавить formatDigit(digit)
//   если превысили лимит -> truncated, "...", сообщение из §5
//
// formatDigit:
//   0-9 -> символ, 10-35 -> 'A'..'Z', >=36 -> "[value]"
//
// Проверка: 1/3 в двоичной -> "0.0(0011)"

ConverterResult BaseFormatter::format(const BigFraction& value, int q) {
    (void) value;
    (void) q;
    return ConverterResult::failure("BaseFormatter::format: не реализовано");
}

std::string BaseFormatter::formatInteger(const BigInteger& n, int q) {
    (void) n;
    (void) q;
    return "0";  // TODO
}

std::string BaseFormatter::formatDigit(int digit) {
    (void) digit;
    return "0";  // TODO
}

std::string BaseFormatter::formatFractional(const BigInteger& remainder,
                                               const BigInteger& denominator,
                                               int q, bool& truncated,
                                               std::string& truncationMessage) {
    (void) remainder;
    (void) denominator;
    (void) q;
    truncated = false;
    truncationMessage.clear();
    return "";  // TODO
}
