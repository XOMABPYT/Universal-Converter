#include "BaseConverter.h"

#include "BaseFormatter.h"
#include "BaseParser.h"
#include "InputValidator.h"

ConverterResult BaseConverter::convert(const std::string& input, int p, int q) {
    ParsedNumber parsed;
    std::string error;
    size_t errorPosition = 0;

    if (!InputValidator::validateAll(input, p, q, parsed, error, errorPosition)) {
        return ConverterResult::failure(error);
    }

    BigFraction fraction = BaseParser::parse(parsed, p);
    return BaseFormatter::format(fraction, q);
}

ConverterResult BaseConverter::convert(const std::string& input,
                                       const std::string& pText,
                                       const std::string& qText) {
    int p = 0;
    int q = 0;
    std::string error;
    if (!InputValidator::validateBases(pText, qText, p, q, error)) {
        return ConverterResult::failure(error);
    }
    return convert(input, p, q);
}
