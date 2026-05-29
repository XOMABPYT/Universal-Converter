#include "BaseParser.h"

BigInteger BaseParser::digitsToInteger(const std::vector<DigitValue>& digits, int p) {
    BigInteger result(0);
    const BigInteger base(static_cast<unsigned long long>(p));
    for (size_t i = 0; i < digits.size(); ++i) {
        result = result * base + BigInteger(static_cast<unsigned long long>(digits[i].value_));
    }
    return result;
}

BigInteger BaseParser::powInt(const BigInteger& base, int exp) {
    BigInteger result(1);
    for (int i = 0; i < exp; ++i) {
        result = result * base;
    }
    return result;
}

BigFraction BaseParser::parse(const ParsedNumber& parsed, int p) {
    const BigInteger base(static_cast<unsigned long long>(p));
    const BigInteger I = digitsToInteger(parsed.integerPart_, p);
    const BigInteger F = digitsToInteger(parsed.fractionalPart_, p);
    const BigInteger P = digitsToInteger(parsed.periodPart_, p);

    const int k = static_cast<int>(parsed.fractionalPart_.size());
    const int m = static_cast<int>(parsed.periodPart_.size());

    const BigInteger pk = powInt(base, k);

    if (m == 0) {
        BigInteger numerator = I * pk + F;
        BigInteger denominator = pk;
        return BigFraction(numerator, denominator);
    }

    const BigInteger pm = powInt(base, m);
    const BigInteger pmMinusOne = pm - BigInteger(1);

    BigInteger denominator = pk * pmMinusOne;
    BigInteger numerator = I * denominator + F * pmMinusOne + P;
    return BigFraction(numerator, denominator);
}
