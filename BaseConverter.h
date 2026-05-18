#ifndef BASECONVERTER_H
#define BASECONVERTER_H

#include <string>

#include "ConverterResult.h"

// Фасад: convert(input, p, q) — единая точка входа для backend(§13 ТЗ).
class BaseConverter {
public:
    // p, q — уже проверенные целые 2..500 (или строки — см. перегрузку).
    static ConverterResult convert(const std::string& input, int p, int q);

    // Удобно для UI: основания ещё строки из полей ввода.
    static ConverterResult convert(const std::string& input,
                                    const std::string& pText,
                                    const std::string& qText);
};

#endif
