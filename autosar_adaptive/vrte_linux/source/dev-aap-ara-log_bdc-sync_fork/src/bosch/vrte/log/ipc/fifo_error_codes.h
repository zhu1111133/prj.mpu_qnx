//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
/// © 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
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

#include "ara/core/core_error_domain.h"
#include "core/internal/ExcludeCoverageAdapter.h"

enum class fifo_errc : ara::core::ErrorDomain::CodeType {
    connect_ipc_failed = 1,
    register_context_failed,
    register_app_failed,
};

class FIFOException : public ara::core::Exception {
   public:
    explicit FIFOException(ara::core::ErrorCode err) noexcept : ara::core::Exception(std::move(err)) {
    }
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

    void ThrowAsException(ara::core::ErrorCode const& errorCode) const noexcept(false) override {
        ara::core::ThrowOrTerminate<Exception>(errorCode);
        EXCLUDE_COVERAGE_START("This function will always throw. This is a hack to make CTC work correctly and reach 100% code coverage.")
        return (void) 0;
        EXCLUDE_COVERAGE_END
    }
};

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
