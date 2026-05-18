#ifndef BIGINTEGER_H
#define BIGINTEGER_H

// =============================================================================
// BigInteger — ГОТОВО (кроме multiplyKaratsuba)
// =============================================================================
// Внутреннее основание BASE = 10^9, цифры в digits_(младшие сначала).
// Не путать BASE с основаниями систем p и q в конвертере!
//
// Твоя задача: реализовать multiplyKaratsuba в BigInteger.cpp.
// multiplyNaive — O(n^2), уже есть; shiftLeft — для Карацубы.

#include <string>
#include <vector>

class BigInteger {
public:
    static const int BASE = 1000000000;
    static const int BASE_DIGITS = 9;

    BigInteger();
    BigInteger(unsigned long long value);
    BigInteger(const std::string& decimal);

    bool isZero() const;
    std::string toString() const;
    int cmp(const BigInteger& other) const;

    static BigInteger gcd(BigInteger a, BigInteger b);

    void mulSmall(int multiplier);
    int divModSmall(int divisor);

    friend BigInteger operator+ (BigInteger lhs, const BigInteger& rhs);
    friend BigInteger operator- (BigInteger lhs, const BigInteger& rhs);
    friend BigInteger operator* (const BigInteger& lhs, const BigInteger& rhs);
    friend BigInteger operator/ (const BigInteger& lhs, const BigInteger& rhs);
    friend BigInteger operator% (const BigInteger& lhs, const BigInteger& rhs);

    friend bool operator== (const BigInteger& lhs, const BigInteger& rhs);
    friend bool operator!= (const BigInteger& lhs, const BigInteger& rhs);
    friend bool operator< (const BigInteger& lhs, const BigInteger& rhs);
    friend bool operator<= (const BigInteger& lhs, const BigInteger& rhs);
    friend bool operator>(const BigInteger& lhs, const BigInteger& rhs);
    friend bool operator>= (const BigInteger& lhs, const BigInteger& rhs);

private:
    std::vector<int> digits_;

    void normalize();

    static BigInteger shiftLeft(const BigInteger& value, std::size_t blocks);
    static BigInteger subtractAbs(const BigInteger& larger, const BigInteger& smaller);

    static BigInteger multiplyNaive(const BigInteger& a, const BigInteger& b);
    static BigInteger multiplyKaratsuba(const BigInteger& a, const BigInteger& b);
    static BigInteger multiply(const BigInteger& a, const BigInteger& b);

    static void divMod(const BigInteger& dividend, const BigInteger& divisor,
                        BigInteger& quotient, BigInteger& remainder);

    friend class BigFraction;
};

#endif
