//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
/// \copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================

#ifndef ARA_PHM_PHM_ERROR_DOMAIN_H_
#define ARA_PHM_PHM_ERROR_DOMAIN_H_

#include <ara/core/core_error_domain.h>
#include <ara/core/error_code.h>
#include <ara/core/error_domain.h>

namespace ara
{
namespace phm
{

/// @brief Enumeration class for the Platform Health Management error codes
/// @par **Uptrace** [SWS_PHM_01240]
enum class PhmErrc : ara::core::ErrorDomain::CodeType
{
    /// @brief Service not available. This could be due to communication error (e.g, communication with Phm daemon is
    /// broken)
    kServiceNotAvailable = 1,
    /// @brief Service could not be offered due to failure of communication with Phm daemon.
    kOfferFailed = 2
};

/// @brief Phm specific exception type
// coverity[autosar_cpp14_a12_1_6_violation] Constructor syntax is defined by AUTOSAR requirements
class PhmException : public ara::core::Exception
{
public:
    /// @brief Default Constructor
    /// @details Construct a new PlatformHealthManagement exception object containing an error code.
    /// @param[in] errorCode Phm error code that defines the error
    // coverity[autosar_cpp14_a12_1_6_violation] Constructor syntax is defined by AUTOSAR requirements
    explicit PhmException(ara::core::ErrorCode errorCode) noexcept : ara::core::Exception(errorCode)
    {
    }
};

/// @brief The error handling of API functions requires an *ara::core::ErrorDomain* subtype,
/// which can be used to check the error contained in an ara::core::Result type
class PhmErrorDomain final : public ara::core::ErrorDomain
{
    constexpr static ErrorDomain::IdType kId{0x8000000000000602};

public:
    /// @brief Alias for the phm error code value enumeration
    using Errc = PhmErrc;
    /// @brief Alias for the phm exception type
    using Exception = PhmException;

    /// @brief Constructor for PhmErrorDomain
    constexpr PhmErrorDomain() noexcept : ara::core::ErrorDomain(kId)
    {
    }

    /// @brief Returns the name of the phm error domain
    /// @return Phm error domain name
    const char* Name() const noexcept override
    {
        static constexpr char shortName[]{"Phm"};
        return shortName;
    }

    /// @brief Returns the message associated with the phm error code
    /// @param[in] errorCode The Phm error code
    /// @return Message associated with the error code
    const char* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        if (errorCode == static_cast<core::ErrorDomain::CodeType>(ara::phm::PhmErrc::kOfferFailed))
        {
            return "Service could not be offered due to failure of communication with Phm daemon.";
        }

        if (errorCode == static_cast<core::ErrorDomain::CodeType>(ara::phm::PhmErrc::kServiceNotAvailable))
        {
            return "Service not available. This could be due to communication error (e.g, communication with Phm "
                   "daemon is broken)";
        }

        return "Unknown error.";
    }

#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ANNOTATION Cannot cover beyond below function, \
        as the function throws an exception or terminates the process by design
#    pragma CTC SKIP
#endif
    /// @brief Throws the phm exception associated with the error code
    /// @param[in] errorCode Phm Error Code
    void ThrowAsException(const ara::core::ErrorCode& errorCode) const noexcept(false) override
    {
        ara::core::ThrowOrTerminate<Exception>(errorCode);
    }
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#    pragma CTC ENDSKIP
#endif
};

namespace internal
{
/// @brief Global PhmErrorDomain object
/// @details Access via GetPhmDomain() function
constexpr PhmErrorDomain g_phmErrorDomain{};
}  // namespace internal

/// @brief  Returns the global PhmErrorDomain object
/// @return Global PhmErrorDomain
constexpr const ara::core::ErrorDomain& GetPhmDomain() noexcept
{
    return internal::g_phmErrorDomain;
}

/// @brief Create a new ErrorCode within PHM error domain using a vendor specific SupportDataType.
///
/// This function is used internally by constructors of ErrorCode.
///
/// @param code  PHM domain error code value
/// @param data  optional vendor-specific error data
/// @returns a new ErrorCode instance
constexpr ara::core::ErrorCode MakeErrorCode(PhmErrc code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), ara::phm::GetPhmDomain(), data);
}

}  // namespace phm
}  // namespace ara

#endif
