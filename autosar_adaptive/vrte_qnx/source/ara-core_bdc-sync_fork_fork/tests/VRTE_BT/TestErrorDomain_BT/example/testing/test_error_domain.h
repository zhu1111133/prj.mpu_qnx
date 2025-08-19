//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file test_error_domain.h
/// @brief An example on how to create a subclass of ErrorDomain. This file
///        has TestErrorDomain where "TEST" is the shortname of an
///        ApApplicationErrorDomain
//==============================================================================

#ifndef EXAMPLE_TESTING_TEST_ERROR_DOMAIN_H_  // NOLINT(build/header_guard)
#define EXAMPLE_TESTING_TEST_ERROR_DOMAIN_H_

#include <cerrno>

#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

namespace example {
namespace testing {

/// @brief Specifies the types of internal erros that can occur.
enum class TestErrc : ara::core::ErrorDomain::CodeType {
    // this enumeration consists errors that can occur in any Adaptive Platform Application
    kSomeExampleError = 999  ///< this is an example error that can occur in Test Application
};

/// @brief Exception type thrown for Test Application errors.
class TestException : public ara::core::Exception {
   public:
    /// @brief Construct a new TestException from an ErrorCode.
    explicit TestException(ara::core::ErrorCode err) noexcept : Exception(err) {
    }
};

/// @brief An error domain for Test Application errors.
class TestErrorDomain final : public ara::core::ErrorDomain {
    constexpr static ara::core::ErrorDomain::IdType kId = 0x8000000000000017;  // some random value
   public:
    /// @brief Alias for the error code value enumeration
    using Errc = TestErrc;

    /// @brief Alias for the exception base class
    using Exception = TestException;

    /// @brief Default constructor
    constexpr TestErrorDomain() noexcept : ErrorDomain(kId) {
    }

    /// @brief Return the "shortname" ApApplicationErrorDomain.SN of this error domain.
    /// @returns "Test"
    char const* Name() const noexcept override {
        return "Test";
    }

    /// @brief Translate an error code value into a text message.
    /// @param errorCode  the error code value
    /// @returns the text message, never nullptr
    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override {
        Errc const code = static_cast<Errc>(errorCode);
        switch (code) {
            case Errc::kSomeExampleError:
                return "Example error";
            default:
                return "Unknown error";
        }
    }

    /// @brief Throws the exception type corresponding to the given ErrorCode.
    /// @param errorCode  the ErrorCode instance
    void ThrowAsException(const ara::core::ErrorCode& errorCode) const noexcept(false) override {
        ara::core::ThrowOrTerminate<Exception>(errorCode);
    }
};

namespace internal {
constexpr TestErrorDomain g_testErrorDomain;
}  // namespace internal

/// @brief Return a reference to the global TestErrorDomain.
/// @returns the TestErrorDomain
constexpr const ara::core::ErrorDomain& GetTestErrorDomain() noexcept {
    return internal::g_testErrorDomain;
}

/// @brief Create a new ErrorCode within TestErrorDomain.
///
/// This function is used internally by constructors of ErrorCode.
///
/// @param code  the TestErrorDomain-specific error code value
/// @param data  optional vendor-specific error data
/// @returns a new ErrorCode instance
constexpr ara::core::ErrorCode MakeErrorCode(TestErrc code, ara::core::ErrorDomain::SupportDataType data) noexcept {
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetTestErrorDomain(), data);
}

}  // namespace testing
}  // namespace example

#endif  // EXAMPLE_TESTING_TEST_ERROR_DOMAIN_H_  // NOLINT(build/header_guard)
