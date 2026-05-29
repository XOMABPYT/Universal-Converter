#ifndef DIGITTOKENIZER_H
#define DIGITTOKENIZER_H

#include <string>
#include <vector>

struct DigitValue {
    int value_ = 0;

    DigitValue (int value) : value_(value) {}
};

struct ParsedNumber {
    std::vector<DigitValue> integerPart_;
    std::vector<DigitValue> fractionalPart_;
    std::vector<DigitValue> periodPart_;
};

class DigitTokenizer {
public:
    static bool tokenize(const std::string& input,
                          ParsedNumber& out,
                          std::string& errorMessage,
                          size_t& errorPosition);

private:
    static bool readBracketDigit(const std::string& input, size_t& pos, int& value,
                                  std::string& errorMessage, size_t& errorPosition);

    static bool readPlainDigit(const std::string& input, size_t& pos, int& value,
                                      std::string& errorMessage, size_t& errorPosition);
};

#endif
