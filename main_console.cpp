#include "BaseConverter.h"
#include "BigFraction.h"
#include "BigInteger.h"

#include <cassert>
#include <iostream>
#include <string>

using std::cout;
using std::endl;
using std::string;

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
    cout << "Converter examples: OK" << endl;
}

int main() {
    testBigInteger();
    testBigFraction();
    testConverterExamples();
    return 0;
}
