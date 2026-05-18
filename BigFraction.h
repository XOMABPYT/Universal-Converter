#ifndef BIGFRACTION_H
#define BIGFRACTION_H

// BigFraction — ГОТОВО. num_/den_, автоматическое сокращение через gcd.

#include "BigInteger.h"

class BigFraction {
public:
    BigFraction();
    BigFraction(BigInteger numerator, BigInteger denominator);

    bool isZero() const;

    const BigInteger& numerator() const { return num_; }
    const BigInteger& denominator() const { return den_; }

    BigInteger integerPart() const;
    BigInteger fractionRemainder() const;

    void reduce();

    friend BigFraction operator+ (const BigFraction& lhs, const BigFraction& rhs);
    friend BigFraction operator- (const BigFraction& lhs, const BigFraction& rhs);
    friend BigFraction operator* (const BigFraction& lhs, const BigFraction& rhs);
    friend BigFraction operator/ (const BigFraction& lhs, const BigFraction& rhs);

private:
    BigInteger num_;
    BigInteger den_;
};

#endif
