/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef FLATCFG_FLATCFG_ERROR_H
#define FLATCFG_FLATCFG_ERROR_H

#include <flatcfg/_export.h>

#include <ara/core/error_code.h>
#include <ara/core/error_domain.h>

namespace flatcfg
{

/// @brief Error codes for FlatCfg.
enum class FlatCfgErrorCode : ara::core::ErrorDomain::CodeType
{
    // old error codes
    kNotInitialized = 256,
    kGeneric = 257,
    kParameter = 258,
    kInvalidConfigPath = 259,
    kInvalidFileName = 260,
    kConfigFiles = 261,
    kMultipleProcessesInPath = 262,
    kMemoryAllocationFailed = 263,
    kMemoryAlreadyAllocated = 264,
    kInvalidSWCLName = 265,
    kFileNotFound = 266,
    kFileEmpty = 267,
    kFileAccessError = 268,
    kInvalidBinaryFormat = 269,
    kBadName = 270,
    kBadVersionMajor = 271,
    kBadVersionMinor = 272,
    kInvalidDirectory = 273,
    kUnknown = 511,

    /// new error codes
    kBadLength,
    kBadPathName,
    kBadArgument,
    kHandleClosed,
    kBadAlloc,
    kOsError,
    kBadFormat = kInvalidBinaryFormat,
    kVersionMismatch = kBadVersionMajor,
};

class FlatCfgErrorDomain final : public ara::core::ErrorDomain
{
    /// @brief Key ID for FlatCfg error domain.
    static constexpr ara::core::ErrorDomain::IdType kId { 0x0001U };

public:

    /// @brief Default constructor.
    inline constexpr FlatCfgErrorDomain() noexcept : ara::core::ErrorDomain(kId)
    {}

    /// @brief Return the name of the domain.
    inline char const* Name() const noexcept override;

    /// @brief Returns the message corresponding to a FlatCfg error code .
    inline char const* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override;

    /// @brief Throw the provided error code as an exception.
    /// @note  Does not throw an exception. Is a no-op.
    inline void ThrowAsException(ara::core::ErrorCode const& errorCode) const override;
};

namespace global
{

// coverity[autosar_cpp14_m3_4_1_violation:Intentional] Because static variables cannot be declared within constexpr functions.
static constexpr FlatCfgErrorDomain g_flatcfgErrorDomain {};

}  // namespace global

/// @brief Get a reference to a FlatCfg error domain object with static lifetime.
inline constexpr const ara::core::ErrorDomain&
GetFlatCfgDomain() noexcept
{
    return global::g_flatcfgErrorDomain;
}

/// @brief Create an error code from a FlatCfgErrorCode enum value.
inline constexpr ara::core::ErrorCode
MakeErrorCode(FlatCfgErrorCode code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return { static_cast<ara::core::ErrorDomain::CodeType>(code), GetFlatCfgDomain(), data };
}

} // namespace flatcfg

namespace flatcfg
{

const char *
FlatCfgErrorDomain::Name() const noexcept
{
    return "FlatCfg";
}

// RULECHECKER_comment(1, 2, check_max_cyclomatic_complexity, "Switch-case needs to cover all enum labels.", true);
const char *
FlatCfgErrorDomain::Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept
{
    const auto code { static_cast<FlatCfgErrorCode>(errorCode) };
    switch (code)
    {
        case FlatCfgErrorCode::kNotInitialized:
        {
            return "FlatCfg was not initialized before another function was called";
        }
        case FlatCfgErrorCode::kGeneric:
        {
            return "Generic internal error";
        }
        case FlatCfgErrorCode::kParameter:
        {
            return "Parameter error";
        }
        case FlatCfgErrorCode::kInvalidConfigPath:
        {
            return "Root path to the configuration files is invalid";
        }
        case FlatCfgErrorCode::kInvalidFileName:
        {
            return "Found filename that is not conform to the rules";
        }
        case FlatCfgErrorCode::kConfigFiles:
        {
            return "Handling the config files resulted in an error";
        }
        case FlatCfgErrorCode::kMultipleProcessesInPath:
        {
            return "Configuration folder contains configurations for more than one process";
        }
        case FlatCfgErrorCode::kMemoryAllocationFailed:
        {
            return "Failed to allocate memory";
        }
        case FlatCfgErrorCode::kMemoryAlreadyAllocated:
        {
            return "Memory is already allocated";
        }
        case FlatCfgErrorCode::kInvalidSWCLName:
        {
            return "Invalid SWCluster name";
        }
        case FlatCfgErrorCode::kFileNotFound:
        {
            return "File not found";
        }
        case FlatCfgErrorCode::kFileEmpty:
        {
            return "File is empty";
        }
        case FlatCfgErrorCode::kFileAccessError:
        {
            return "File access error";
        }
        case FlatCfgErrorCode::kInvalidBinaryFormat:
        {
            return "Invalid binary format";
        }
        case FlatCfgErrorCode::kBadName:
        {
            return "Unexpected function cluster name";
        }
        case FlatCfgErrorCode::kBadVersionMajor:
        {
            return "Unexpected major version";
        }
        case FlatCfgErrorCode::kBadVersionMinor:
        {
            return "Unexpected minor version";
        }
        case flatcfg::FlatCfgErrorCode::kInvalidDirectory:
        {
            return "Invalid directory";
        }
        case flatcfg::FlatCfgErrorCode::kBadLength:
        {
            return "The size of a buffer was too small to complete the operation";
        }
        case flatcfg::FlatCfgErrorCode::kBadPathName:
        {
            return "The path (or a component of the path) is empty, contains a"
                   " null byte, or is not null-terminated when it is required"
                   " to be";
        }
        case flatcfg::FlatCfgErrorCode::kBadArgument:
        {
            return "The value of a function argument did not meet the expected"
                   " pre-conditions";
        }
        case flatcfg::FlatCfgErrorCode::kHandleClosed:
        {
            return "Attempted to call a function on a closed file or directory"
                   " handle";
        }
        case flatcfg::FlatCfgErrorCode::kBadAlloc:
        {
            return "Failed to allocate memory";
        }
        case flatcfg::FlatCfgErrorCode::kOsError:
        {
            return "Calling an OS function resulted in an error that was not EINTR";
        }
        case FlatCfgErrorCode::kUnknown:
        default:
        {
            return "An unknown error occurred";
        }
    }
}

void
FlatCfgErrorDomain::ThrowAsException(const ara::core::ErrorCode& errorCode) const
{
    static_cast<void>(errorCode);
}

}  // namespace flatcfg

#endif  // FLATCFG_FLATCFG_ERROR_H
