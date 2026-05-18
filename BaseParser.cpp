#include "BaseParser.h"

// =============================================================================
// BaseParser — ТВОЯ ЗАДАЧА (§6, §10 ТЗ)
// =============================================================================
//
// Обозначения:
//   I — integerPart_,  F — fractionalPart_,  P — periodPart_
//   k = fractionalPart_.size(),  m = periodPart_.size()
//
// Без периода (P пуст):
//   x = (I * p^k + F) / p^k
//
// С периодом:
//   x = (I * p^k * (p^m - 1) + F * (p^m - 1) + P) / (p^k * (p^m - 1))
//
// digitsToInteger:
//   value = 0
//   for d in digits: value = value * p + d.value_
//
// После построения BigFraction(num, den) дробь сократится в конструкторе.
//
// Проверка: 0.(3), p=10 -> 3/9 -> 1/3
//           [222][223], p=224 -> одно число I, без дроби

BigInteger BaseParser::digitsToInteger(const std::vector<DigitValue>& digits, int p) {
    (void) digits;
    (void) p;
    return BigInteger(0);  // TODO
}

BigInteger BaseParser::powInt(const BigInteger& base, int exp) {
    BigInteger result(1);
    for (int i = 0; i < exp; ++i) {
        result = result * base;
    }
    return result;
}

BigFraction BaseParser::parse(const ParsedNumber& parsed, int p) {
    (void) parsed;
    (void) p;
    return BigFraction(BigInteger(0), BigInteger(1));  // TODO
}
