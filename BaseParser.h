#ifndef BASEPARSER_H
#define BASEPARSER_H

#include "BigFraction.h"
#include "DigitTokenizer.h"

// Преобразование разобранной записи в системе p в точную дробь (§6 ТЗ).
class BaseParser {
public:
    // parsed — результат DigitTokenizer + InputValidator.
    // p — основание исходной системы.
    static BigFraction parse(const ParsedNumber& parsed, int p);

private:
    // Число из последовательности цифр в системе p: d0 d1 ... -> d0*p^(n-1) + ...
    static BigInteger digitsToInteger(const std::vector<DigitValue>& digits, int p);

    // p^k(k — количество цифр, не более ~100000 — умножай в цикле).
    static BigInteger powInt(const BigInteger& base, int exp);
};

#endif
