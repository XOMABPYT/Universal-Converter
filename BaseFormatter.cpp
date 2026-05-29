#include "BaseFormatter.h"

#include "Constants.h"

#include <map>
#include <vector>

static int toSmallInt(const BigInteger& x) {
    std::string s = x.toString();
    int value = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        value = value * 10 + (s[i] - '0');
    }
    return value;
}

ConverterResult BaseFormatter::format(const BigFraction& value, int q) {
    if (value.isZero()) {
        return ConverterResult::success("0");
    }

    BigInteger integerPart = value.integerPart();
    BigInteger remainder = value.fractionRemainder();

    std::string result = formatInteger(integerPart, q);
    bool truncated = false;
    std::string truncationMessage;

    if (!remainder.isZero()) {
        if (result.size() + 1 > Constants::MAX_OUTPUT_LENGTH) {
            result.resize(Constants::MAX_OUTPUT_LENGTH);
            truncated = true;
            truncationMessage = "Полная запись результата слишком длинная. Показаны первые 100000 символов.";
            return ConverterResult::success(result, truncated, truncationMessage);
        }

        result += ".";
        std::string frac = formatFractional(remainder, value.denominator(), q, truncated, truncationMessage);

        if (result.size() + frac.size() > Constants::MAX_OUTPUT_LENGTH) {
            size_t canTake = Constants::MAX_OUTPUT_LENGTH - result.size();
            result += frac.substr(0, canTake);
            truncated = true;
            if (truncationMessage.empty()) {
                truncationMessage = "Полная запись результата слишком длинная. Показаны первые 100000 символов.";
            }
        } else {
            result += frac;
        }
    }

    return ConverterResult::success(result, truncated, truncationMessage);
}

std::string BaseFormatter::formatInteger(const BigInteger& n, int q) {
    if (n.isZero()) {
        return "0";
    }

    BigInteger cur = n;
    std::vector<int> digits;
    while (!cur.isZero()) {
        int digit = cur.divModSmall(q);
        digits.push_back(digit);
    }

    std::string result;
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
        result += formatDigit(digits[i]);
    }
    return result;
}

std::string BaseFormatter::formatDigit(int digit) {
    if (digit >= 0 && digit <= 9) {
        return std::string(1, static_cast<char>('0' + digit));
    }
    if (digit >= 10 && digit <= 35) {
        return std::string(1, static_cast<char>('A' + (digit - 10)));
    }
    return "[" + std::to_string(digit) + "]";
}

std::string BaseFormatter::formatFractional(const BigInteger& remainder,
                                            const BigInteger& denominator,
                                            int q, bool& truncated,
                                            std::string& truncationMessage) {
    std::map<BigInteger, size_t> seen;
    std::vector<int> digits;

    BigInteger rem = remainder;
    truncated = false;
    truncationMessage.clear();

    while (!rem.isZero()) {
        if (seen.find(rem) != seen.end()) {
            break;
        }

        if (digits.size() > Constants::MAX_OUTPUT_LENGTH) {
            truncated = true;
            truncationMessage = "Полная запись результата слишком длинная. Показаны первые 100000 символов.";
            break;
        }

        seen[rem] = digits.size();
        rem = rem * BigInteger(static_cast<unsigned long long>(q));

        BigInteger digitBig = rem / denominator;
        rem = rem % denominator;

        int digit = toSmallInt(digitBig);
        digits.push_back(digit);
    }

    std::string result;

    if (rem.isZero() || truncated) {
        for (size_t i = 0; i < digits.size(); ++i) {
            result += formatDigit(digits[i]);
            if (result.size() >= Constants::MAX_OUTPUT_LENGTH) {
                truncated = true;
                truncationMessage = "Полная запись результата слишком длинная. Показаны первые 100000 символов.";
                break;
            }
        }
        return result;
    }

    size_t start = seen[rem];
    for (size_t i = 0; i < start; ++i) {
        result += formatDigit(digits[i]);
    }
    result += "(";
    for (size_t i = start; i < digits.size(); ++i) {
        result += formatDigit(digits[i]);
    }
    result += ")";

    return result;
}
