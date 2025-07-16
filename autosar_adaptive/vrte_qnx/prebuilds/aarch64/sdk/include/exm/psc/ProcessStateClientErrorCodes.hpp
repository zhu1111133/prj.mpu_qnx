//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      ProcessStateClientErrorCodes.hpp
/// @brief     Enum class used by the EXM-PHM API interface
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Salvador Ruiz Cabrera
//====================================================================================

#ifndef _PROCESS_STATE_CLIENT_ERROR_CODES_HPP_INCLUDED
#define _PROCESS_STATE_CLIENT_ERROR_CODES_HPP_INCLUDED
#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

namespace exm
{
namespace psc
{

/// @brief Defines an enumeration class for the Process State Client error codes.
/// @traceid{SWS_EM_EXT_100150}@tracestatus{draft}
enum class ProcessStateClientErrc : ara::core::ErrorDomain::CodeType
{
    kGeneralError = 1,         /**< Some unspecified error occurred */
    kCommunicationError = 2,   /**< Communication error occurred */
    kPosixProcessOverflow = 4, /**< No more memory space for writing new PosixProcesses */
    kNoOsInteraction = 5,      /**EXM cannot use the posix APIs (e.g. spawn, fork, …), or signals (e.g. SIGKILL)*/
    kNoStateManagement = 6,    /**EXM cannot communicate with the STM daemon, the STM daemon is not running or not sending kRunning*/
    kNoExmConfiguration = 7    /**EXM cannot (re)load the EXM configuration (e.g. during an update session)*/

};

/// @brief Defines a class for exceptions to be thrown by the ProcessStateClient or ProcessDataBaseClient.
/// @traceid{SWS_EM_EXT_239952}@tracestatus{draft}
// coverity[autosar_cpp14_a12_1_6_violation] The specification for this constructor is defined in SWS.
class ExecException : public ara::core::Exception
{
public:
    /// @brief Constructs a new ExecException object containing an error code
    /// @param[in] errorCode The error code.
    /// @traceid{SWS_EM_EXT_239953}@tracestatus{draft}
    explicit ExecException(ara::core::ErrorCode errorCode) noexcept : ara::core::Exception(std::move(errorCode)) {}
};

/// @brief Defines a class representing the Process State Client error domain.
/// @traceid{SWS_EM_EXT_239954}@tracestatus{draft}
/// @domainid{0x8000'0000'0000'0202}
class ProcessStateClientErrDomain final : public ara::core::ErrorDomain
{
    /// @brief Key ID for Execution Management error domain.
    static const ErrorDomain::IdType kId{0x8000000000000202ULL};

public:
    using Errc = ProcessStateClientErrc;
    using Exception = ExecException;

    ///@brief Constructs a new ProcessStateClientErrDomain object
    /// @traceid{SWS_EM_EXT_239955}@tracestatus{draft}
    ProcessStateClientErrDomain() noexcept : ErrorDomain(kId) {}

    /// @brief Returns a string constant associated with ProcessStateClientErrDomain
    /// @traceid{SWS_EM_EXT_239956}@tracestatus{draft}
    /// @return "ProcessStateClientErrc".
    const char* Name() const noexcept override;

    /// @brief Returns the message associated with errorCode.
    /// @traceid{SWS_EM_EXT_239957}@tracestatus{draft}
    /// @param[in] errorCode The error code number.
    /// @return The message associated with the error code.
    const char* Message(CodeType errorCode) const noexcept override;

    /// @brief Creates a new instance of ExecException from errorCode and throws it as a C++ exception.
    /// @traceid{SWS_EM_EXT_239958}@tracestatus{draft}
    /// @param[in] errorCode The error to throw.
    // RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "required parameters are passed by const reference, so it's cheap to copy and doesn't impact performance", false)
    void ThrowAsException(const ara::core::ErrorCode& errorCode) const noexcept(false) override;
};

/// @brief Returns a string constant associated with ProcessStateClientErrDomain
/// @traceid{SWS_EM_EXT_239956}@tracestatus{draft}
/// @return "ProcessStateClientErrc".
inline const char* ProcessStateClientErrDomain::Name() const noexcept
{
    return "ProcessStateClientErrc";
}

/// @brief Returns the message associated with errorCode.
/// @traceid{SWS_EM_EXT_239957}@tracestatus{draft}
/// @param[in] errorCode The error code number.
/// @return The message associated with the error code.
/* RULECHECKER_comment(2, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
inline char const* ProcessStateClientErrDomain::Message(const CodeType errorCode) const noexcept
{
    exm::psc::ProcessStateClientErrc const code = static_cast<exm::psc::ProcessStateClientErrc>(errorCode);

    if (code == exm::psc::ProcessStateClientErrc::kGeneralError)
    {
        return "Some unspecified error occurred";
    }
    else if (code == exm::psc::ProcessStateClientErrc::kCommunicationError)
    {
        return "Communication error occurred";
    }
    else if (code == exm::psc::ProcessStateClientErrc::kPosixProcessOverflow)
    {
        return "No more memory space for writing new PosixProcesses";
    }
    else if (code == exm::psc::ProcessStateClientErrc::kNoOsInteraction)
    {
        return "EXM cannot use the posix APIs or signals";
    }
    else if (code == exm::psc::ProcessStateClientErrc::kNoStateManagement)
    {
        return "EXM cannot communicate with the STM daemon";
    }
    else if (code == exm::psc::ProcessStateClientErrc::kNoExmConfiguration)
    {
        return "Rollback of the EXM configuration failed!";
    }
    else
    {
        return "Unknown error code!";
    }
}

/// @brief Creates a new instance of ExecException from errorCode and throws it as a C++ exception.
/// @traceid{SWS_EM_EXT_239958}@tracestatus{draft}
/// @param[in] errorCode The error to throw.
inline void ProcessStateClientErrDomain::ThrowAsException(ara::core::ErrorCode const& errorCode) const noexcept(false)
{
    // coverity[CHECKER_FOR_THROW_OPERATOR] throw is used at the routes that cannot occur during mass production
    throw ExecException(errorCode);
}

namespace internal
{
    /* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
    // coverity[autosar_cpp14_m3_4_1_violation:FALSE] Global, as per Specification of Adaptive Platform Core
    static const ProcessStateClientErrDomain g_ProcessStateClientErrDomain;
}

/// @brief Returns a reference to the global ProcessStateClientErrDomain object.
/// @traceid{SWS_EM_EXT_239959}@tracestatus{draft}
/// @return Return a reference to the global ProcessStateClientErrDomain object.
inline const ara::core::ErrorDomain& GetProcessStateClientErrDomain() noexcept
{
    return internal::g_ProcessStateClientErrDomain;
}

/// @brief Creates an instance of ErrorCode.
/// @traceid{SWS_EM_EXT_239960}@tracestatus{draft}
/// @param[in] code Error code number.
/// @param[in] data Vendor defined data associated with the error.
/// @return An ErrorCode object.
inline ara::core::ErrorCode MakeErrorCode(ProcessStateClientErrc code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetProcessStateClientErrDomain(), data);
}

} // namespace psc
} // namespace exm

#endif
