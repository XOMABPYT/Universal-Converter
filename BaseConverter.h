#ifndef BASECONVERTER_H
#define BASECONVERTER_H

#include <string>

#include "ConverterResult.h"

class BaseConverter {
public:
    static ConverterResult convert(const std::string& input, int p, int q);

    static ConverterResult convert(const std::string& input,
                                    const std::string& pText,
                                    const std::string& qText);
};

#endif
