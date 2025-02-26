//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      IOperation.hpp
/// @brief     Abstract interface of an Operation
/// @copyright Robert Bosch GmbH  2018
/// @author    Yohan Pistor

#ifndef APL_IOPERATION_HPP_INCLUDED
#define APL_IOPERATION_HPP_INCLUDED

#include "utils/AppInstStatus.hpp"
#include "utils/StdReturnType.hpp"

namespace exm
{

// Forward declarations
namespace utils
{
class ITimeoutNotificator;
class ITimeoutServer;
}

namespace rep
{
class ICriticalError;
}

class IAppInstanceLauncherNotificator;

namespace apl
{
// Forward declaration
class Notifiers;
class ApplicationInstance;

/// @brief Interface for Operation made on an ApplicationInstance.
class IOperation
{
public:
    /// @brief Type of the Operation.
    enum class Type : int8_t
    {
        NO_OPERATION = -1, ///< No operation pending.
        STARTING = 1,      ///< Starting operation.
        STOPPING = 2       ///< Stopping operation.
    };

    /// @brief Constructor
    IOperation() {}

    /// @brief Destructor
    virtual ~IOperation() {}

    // rule of five
    IOperation(const IOperation&) = delete;
    IOperation(IOperation&&) = delete;
    IOperation& operator=(const IOperation&) = delete;
    IOperation& operator=(IOperation&&) = delete;

    /// @brief Get the Operation::Type.
    /// @return Type of the operation.
    virtual IOperation::Type Get() const = 0;

    /// @brief Initializes the operation. This should be called once only for each Operation
    /// objects.
    /// @param timeoutServer Reference to an object providing utils::ITimeoutServer.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    virtual StdReturnType Initialize(utils::ITimeoutServer& timeoutServer) = 0;

    /// @brief Initiate an operation.
    /// @param op_type Type of the operation to initiate.
    /// @param notificator Where to notify when cancelled/Completed.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    virtual StdReturnType
    Initiate(const IOperation::Type op_type, IAppInstanceLauncherNotificator* const notificator)
        = 0;

    /// @brief Re-Initiate an operation with the same notificator.
    /// @param op_type Type of the operation to initiate.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    virtual StdReturnType ReInitiate(const IOperation::Type op_type) = 0;

    /// @brief Starts the timeout of an operation.
    /// @param time_ms Timeout value in ms.
    /// @param timeout_notificator Reference to a ITimeoutServer object.
    /// @param app_inst Pointer to the ApplicationInstance object for which we start the timeout.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    virtual StdReturnType StartTimeout(
        uint32_t time_ms,
        utils::ITimeoutNotificator& timeout_notificator,
        ApplicationInstance* app_inst)
        = 0;

    /// @brief Complete an operation.
    /// @param notifiers Where to store the complete notification.
    /// @param status State of the complete notification.
    /// operation was started but the timeout still not.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    virtual StdReturnType Complete(Notifiers& notifiers, AppInstStatus status) = 0;

    /// @brief Cancel an operation.
    /// @param notifiers Where to store the cancel notification.
    /// @param skipCancelTimeout Skips the cancellation of the timeout. May be needed, if the
    /// operation was started but the timeout still not.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    virtual StdReturnType Cancel(Notifiers& notifiers, bool skipCancelTimeout) = 0;

    /// @brief Registers the timeout expiration. Shall be called, when a started timeout expires.
    virtual void TimeoutExpired() = 0;

    /// @brief Sets the reporting flag to an Operation.
    virtual void SetReportingFlag(const bool isReporting_) = 0;
};

} /* namespace apl */
} /* namespace exm */

#endif
