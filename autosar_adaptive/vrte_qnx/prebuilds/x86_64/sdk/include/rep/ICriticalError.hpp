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

/// @file        ICriticalError.hpp
/// @brief       Interface for critical error
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author

#ifndef DELIVERABLES_SRC_REP_INC_REP_ICRITICALERROR_HPP_
#define DELIVERABLES_SRC_REP_INC_REP_ICRITICALERROR_HPP_

#include "utils/IMutex.hpp"

namespace exm
{
namespace rep
{

/// @class    ICriticalError
/// @brief    interface to handle critical errors
/// @details  State transition enumeration for reporting critical platform errors detected by Execution management.
class ICriticalError
{
public:
    /// @brief different types of critical errors
    enum class CriticalError : uint8_t
    {
        GENERAL_ERROR = 0,    ///< General error
        SERVICE_ERROR = 1,    ///< Unexpected condition in the context of a service operation
        OUT_OF_RESOURCE = 2,  ///< Process has exhausted its available resource
        TIMEOUT = 3,          ///< Timeout occurred
        INVALID_ARGUMENT = 4, ///< Provided argument or input to a function is not valid
        POSIX_ERROR = 5,      ///< Critical error related to a POSIX system call
        INVALID_STATE = 6,    ///< The process is in an inconsistent, unexpected, or not allowed state
        STARTUP_ERROR = 7,    ///< An error occurred during the startup of the process
        MUTEX_ERROR = 8       ///< An error condition related to the usage of a mutex
    };

    /// @brief Mapping between the CriticalError enum and a verbal error description
    static const char* errorToString(const CriticalError errorCode)
    {

        const char* ret = "Unknown Error";

        switch (errorCode)
        {
            case CriticalError::GENERAL_ERROR:
            {
                ret = "GENERAL_ERROR";
                break;
            }
            case CriticalError::SERVICE_ERROR:
            {
                ret = "SERVICE_ERROR";
                break;
            }
            case CriticalError::OUT_OF_RESOURCE:
            {
                ret = "OUT_OF_RESOURCE";
                break;
            }
            case CriticalError::TIMEOUT:
            {
                ret = "TIMEOUT";
                break;
            }
            case CriticalError::INVALID_ARGUMENT:
            {
                ret = "INVALID_ARGUMENT";
                break;
            }
            case CriticalError::POSIX_ERROR:
            {
                ret = "POSIX_ERROR";
                break;
            }
            case CriticalError::INVALID_STATE:
            {
                ret = "INVALID_STATE";
                break;
            }
            case CriticalError::STARTUP_ERROR:
            {
                ret = "STARTUP_ERROR";
                break;
            }
            case CriticalError::MUTEX_ERROR:
            {
                ret = "MUTEX_ERROR";
                break;
            }
            default:
            {
                ret = "Unknown Error";
                break;
            }
        }
        return ret;
    };

    /// @brief report critical error
    /// @param errortype  error type to be reported
    virtual void report(const CriticalError errortype) = 0;

    /// @brief      destructor
    virtual ~ICriticalError() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.
};

/// @brief Global function to report a critical error in the system
/// @details Error hook invoked by Execution Management on detection of a critical platform error condition.
///          The error parameter indicates the error cause, e.g. out of resource.
/// @warning file descriptor lock may already be in use, hence it is to be ensured that it is not locked before locking!
extern void ErrorCritical(ICriticalError::CriticalError errortype, utils::IMutex& fdlock);

} // namespace rep
} // namespace exm

#endif
