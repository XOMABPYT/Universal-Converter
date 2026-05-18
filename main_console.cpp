#include "BaseConverter.h"
#include "BigFraction.h"
#include "BigInteger.h"

#include <cassert>
#include <iostream>
#include <string>

using std::cout;
using std::endl;
using std::string;

// Консольные тесты без Qt. Сборка: make test  или  make backend_test
//
// Порядок разработки:
// 1. make test          — BigInteger / BigFraction(уже работают)
// 2. Реализуй DigitTokenizer, InputValidator, BaseParser, BaseFormatter, BaseConverter
// 3. Раскомментируй тесты из §16 ТЗ в testConverterExamples()

static void testBigInteger() {
    assert((BigInteger("10") + BigInteger("5")).toString() == "15");
    assert((BigInteger("100") - BigInteger("1")).toString() == "99");
    assert(BigInteger::gcd(BigInteger(48), BigInteger(18)).toString() == "6");
    cout << "BigInteger: OK" << endl;
}

static void testBigFraction() {
    const BigFraction half(BigInteger(1), BigInteger(2));
    const BigFraction third(BigInteger(1), BigInteger(3));
    const BigFraction sum = half + third;
    assert(sum.numerator().toString() == "5");
    assert(sum.denominator().toString() == "6");
    cout << "BigFraction: OK" << endl;
}

static void testConverterExamples() {
    // TODO: после реализации BaseConverter раскомментируй и проверь §16 ТЗ.
    //
    // struct Case { int p, q; const char* input; const char* expected; };
    // Case cases[] = {
    //     {10, 2, "10", "1010"},
    //     {10, 2, "0.5", "0.1"},
    //     {10, 2, "0.1", "0.0(0011)"},
    //     ...
    // };
    // for (auto& c : cases) {
    //     auto r = BaseConverter::convert(c.input, c.p, c.q);
    //     assert(r.ok_ && r.output_ == c.expected);
    // }
    cout << "Converter examples: пропущено (реализуй BaseConverter)" << endl;
}

int main() {
    testBigInteger();
    testBigFraction();
    testConverterExamples();
    return 0;
}
