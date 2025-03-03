// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
// @copyright (c) [2023] by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================================

#ifndef ARA_CORE_EXCEPTION_EXCEPTION_TYPES_H_
#define ARA_CORE_EXCEPTION_EXCEPTION_TYPES_H_

#include <cstring>
#include <stdexcept>
#include <ios>

#include "internal/constants.h"

namespace ara {
namespace core {

/// @brief Tag type for the correct exception constructor
class exceptiontag_t {
   public:
    class placeholder {};
    constexpr explicit exceptiontag_t(placeholder) {
    }
};

/// @brief Singleton instance of the exception tag type
constexpr exceptiontag_t exceptiontag{exceptiontag_t::placeholder()};

/// @brief Exception class which stores the message on the stack
class StaticExceptionMessage {
   public:
    explicit StaticExceptionMessage(const char* message) {
        static const char kStrTruncatedMessage[] = "... <<Message truncated, too long>>";
        std::size_t str_truncated_msg_length = strlen(kStrTruncatedMessage) + 1U;
        std::size_t max_msg_len = sizeof(buf_) - str_truncated_msg_length;

        std::size_t len{sizeof(buf_) - 1UL};
        if (strlen(message) > max_msg_len) {
            (void)std::memcpy(buf_, message, max_msg_len);
            (void)std::memcpy(buf_ + max_msg_len, kStrTruncatedMessage, str_truncated_msg_length - 1UL);
        } else {
            len = strlen(message);
            std::memcpy(buf_, message, len);
        }

        buf_[len] = '\0';
    }

    const char* msg() const noexcept {
        return buf_;
    }

   private:
    char buf_[internal::MAX_MESSAGE_SZ];
};

/// @brief Child class of std::out_of_range which stores the error message on the stack
class OutOfRange : public std::out_of_range {
   public:
    OutOfRange(exceptiontag_t, const char* message) : std::out_of_range::out_of_range(""), exception_message_(message) {
    }
    const char* what() const noexcept override {
        return exception_message_.msg();
    }

   private:
    StaticExceptionMessage exception_message_;
};

/// @brief Child class of std::invalid_argument which stores the error message on the stack
class InvalidArgument : public std::invalid_argument {
   public:
    InvalidArgument(exceptiontag_t, const char* message)
        : std::invalid_argument::invalid_argument(""), exception_message_(message) {
    }
    const char* what() const noexcept override {
        return exception_message_.msg();
    }

   private:
    StaticExceptionMessage exception_message_;
};

/// @brief Child class of std::length_error which stores the error message on the stack
class LengthError : public std::length_error {
   public:
    LengthError(exceptiontag_t, const char* message)
        : std::length_error::length_error(""), exception_message_(message) {
    }
    const char* what() const noexcept override {
        return exception_message_.msg();
    }

   private:
    StaticExceptionMessage exception_message_;
};

/// @brief Child class of std::runtime_error which stores the error message on the stack
class RuntimeError : public std::runtime_error {
   public:
    RuntimeError(exceptiontag_t, const char* message)
        : std::runtime_error::runtime_error(""), exception_message_(message) {
    }
    const char* what() const noexcept override {
        return exception_message_.msg();
    }

   private:
    StaticExceptionMessage exception_message_;
};

/// @brief Child class of std::range_error which stores the error message on the stack
class RangeError : public std::range_error {
   public:
    RangeError(exceptiontag_t, const char* message) : std::range_error::range_error(""), exception_message_(message) {
    }
    const char* what() const noexcept override {
        return exception_message_.msg();
    }

   private:
    StaticExceptionMessage exception_message_;
};

/// @brief Child class of std::overflow_error which stores the error message on the stack
class OverflowError : public std::overflow_error {
   public:
    OverflowError(exceptiontag_t, const char* message)
        : std::overflow_error::overflow_error(""), exception_message_(message) {
    }
    const char* what() const noexcept override {
        return exception_message_.msg();
    }

   private:
    StaticExceptionMessage exception_message_;
};

/// @brief Child class of std::ios_base::failure which stores the error message on the stack
class IOSBaseFailure : public std::ios_base::failure {
   public:
    IOSBaseFailure(exceptiontag_t, const char* message)
        : std::ios_base::failure::failure(""), exception_message_(message) {
    }
    const char* what() const noexcept override {
        return exception_message_.msg();
    }

   private:
    StaticExceptionMessage exception_message_;
};

}  // namespace core

}  // namespace ara
#endif  // ARA_CORE_EXCEPTION_EXCEPTION_TYPES_H_
