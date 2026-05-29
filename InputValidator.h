#ifndef INPUTVALIDATOR_H
#define INPUTVALIDATOR_H

#include <string>

#include "DigitTokenizer.h"

class InputValidator {
public:
    static bool validateBases(const std::string& pText, const std::string& qText,
                               int& p, int& q,
                               std::string& errorMessage);

    static bool validateAll(const std::string& input, int p, int q,
                            ParsedNumber& parsed,
                            std::string& errorMessage,
                            size_t& errorPosition);
};

#endif
