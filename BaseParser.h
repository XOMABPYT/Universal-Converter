#ifndef BASEPARSER_H
#define BASEPARSER_H

#include "BigFraction.h"
#include "DigitTokenizer.h"

class BaseParser {
public:
    static BigFraction parse(const ParsedNumber& parsed, int p);

private:
    static BigInteger digitsToInteger(const std::vector<DigitValue>& digits, int p);

    static BigInteger powInt(const BigInteger& base, int exp);
};

#endif
