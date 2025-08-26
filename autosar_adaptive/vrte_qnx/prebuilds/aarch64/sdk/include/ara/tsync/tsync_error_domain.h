// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
// (c) [2022-2024] by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================

#ifndef ARA_TSYNC_ERROR_DOMAIN_H
#define ARA_TSYNC_ERROR_DOMAIN_H

#include <ara/core/error_code.h>
#include <ara/core/error_domain.h>
#include <ara/core/exception.h>

namespace ara {
namespace tsync {

/// @brief The TsyncErrc enumeration defines the error codes for the TsyncErrorDomain.
enum class TsyncErrc : ara::core::ErrorDomain::CodeType {
    kDaemonConnectionLost = 1,  ///< Action cannot be performed because the connection to the daemon has been lost.
    kTimeCannotSet = 2,         ///< See kDaemonConnectionLost (?)
    kLimitsExceeded = 3         ///< A value has been set outside the valid limits
};

class TsyncErrorDomain final : public ara::core::ErrorDomain {
    /// @brief Key ID for Time Synchronization error domain.
    ///
    /// @traceid{SWS_TS_00904}
    constexpr static ara::core::ErrorDomain::IdType kId{0x8000000000000901ULL};

   public:
    /// @brief Alias for the error code value enumeration
    ///
    /// @traceid{SWS_CORE_00231}
    // coverity[autosar_cpp14_m3_4_1_violation] Public, as per Specification of Adaptive Platform Core
    using Errc = TsyncErrc;

    /// @brief Default constructor
    constexpr TsyncErrorDomain() noexcept : ara::core::ErrorDomain(kId) {
    }

    /// @brief Return the "shortname" of this error domain.
    /// @returns "tsync"
    char const* Name() const noexcept override {
        return "tsync";
    }

    /// @brief Translate an error code value into a text message.
    /// @param errorCode  the error code value
    /// @returns the text message, never nullptr
    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override {
        Errc const code = static_cast<Errc>(errorCode);
        switch (code) {
            case Errc::kDaemonConnectionLost:
                return "Daemon connection lost";
            case Errc::kTimeCannotSet:
                return "Time cannot be set";
            case Errc::kLimitsExceeded:
                return "value out of bounds";
            default:
                return "unknown tsync error";
        }
    }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ANNOTATION The end of this function cannot not be reached by tests when Abort() is called instead of an exception.
#    pragma CTC SKIP
#endif
    void ThrowAsException(ara::core::ErrorCode const& errorCode) const noexcept(false) override {
        ara::core::ThrowOrTerminate<ara::core::Exception>(errorCode);
    }
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ENDSKIP
#endif

};

// coverity[autosar_cpp14_m3_4_1_violation] Global, as per Specification of Adaptive Platform Core
namespace internal {
constexpr TsyncErrorDomain g_tsyncErrorDomain;
}

constexpr ara::core::ErrorDomain const& GetTsyncDomain() noexcept {
    return internal::g_tsyncErrorDomain;
}

constexpr ara::core::ErrorCode MakeErrorCode(TsyncErrc code, ara::core::ErrorDomain::SupportDataType data) noexcept {
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetTsyncDomain(), data);
}

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_ERROR_DOMAIN_H
