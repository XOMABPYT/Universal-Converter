#ifndef CONVERTERRESULT_H
#define CONVERTERRESULT_H

#include <string>

struct ConverterResult {
    bool ok_ = false;

    std::string output_;

    std::string errorMessage_;

    bool truncated_ = false;
    std::string truncationMessage_;

    static ConverterResult success(const std::string& output,
                                    bool truncated = false,
                                    const std::string& truncationMessage = "");

    static ConverterResult failure(const std::string& errorMessage);
};

#endif
