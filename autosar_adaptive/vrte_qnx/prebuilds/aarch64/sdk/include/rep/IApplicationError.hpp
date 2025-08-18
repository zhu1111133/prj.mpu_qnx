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

/// @file        IApplicationError.hpp
/// @brief       Interface for application error
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author

#ifndef DELIVERABLES_SRC_REP_INC_REP_IAPPLICATIONERROR_HPP_
#define DELIVERABLES_SRC_REP_INC_REP_IAPPLICATIONERROR_HPP_

#include "utils/AppInstId.hpp"
#include "utils/IMutex.hpp"

namespace exm
{
namespace rep
{

/// @brief Interface to handle application errors
class IApplicationError
{
public:
    /// @brief different types of application errors
    /// @details State transition enumeration for reporting application errors detected by Execution management.
    enum class ApplicationError : uint8_t
    {
        GENERAL_ERROR = 0,       ///< General error
        ENTER_TIMEOUT,           ///< An application didn't start within the given timeout
        EXIT_TIMEOUT,            ///< An application didn't Stop within the given timeout
        UNEXPECTED_TERMINATION,  ///< An application terminated unexpectedly, e.g. because a self-terminating application was not marked as
                                 ///< such.
        CHANGE_TO_RUNNING_ERROR, ///< An application didn't change to running state correctly
        CHANGE_TO_TERMINATING_ERROR, ///< An application didn't change to terminating state correctly
        TERMINATE_TIMEOUT_ERROR,     ///< An application didn't terminate due to a timeout handling error
        TERMINATE_ERROR,             ///< An application didn't terminate
        FATAL_ERROR                  ///< A fatal error occured during an operation on this application
    };

    /// @brief Mapping between the ApplicationError enum and a verbal error description
    static const char* errorToString(const ApplicationError errorCode)
    {

        const char* ret = "Unknown Error";
        switch (errorCode)
        {
            case ApplicationError::GENERAL_ERROR:
            {
                ret = "GENERAL_ERROR";
                break;
            }
            case ApplicationError::ENTER_TIMEOUT:
            {
                ret = "ENTER_TIMEOUT";
                break;
            }
            case ApplicationError::EXIT_TIMEOUT:
            {
                ret = "EXIT_TIMEOUT";
                break;
            }
            case ApplicationError::UNEXPECTED_TERMINATION:
            {
                ret = "UNEXPECTED_TERMINATION";
                break;
            }
            case ApplicationError::CHANGE_TO_RUNNING_ERROR:
            {
                ret = "CHANGE_TO_RUNNING_ERROR";
                break;
            }
            case ApplicationError::CHANGE_TO_TERMINATING_ERROR:
            {
                ret = "CHANGE_TO_TERMINATING_ERROR";
                break;
            }
            case ApplicationError::TERMINATE_TIMEOUT_ERROR:
            {
                ret = "TERMINATE_TIMEOUT_ERROR";
                break;
            }
            case ApplicationError::TERMINATE_ERROR:
            {
                ret = "TERMINATE_ERROR";
                break;
            }
            case ApplicationError::FATAL_ERROR:
            {
                ret = "FATAL_ERROR";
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

    /// @brief Destructor
    virtual ~IApplicationError() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    /// @brief Report application error
    /// @param errortype Type of the error
    /// @param appid Application that generated the error
    /// @param errordata Debug data
    virtual void report(ApplicationError errortype, AppInstId appid, const void* const errordata) = 0;
};

/// @brief Global function to report an application error in the system
/// @details Error hook invoked by Execution Management on detection of an error condition.
/// @param errortype The errorType parameter indicates the error cause, e.g. unexpected termination.
/// @param appid The AppId indicates the Adaptive Application at fault.
/// @param errordata The ErrorData parameter is reserved for future use.
/// @warning file descriptor lock may already be in use, hence it is to be ensured that it is not locked before locking!
extern void ErrorApp(IApplicationError::ApplicationError errortype, AppInstId appid, const void* const errordata, utils::IMutex& fdlock);

} // namespace rep
} // namespace exm

#endif
