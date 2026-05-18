#include "BigInteger.h"

// Реализовано: +, -, *, /, %, gcd, mulSmall, divModSmall, toString, сравнения.
// multiplyKaratsuba — см. ревью: нужно одно m для a и b.

#include <algorithm>
#include <stdexcept>

using std::string;
using std::vector;

BigInteger::BigInteger() {
    digits_.push_back(0);
}

BigInteger::BigInteger(unsigned long long value) {
    if (value == 0) {
        digits_.push_back(0);
        return;
    }
    while (value > 0) {
        digits_.push_back(static_cast<int>(value % BASE));
        value /= BASE;
    }
}

BigInteger::BigInteger(const string& decimal) {
    if (decimal.empty()) {
        throw std::invalid_argument("BigInteger: empty string");
    }
    digits_.push_back(0);
    for (char ch : decimal) {
        if (ch < '0' || ch > '9') {
            throw std::invalid_argument("BigInteger: non-decimal character");
        }
        mulSmall(10);
        *this = *this + BigInteger(static_cast<unsigned long long>(ch - '0'));
    }
    normalize();
}

void BigInteger::normalize() {
    while (digits_.size() > 1 && digits_.back() == 0) {
        digits_.pop_back();
    }
    if (digits_.empty()) {
        digits_.push_back(0);
    }
}

bool BigInteger::isZero() const {
    return digits_.size() == 1 && digits_[0] == 0;
}

int BigInteger::cmp(const BigInteger& other) const {
    if (digits_.size() != other.digits_.size()) {
        return digits_.size() < other.digits_.size() ? -1 : 1;
    }
    for (int i = static_cast<int>(digits_.size()) - 1; i >= 0; --i) {
        if (digits_[i] != other.digits_[i]) {
            return digits_[i] < other.digits_[i] ? -1 : 1;
        }
    }
    return 0;
}

string BigInteger::toString() const {
    if (isZero()) {
        return "0";
    }
    string result = std::to_string(digits_.back());
    for (int i = static_cast<int>(digits_.size()) - 2; i >= 0; --i) {
        string block = std::to_string(digits_[i]);
        result.append(BASE_DIGITS - static_cast<int>(block.size()), '0');
        result += block;
    }
    return result;
}

void BigInteger::mulSmall(int multiplier) {
    if (multiplier < 0) {
        throw std::invalid_argument("BigInteger: negative multiplier");
    }
    if (multiplier == 0 || isZero()) {
        digits_.assign(1, 0);
        return;
    }
    unsigned long long carry = 0;
    for (std::size_t i = 0; i < digits_.size(); ++i) {
        unsigned long long cur = static_cast<unsigned long long>(digits_[i]) * multiplier + carry;
        digits_[i] = static_cast<int>(cur % BASE);
        carry = cur / BASE;
    }
    while (carry > 0) {
        digits_.push_back(static_cast<int>(carry % BASE));
        carry /= BASE;
    }
    normalize();
}

int BigInteger::divModSmall(int divisor) {
    if (divisor <= 0) {
        throw std::invalid_argument("BigInteger: divisor must be positive");
    }
    unsigned long long remainder = 0;
    for (int i = static_cast<int>(digits_.size()) - 1; i >= 0; --i) {
        unsigned long long cur = remainder * BASE + digits_[i];
        digits_[i] = static_cast<int>(cur / divisor);
        remainder = cur % divisor;
    }
    normalize();
    return static_cast<int>(remainder);
}

BigInteger BigInteger::gcd(BigInteger a, BigInteger b) {
    while (!b.isZero()) {
        BigInteger t = a % b;
        a = b;
        b = t;
    }
    return a;
}

BigInteger BigInteger::shiftLeft(const BigInteger& value, std::size_t blocks) {
    if (value.isZero() || blocks == 0) {
        return value;
    }
    BigInteger result;
    result.digits_.assign(blocks, 0);
    result.digits_.insert(result.digits_.end(), value.digits_.begin(), value.digits_.end());
    result.normalize();
    return result;
}

BigInteger BigInteger::subtractAbs(const BigInteger& larger, const BigInteger& smaller) {
    BigInteger result;
    result.digits_.resize(larger.digits_.size());
    long long borrow = 0;
    for (std::size_t i = 0; i < larger.digits_.size(); ++i) {
        long long cur = static_cast<long long>(larger.digits_[i]) - borrow;
        if (i < smaller.digits_.size()) {
            cur -= smaller.digits_[i];
        }
        if (cur < 0) {
            cur += BASE;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.digits_[i] = static_cast<int>(cur);
    }
    result.normalize();
    return result;
}

BigInteger operator+ (BigInteger lhs, const BigInteger& rhs) {
    if (lhs.isZero()) {
        return rhs;
    }
    if (rhs.isZero()) {
        return lhs;
    }
    const std::size_t n = std::max(lhs.digits_.size(), rhs.digits_.size());
    lhs.digits_.resize(n);
    unsigned long long carry = 0;
    for (std::size_t i = 0; i < n || carry; ++i) {
        if (i == lhs.digits_.size()) {
            lhs.digits_.push_back(0);
        }
        unsigned long long sum = lhs.digits_[i] + carry;
        if (i < rhs.digits_.size()) {
            sum += rhs.digits_[i];
        }
        lhs.digits_[i] = static_cast<int>(sum % BigInteger::BASE);
        carry = sum / BigInteger::BASE;
    }
    lhs.normalize();
    return lhs;
}

BigInteger operator- (BigInteger lhs, const BigInteger& rhs) {
    if (rhs.isZero()) {
        return lhs;
    }
    if (lhs.cmp(rhs) < 0) {
        throw std::invalid_argument("BigInteger: subtraction would be negative");
    }
    return BigInteger::subtractAbs(lhs, rhs);
}

BigInteger BigInteger::multiplyNaive(const BigInteger& a, const BigInteger& b) {
    if (a.isZero() || b.isZero()) {
        return BigInteger(0);
    }
    BigInteger result;
    result.digits_.assign(a.digits_.size() + b.digits_.size(), 0);
    for (std::size_t i = 0; i < a.digits_.size(); ++i) {
        unsigned long long carry = 0;
        for (std::size_t j = 0; j < b.digits_.size() || carry; ++j) {
            unsigned long long cur = result.digits_[i + j] + carry;
            if (j < b.digits_.size()) {
                cur += static_cast<unsigned long long>(a.digits_[i]) * b.digits_[j];
            }
            result.digits_[i + j] = static_cast<int>(cur % BASE);
            carry = cur / BASE;
        }
    }
    result.normalize();
    return result;
}

BigInteger BigInteger::multiplyKaratsuba(const BigInteger& a, const BigInteger& b) {
    if (std::max(a.digits_.size(), b.digits_.size()) <= 32) {
        return multiplyNaive(a, b);
    }
    
    BigInteger aLow, aHigh, bLow, bHigh;
    int m = std::max(a.digits_.size(), b.digits_.size()) / 2;
    for (int i = 0; i < m; ++i) {
        if (i < a.digits_.size()) aLow.digits_.push_back(a.digits_[i]);
        if (i < b.digits_.size()) bLow.digits_.push_back(b.digits_[i]);
    }

    for (int i = m; i < a.digits_.size(); ++i) {
        aHigh.digits_.push_back(a.digits_[i]);
    }

    for (int i = m; i < b.digits_.size(); ++i) {
        bHigh.digits_.push_back(b.digits_[i]);
    }

    BigInteger z0 = multiplyKaratsuba(aLow, bLow), z1 = multiplyKaratsuba(aHigh, bHigh);
    BigInteger z = multiplyKaratsuba(aLow + aHigh, bLow + bHigh) - z0 - z1;

    return shiftLeft(z1, 2 * m) + shiftLeft(z, m) + z0;
}

BigInteger BigInteger::multiply(const BigInteger& a, const BigInteger& b) {
    return multiplyKaratsuba(a, b);
}

BigInteger operator* (const BigInteger& lhs, const BigInteger& rhs) {
    return BigInteger::multiply(lhs, rhs);
}

void BigInteger::divMod(const BigInteger& dividend, const BigInteger& divisor,
                            BigInteger& quotient, BigInteger& remainder) {
    if (divisor.isZero()) {
        throw std::invalid_argument("BigInteger: division by zero");
    }
    if (dividend.cmp(divisor) < 0) {
        quotient = BigInteger(0);
        remainder = dividend;
        return;
    }

    BigInteger low(0);
    BigInteger high = dividend;
    quotient = BigInteger(0);

    while (low <= high) {
        BigInteger mid = low + high;
        mid.divModSmall(2);
        BigInteger product = multiply(mid, divisor);
        if (product.cmp(dividend) <= 0) {
            quotient = mid;
            low = mid + BigInteger(1);
        } else {
            if (mid.isZero()) {
                break;
            }
            high = mid - BigInteger(1);
        }
    }

    remainder = dividend - multiply(quotient, divisor);
}

BigInteger operator/ (const BigInteger& lhs, const BigInteger& rhs) {
    BigInteger q, r;
    BigInteger::divMod(lhs, rhs, q, r);
    return q;
}

BigInteger operator% (const BigInteger& lhs, const BigInteger& rhs) {
    BigInteger q, r;
    BigInteger::divMod(lhs, rhs, q, r);
    return r;
}

bool operator== (const BigInteger& lhs, const BigInteger& rhs) {
    return lhs.cmp(rhs) == 0;
}

bool operator!= (const BigInteger& lhs, const BigInteger& rhs) {
    return lhs.cmp(rhs) != 0;
}

bool operator< (const BigInteger& lhs, const BigInteger& rhs) {
    return lhs.cmp(rhs) < 0;
}

bool operator<= (const BigInteger& lhs, const BigInteger& rhs) {
    return lhs.cmp(rhs) <= 0;
}

bool operator>(const BigInteger& lhs, const BigInteger& rhs) {
    return lhs.cmp(rhs) > 0;
}

bool operator>= (const BigInteger& lhs, const BigInteger& rhs) {
    return lhs.cmp(rhs) >= 0;
}
