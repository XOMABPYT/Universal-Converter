#ifndef CONVERTERRESULT_H
#define CONVERTERRESULT_H

#include <string>

// Результат одного вызова конвертера (для backend и для UI).
struct ConverterResult {
    bool ok_ = false;

  // Успешный перевод (система q).
    std::string output_;

  // Сообщение об ошибке ввода (если ok_ == false).
    std::string errorMessage_;

  // true, если дробная часть обрезана по MAX_OUTPUT_LENGTH(§5 ТЗ).
    bool truncated_ = false;
    std::string truncationMessage_;

    static ConverterResult success(const std::string& output,
                                    bool truncated = false,
                                    const std::string& truncationMessage = "");

    static ConverterResult failure(const std::string& errorMessage);
};

#endif
