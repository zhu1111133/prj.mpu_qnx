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

#ifndef ERRORCODES_H_
#define ERRORCODES_H_

#include "ara/core/core_error_domain.h"

namespace ara {
namespace core {

enum class result_errc : ara::core::ErrorDomain::CodeType {
    is_not_even = 101,
    demonstration = 102,
};

class ResultException : public ara::core::Exception {
   public:
    explicit ResultException(ara::core::ErrorCode err) noexcept : ara::core::Exception(std::move(err)) {
    }
};

class ResultErrorDomain final : public ara::core::ErrorDomain {
    constexpr static ara::core::ErrorDomain::IdType kId = 0x8000000000000042;

   public:
    using Errc = result_errc;
    using Exception = ResultException;

    constexpr ResultErrorDomain() noexcept : ara::core::ErrorDomain(kId) {
    }

    char const* Name() const noexcept override {
        return "Result";
    }

    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override {
        Errc const code = static_cast<Errc>(errorCode);
        char const* error_message = nullptr;
        switch (code) {
            case Errc::is_not_even:
                error_message = "number is not even";
                break;
            case Errc::demonstration:
                error_message = "this is a demo error";
                break;
            default:
                error_message = "unknown result error";
                break;
        }
        return error_message;
    }

    void ThrowAsException(ara::core::ErrorCode const& errorCode) const noexcept(false) override {
        ara::core::ThrowOrTerminate<ara::core::Exception>(errorCode);
    }
};

namespace internal {
constexpr ResultErrorDomain g_resultErrorDomain;
}

constexpr ara::core::ErrorDomain const& GetResultErrorDomain() noexcept {
    return internal::g_resultErrorDomain;
}

constexpr ara::core::ErrorCode MakeErrorCode(result_errc code, ara::core::ErrorDomain::SupportDataType data) noexcept {
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetResultErrorDomain(), data);
}
 
#endif

}  // namespace core
}  // namespace ara
