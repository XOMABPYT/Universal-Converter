#include "ConverterResult.h"

ConverterResult ConverterResult::success(const std::string& output,
                                          bool truncated,
                                          const std::string& truncationMessage) {
    ConverterResult r;
    r.ok_ = true;
    r.output_ = output;
    r.truncated_ = truncated;
    r.truncationMessage_ = truncationMessage;
    return r;
}

ConverterResult ConverterResult::failure(const std::string& errorMessage) {
    ConverterResult r;
    r.ok_ = false;
    r.errorMessage_ = errorMessage;
    return r;
}
