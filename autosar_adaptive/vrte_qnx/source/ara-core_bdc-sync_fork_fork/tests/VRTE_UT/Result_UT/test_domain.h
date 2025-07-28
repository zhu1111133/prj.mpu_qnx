//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#ifndef ARA_CORE_TEST_DOMAIN_H_  // NOLINT (build/header_guard)
#define ARA_CORE_TEST_DOMAIN_H_

#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

namespace ara {

namespace core {

namespace testing {

enum class TestErrc : ara::core::ErrorDomain::CodeType {
    some_error = 1,
    another_error,
};

struct TestException : public ara::core::Exception {
    explicit TestException(ara::core::ErrorCode err) noexcept : Exception(err) {
    }
};

class TestErrorDomain final : public ara::core::ErrorDomain {
   public:
    using Errc = TestErrc;
    using Exception = TestException;

    constexpr TestErrorDomain() noexcept : ErrorDomain(1234) {
    }

    char const* Name() const noexcept override {
        return "dummy";
    }

    char const* Message(ErrorDomain::CodeType errorCode) const noexcept override {
        static_cast<void>(errorCode);
        return "dummy";
    }

    void ThrowAsException(ara::core::ErrorCode const& errorCode) const noexcept(false) override {
        ara::core::ThrowOrTerminate<Exception>(errorCode);
    }
};

constexpr TestErrorDomain g_testErrorDomain;

inline constexpr ara::core::ErrorDomain const& GetTestErrorDomain() noexcept {
    return g_testErrorDomain;
}

inline constexpr ara::core::ErrorCode MakeErrorCode(TestErrc code,
                                                    ara::core::ErrorDomain::SupportDataType data) noexcept {
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetTestErrorDomain(), data);
}

bool operator==(const TestErrc& lhs, const TestErrc rhs) {
    return static_cast<ara::core::ErrorDomain::CodeType>(lhs) == static_cast<ara::core::ErrorDomain::CodeType>(rhs);
}

bool operator==(const ara::core::ErrorDomain::CodeType& lhs, const TestErrc rhs) {
    return lhs == static_cast<ara::core::ErrorDomain::CodeType>(rhs);
}

bool operator==(const TestErrc& lhs, const ara::core::ErrorDomain::CodeType rhs) {
   // return lhs == static_cast<ara::core::ErrorDomain::CodeType>(rhs);
      return static_cast<ara::core::ErrorDomain::CodeType>(lhs) == rhs;
}

bool operator!=(const TestErrc& lhs, const TestErrc rhs) {
    return static_cast<ara::core::ErrorDomain::CodeType>(lhs) != static_cast<ara::core::ErrorDomain::CodeType>(rhs);
}

bool operator!=(const ara::core::ErrorDomain::CodeType& lhs, const TestErrc rhs) {
    return lhs != static_cast<ara::core::ErrorDomain::CodeType>(rhs);
}

bool operator!=(const TestErrc& lhs, const ara::core::ErrorDomain::CodeType rhs) {
   // return lhs != static_cast<ara::core::ErrorDomain::CodeType>(rhs);
      return static_cast<ara::core::ErrorDomain::CodeType>(lhs) != rhs;
}

#endif  // ARA_CORE_TEST_DOMAIN_H_  // NOLINT (build/header_guard)

}  // namesoace testing
}  // namespace core
}  // namespace ara
