#include "BigFraction.h"

#include <stdexcept>

BigFraction::BigFraction() : num_(0), den_(1) {}

BigFraction::BigFraction(BigInteger numerator, BigInteger denominator)
    : num_(numerator), den_(denominator) {
    if (den_.isZero()) {
        throw std::invalid_argument("BigFraction: zero denominator");
    }
    reduce();
}

bool BigFraction::isZero() const {
    return num_.isZero();
}

void BigFraction::reduce() {
    if (num_.isZero()) {
        den_ = BigInteger(1);
        return;
    }
    BigInteger g = BigInteger::gcd(num_, den_);
    num_ = num_ / g;
    den_ = den_ / g;
}

BigInteger BigFraction::integerPart() const {
    return num_ / den_;
}

BigInteger BigFraction::fractionRemainder() const {
    return num_ % den_;
}

BigFraction operator+ (const BigFraction& lhs, const BigFraction& rhs) {
    BigInteger newNum = lhs.num_ * rhs.den_ + rhs.num_ * lhs.den_;
    BigInteger newDen = lhs.den_ * rhs.den_;
    return BigFraction(newNum, newDen);
}

BigFraction operator- (const BigFraction& lhs, const BigFraction& rhs) {
    BigInteger newNum = lhs.num_ * rhs.den_ - rhs.num_ * lhs.den_;
    if (newNum.cmp(BigInteger(0)) < 0) {
        throw std::invalid_argument("BigFraction: negative subtraction result");
    }
    BigInteger newDen = lhs.den_ * rhs.den_;
    return BigFraction(newNum, newDen);
}

BigFraction operator* (const BigFraction& lhs, const BigFraction& rhs) {
    return BigFraction(lhs.num_ * rhs.num_, lhs.den_ * rhs.den_);
}

BigFraction operator/ (const BigFraction& lhs, const BigFraction& rhs) {
    if (rhs.num_.isZero()) {
        throw std::invalid_argument("BigFraction: division by zero");
    }
    return BigFraction(lhs.num_ * rhs.den_, lhs.den_ * rhs.num_);
}
