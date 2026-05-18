#include "BaseConverter.h"

#include "BaseFormatter.h"
#include "BaseParser.h"
#include "InputValidator.h"

// =============================================================================
// BaseConverter — ТВОЯ ЗАДАЧА: связать все части (§13 ТЗ)
// =============================================================================
//
// convert(input, pText, qText):
// 1. InputValidator::validateBases -> p, q
// 2. convert(input, p, q)
//
// convert(input, p, q):
// 1. InputValidator::validateAll -> ParsedNumber
// 2. frac = BaseParser::parse(parsed, p)
// 3. return BaseFormatter::format(frac, q)
//
// При любой ошибке ввода — ConverterResult::failure(...), без вычислений.

ConverterResult BaseConverter::convert(const std::string& input, int p, int q) {
    (void) input;
    (void) p;
    (void) q;
    return ConverterResult::failure("BaseConverter::convert: не реализовано");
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
