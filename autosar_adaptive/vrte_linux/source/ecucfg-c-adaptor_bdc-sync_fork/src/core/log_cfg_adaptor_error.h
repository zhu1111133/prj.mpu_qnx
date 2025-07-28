//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file log_cfg_adaptor_error.h
/// @brief Error handling for LogCfgAdaptor
//==============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_CFG_ADAPTOR_ERROR_FLATCFG_H_
#define BOSCH_VRTE_LOG_CORE_LOG_CFG_ADAPTOR_ERROR_FLATCFG_H_

#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

namespace bosch {
namespace vrte {
namespace log {
namespace core {

/// @brief Specifies the types of internal erros that can occur.
enum class log_cfg_adaptor_errc : ara::core::ErrorDomain::CodeType {
    // this enumeration consists errors that can occur in LogCfgAdaptor
    kOk,                     /// Method completed successfully
    kInvalidParam,           /// An invalid parameter was passed to a method
    kDefaultValue,           /// Config could not be loaded, defaults are being returned
    kInitializationError,    /// Config initialization with flatcfg ran into an error
    kLoadConfigError,        /// Config load with flatcfg ran into an error
    kMemoryAllocationFailed  /// Memory Allocation Failed
};

/// @brief Exception type thrown for LogCfgAdaptor errors.
class LogCfgAdaptorException : public ara::core::Exception {
   public:
    /// @brief Construct a new LogCfgAdaptorException from an ErrorCode.
    explicit LogCfgAdaptorException(ara::core::ErrorCode err) noexcept : Exception(err) {
    }
};

/// @brief An error domain for LogCfgAdaptor errors.
class LogCfgAdaptorErrorDomain final : public ara::core::ErrorDomain {
    // TODO: this value should not have a conflict with the Vendor-defined ErrorDomain range
    constexpr static ara::core::ErrorDomain::IdType kId = 0x8000000000000017;

   public:
    /// @brief Alias for the error code value enumeration
    using Errc = log_cfg_adaptor_errc;

    /// @brief Alias for the exception base class
    using Exception = LogCfgAdaptorException;

    /// @brief Default constructor
    constexpr LogCfgAdaptorErrorDomain() noexcept : ErrorDomain(kId) {
    }

    /// @brief Return the "shortname" ApApplicationErrorDomain.SN of this error domain.
    /// @returns "LogCfgAdaptor"
    char const* Name() const noexcept override {
        return "LogCfgAdaptor";
    }

    /// @brief Translate an error code value into a text message.
    /// @param errorCode  the error code value
    /// @returns the text message, never nullptr
    char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override {
        Errc const code = static_cast<Errc>(errorCode);
        
        const char* error_msg = "";
        switch (code) {
            case Errc::kOk:
                error_msg = "method completed successfully";
                break;
            case Errc::kInvalidParam:
                error_msg = "an invalid parameter was passed to a method";
                break;
            case Errc::kDefaultValue:
                error_msg = "config could not be loaded, defaults are being returned";
                break;
            case Errc::kInitializationError:
                error_msg = "config initialization with flatcfg ran into an error";
                break;
            case Errc::kLoadConfigError:
                error_msg = "config load with flatcfg ran into an error";
                break;
            case Errc::kMemoryAllocationFailed:
                error_msg = "failed to allocate memory";
                break;
            default:
                error_msg = "unknown log_cfg_adaptor error";
                break;
        }
        return error_msg;
    }

    /// @brief Throws the exception type corresponding to the given ErrorCode.
    /// @param errorCode  the ErrorCode instance
    void ThrowAsException(const ara::core::ErrorCode& errorCode) const noexcept(false) override {
        ara::core::ThrowOrTerminate<Exception>(errorCode);
    }
};

namespace internal {
constexpr LogCfgAdaptorErrorDomain g_logcfgadaptorerrordomain;
}  // namespace internal

/// @brief Return a reference to the global LogCfgAdaptorErrorDomain.
/// @returns the LogCfgAdaptorErrorDomain
constexpr const ara::core::ErrorDomain& GetLogCfgAdaptorErrorDomain() noexcept {
    return internal::g_logcfgadaptorerrordomain;
}

/// @brief Create a new ErrorCode within LogCfgAdaptorErrorDomain.
///
/// This function is used internally by constructors of ErrorCode.
///
/// @param code  the LogCfgAdaptorErrorDomain-specific error code value
/// @param data  optional vendor-specific error data
/// @returns a new ErrorCode instance
constexpr ara::core::ErrorCode MakeErrorCode(log_cfg_adaptor_errc code,
                                             ara::core::ErrorDomain::SupportDataType data) noexcept {
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetLogCfgAdaptorErrorDomain(),
                                data);
}

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_CFG_ADAPTOR_ERROR_FLATCFG_H_
