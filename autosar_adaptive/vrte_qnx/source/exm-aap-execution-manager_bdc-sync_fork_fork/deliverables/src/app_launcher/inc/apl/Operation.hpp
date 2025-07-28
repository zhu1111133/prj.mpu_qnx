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

/// @file      Operation.hpp
/// @brief     Type Definition of Operation class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#ifndef _OPERATION_HPP_INCLUDED
#define _OPERATION_HPP_INCLUDED

#include "apl/IOperation.hpp"
#include "apl/Timeout.hpp"
#include "utils/AppContainer.hpp"
#include "utils/Time.hpp"

namespace exm
{

// Forward declarations
namespace utils
{
class ITimeout;
}

namespace apl
{

/// @brief Operation made on an ApplicationInstance.
 /* RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "WI 48449 - The class from which it is inherited is not recognized as an interface class.", false) */
class Operation : public IOperation, public utils::AppContainerElement
{
public:
    /// @brief Constructor
    Operation();

    /// @brief Destructor
    ~Operation() override = default;

    /// @brief prevent copy construction
    /// param[in] other Object reference
    Operation(const Operation& other) = delete;

    /// @brief prevent copy assignment
    Operation& operator=(const Operation& other) = delete;

    // rule of five
    Operation(Operation&&) = delete;
    Operation& operator=(Operation&&) = delete;

    /// @brief Get the Operation::Type.
    /// @return Type of the operation.
    IOperation::Type Get() const override;

    /// @brief Initializes the operation. This should be called once only for each Operation
    /// objects.
    /// @param timeoutServer Reference to an object providing utils::ITimeoutServer.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    StdReturnType Initialize(utils::ITimeoutServer& timeoutServer) override;

    /// @brief Initiate an operation.
    /// @param op_type Type of the operation to initiate.
    /// @param notificator Where to notify when cancelled/Completed.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    StdReturnType Initiate(const IOperation::Type op_type, IAppInstanceLauncherNotificator* const notificator) override;

    /// @brief Re-Initiate an operation with the same notificator.
    /// @param op_type Type of the operation to initiate.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    StdReturnType ReInitiate(const IOperation::Type op_type) override;

    /// @brief Starts the timeout of an operation.
    /// @traceid{SWS_EM_02253}@tracestatus{implemented}
    /// @param time_ms Timeout value in ms.
    /// @param timeout_notificator Reference to a ITimeoutServer object.
    /// @param app_inst Pointer to the ApplicationInstance object for which we start the timeout.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    StdReturnType StartTimeout(uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, ApplicationInstance* app_inst) override;

    /// operation was started but the timeout still not.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    StdReturnType Complete(Notifiers& notifiers, AppInstStatus status) override;

    /// @brief Cancel an operation.
    /// @param notifiers Where to store the cancel notification.
    /// @param skipCancelTimeout Skips the cancellation of the timeout. May be needed, if the
    /// operation was started but the timeout still not.
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    StdReturnType Cancel(Notifiers& notifiers, bool skipCancelTimeout) override;

    /// @brief Registers the timeout expiration. Shall be called, when a started timeout expires.
    void TimeoutExpired() override;

    /// @brief Is this object corresponding to an application ID
    /// @param[in] app_id_ Application Id to match with.
    /// @return  bool
    ///      TRUE :if app_id_ matches to this object
    ///      FALSE :if app_id_ not match
    bool isMatching(const AppInstId app_id_) override;

    /// @brief Sets this object to an application ID
    /// @param[in] app_id_ Application Id to set.
    void setAppId(const AppInstId app_id_) override;
    void SetReportingFlag(const bool isReporting_) override
    {
        timeout.SetReportingFlag(isReporting_);
    }

private:
    IAppInstanceLauncherNotificator* currentNotificator; ///< Current notificator.
    Timeout timeout;                                     ///< Timeout object.
    IOperation::Type currentOpType;                      ///< Current operation Type.
    AppInstId appId;                                     ///< Application id of the application assigned to this operation
    uint64_t operationStartTime;                         ///< Time in milliseconds at which app is started
};

} /* namespace apl */
} /* namespace exm */

#endif
