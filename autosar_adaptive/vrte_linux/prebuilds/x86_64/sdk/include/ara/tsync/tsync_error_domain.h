// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
/// @copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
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
    // TODO: vendor ID?
    constexpr static const ara::core::ErrorDomain::IdType kId = 0xc800000000001337;

   public:
    /// @brief Alias for the error code value enumeration
    ///
    /// @traceid{SWS_CORE_00231}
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

    void ThrowAsException(ara::core::ErrorCode const& errorCode) const noexcept(false) override {
        ara::core::ThrowOrTerminate<ara::core::Exception>(errorCode);
    }
};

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
