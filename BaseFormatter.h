#ifndef BASEFORMATTER_H
#define BASEFORMATTER_H

#include <string>

#include "BigFraction.h"
#include "ConverterResult.h"

class BaseFormatter {
public:
    static ConverterResult format(const BigFraction& value, int q);

private:
    static std::string formatInteger(const BigInteger& n, int q);

    static std::string formatDigit(int digit);

    static std::string formatFractional(const BigInteger& remainder, const BigInteger& denominator,
                                         int q, bool& truncated, std::string& truncationMessage);
};

#endif
