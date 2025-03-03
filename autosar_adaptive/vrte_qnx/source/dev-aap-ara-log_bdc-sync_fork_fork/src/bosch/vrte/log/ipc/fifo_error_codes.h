//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
/// [2023-2024] by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================
//
/// @file     fifo_error_codes.h
/// @brief    Error codes for IPC
//===============================================================================

#ifndef BOSCH_VRTE_LOG_IPC_FIFO_ERROR_CODES_H_
#define BOSCH_VRTE_LOG_IPC_FIFO_ERROR_CODES_H_

#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

enum class fifo_errc : ara::core::ErrorDomain::CodeType {
    connect_ipc_failed = 1,
    register_context_failed,
    register_app_failed,
};

class FIFOException : public ara::core::Exception {
   using ara::core::Exception::Exception;
};

class FIFOErrorDomain final : public ara::core::ErrorDomain {
    constexpr static ara::core::ErrorDomain::IdType kId = static_cast<ara::core::ErrorDomain::IdType>(0x4000000709F1F0ED);

   public:
    using Errc = fifo_errc;
    using Exception = FIFOException;

    constexpr FIFOErrorDomain() noexcept : ara::core::ErrorDomain(kId) {
    }

    char const* Name() const noexcept override {
        return "FIFO";
    }

    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override {
        Errc const code = static_cast<Errc>(errorCode);
        switch (code) {
            case Errc::connect_ipc_failed:
                return "Connection to FIFO failed";
            case Errc::register_context_failed:
                return "Registering context with backend failed";
            case Errc::register_app_failed:
                return "Registering application with backend failed";
            default:
                return "Unknown FIFO error";
        }
    }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ANNOTATION The end of this function cannot not be reached by tests when Abort() is called instead of an exception.
#    pragma CTC SKIP
#endif
    void ThrowAsException(ara::core::ErrorCode const& errorCode) const noexcept(false) override {
        ara::core::ThrowOrTerminate<Exception>(errorCode);
    }
};
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ENDSKIP
#endif

namespace internal {
constexpr FIFOErrorDomain g_FIFOErrorDomain;
}

constexpr ara::core::ErrorDomain const& GetFIFOErrorDomain() noexcept {
    return internal::g_FIFOErrorDomain;
}

constexpr ara::core::ErrorCode MakeErrorCode(fifo_errc code, ara::core::ErrorDomain::SupportDataType data) noexcept {
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetFIFOErrorDomain(), data);
}

#endif // BOSCH_VRTE_LOG_IPC_FIFO_ERROR_CODES_H_
