#ifndef BASEFORMATTER_H
#define BASEFORMATTER_H

#include <string>

#include "BigFraction.h"
#include "ConverterResult.h"

// Вывод сокращённой дроби в системе счисления q(§4, §5, §12 ТЗ).
class BaseFormatter {
public:
    static ConverterResult format(const BigFraction& value, int q);

private:
    // Целая часть n в системе q(деление с остатком).
    static std::string formatInteger(const BigInteger& n, int q);

    // Одна цифра 0..q-1 в каноническом виде: 0-9, A-Z, [36+].
    static std::string formatDigit(int digit);

    // Дробная часть: длинное деление + поиск периода (map остаток -> позиция).
    // maxLen — лимит символов (Constants::MAX_OUTPUT_LENGTH).
    static std::string formatFractional(const BigInteger& remainder, const BigInteger& denominator,
                                         int q, bool& truncated, std::string& truncationMessage);
};

#endif
