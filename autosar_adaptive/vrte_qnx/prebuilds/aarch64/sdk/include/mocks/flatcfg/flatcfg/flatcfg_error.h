/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef FLATCFG_FLATCFG_ERROR_H
#define FLATCFG_FLATCFG_ERROR_H

#include <flatcfg/_export.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#include <ara/core/error_code.h>
#include <ara/core/error_domain.h>
#pragma GCC diagnostic pop

namespace flatcfg {

/// @brief Error codes for FlatCfg.
enum class FlatCfgErrorCode : ara::core::ErrorDomain::CodeType
{
    // old error codes
    kNotInitialized          = 256,
    kGeneric                 = 257,
    kParameter               = 258,
    kInvalidConfigPath       = 259,
    kInvalidFileName         = 260,
    kConfigFiles             = 261,
    kMultipleProcessesInPath = 262,
    kMemoryAllocationFailed  = 263,
    kMemoryAlreadyAllocated  = 264,
    kInvalidSWCLName         = 265,
    kFileNotFound            = 266,
    kFileEmpty               = 267,
    kFileAccessError         = 268,
    kInvalidBinaryFormat     = 269,
    kBadName                 = 270,
    kBadVersionMajor         = 271,
    kBadVersionMinor         = 272,
    kInvalidDirectory        = 273,
    kUnknown                 = 511,

    /// new error codes
    kBadLength,
    kBadPathName,
    kBadArgument,
    kHandleClosed,
    kBadAlloc,
    kOsError,
    kBadFormat       = kInvalidBinaryFormat,
    kVersionMismatch = kBadVersionMajor,
};

class VRTE_FLATCFG_EXPORT FlatCfgErrorDomain final
    : public ara::core::ErrorDomain
{
    /// @brief Key ID for FlatCfg error domain.
    static constexpr ara::core::ErrorDomain::IdType kId{0x0001U};

public:
    /// @brief Default constructor.
    constexpr FlatCfgErrorDomain() noexcept : ara::core::ErrorDomain(kId) {}

    /// @brief Return the name of the domain.
    char const* Name() const noexcept override { return "FlatCfg"; };

    /// @brief Returns the message corresponding to a FlatCfg error code .
    char const* Message(
        ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        static_cast<void>(errorCode);
        return "Error";
    }

    /// @brief Throw the provided error code as an exception.
    /// @note  Does not throw an exception. Is a no-op.
    void ThrowAsException(ara::core::ErrorCode const& errorCode) const override
    {
        static_cast<void>(errorCode);
    }
};

namespace global {

// coverity[autosar_cpp14_m3_4_1_violation:Intentional] Because static variables cannot be declared within constexpr functions.
static constexpr FlatCfgErrorDomain g_flatcfgErrorDomain{};

}  // namespace global

/// @brief Get a reference to a FlatCfg error domain object with static lifetime.
inline constexpr const ara::core::ErrorDomain& GetFlatCfgDomain() noexcept
{
    return global::g_flatcfgErrorDomain;
}

/// @brief Create an error code from a FlatCfgErrorCode enum value.
inline constexpr ara::core::ErrorCode MakeErrorCode(
    FlatCfgErrorCode code,
    ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return {static_cast<ara::core::ErrorDomain::CodeType>(code),
            GetFlatCfgDomain(), data};
}

}  // namespace flatcfg

#endif  // FLATCFG_FLATCFG_ERROR_H
