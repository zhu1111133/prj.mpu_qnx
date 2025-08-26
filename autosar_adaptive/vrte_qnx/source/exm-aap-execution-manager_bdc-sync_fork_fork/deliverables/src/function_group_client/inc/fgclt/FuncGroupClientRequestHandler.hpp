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

///  @file      FuncGroupClientRequestHandler.hpp
///  @brief     Declaration of FuncGrouClientRequestHandler
///  @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
///  @author    baetz

#ifndef EXM_FUNCGROUPCLIENTREQUESTHANDLER_HPP_INCLUDED
#define EXM_FUNCGROUPCLIENTREQUESTHANDLER_HPP_INCLUDED

#include "bosch/vrte/exm/StateClient.hpp"
#include "fgclt/FuncGroupClientConfig.hpp"
#include "fgclt/FuncGroupJob.hpp"
#include "utils/Channel.hpp"

namespace exm
{

/// @brief Class to handle StateClient requests.
/// Main purpose for creating an additional class is testability.
/// FuncGroupClient class ensures channel and container are initialized before first use.
class FuncGroupClientRequestHandler
{
public:
    /// @brief Constructor sets references to channel and container.
    /// @param[in] channel_      The Channel instance to operate on.
    /// @param[in] container     The job container to use.
    FuncGroupClientRequestHandler(utils::PipcChannelSTM& channel_, FuncGroupJob (&container)[fgclt::config::maxNrOfParallelJobs]);

    /// @brief Empty destructor.
    virtual ~FuncGroupClientRequestHandler() = default;

    /// @brief copy constructor not needed
    FuncGroupClientRequestHandler(const FuncGroupClientRequestHandler&) = delete;

    /// @brief copy assignment operator not needed
    FuncGroupClientRequestHandler& operator=(const FuncGroupClientRequestHandler&) = delete;

    // rule of five
    FuncGroupClientRequestHandler(FuncGroupClientRequestHandler&&) = delete;
    FuncGroupClientRequestHandler& operator=(FuncGroupClientRequestHandler&&) = delete;

    /// @brief Implementation of the SetState call.
    /// See Channel for documentation.
    /// @traceid{SWS_EM_01067}
    /// @tracestatus{implemented}
    /// @param funcGroup Name of the function group
    /// @param funcGroupState Name of the function group state
    /// @param notifier The notifier to notify the caller
    /// @return See the description of StateClientResult.
    ::bosch::vrte::exm::StateClientResult
    SetState(const char* const funcGroup, const char* const funcGroupState, ::bosch::vrte::exm::IStateClientNotificator& notifier);

    /// @brief Implementation of the bulk SetState call.
    /// See Channel for documentation.
    /// @param requests Bulk of function groups
    /// @param notifier The notifier to notify the caller
    /// @return See the description of StateClientResult.
    ::bosch::vrte::exm::StateClientResult
    SetState(const ::bosch::vrte::exm::StateClient::TransitionRequests& requests, ::bosch::vrte::exm::IStateClientNotificator& notifier);

    /// @brief Implementation of the GetState call.
    /// See Channel for documentation.
    /// @param funcGroup Name of the function group
    /// @param funcGroupState Name of the function group state
    /// @param funcGroupStateMaxSize Maximum Size of the function group state name
    /// @param notifier The notifier to notify the caller
    /// @param hasTimeout Parameter to check if getState has an overall timeout or not.
    /// @param timeout Time after which the GetState response fails
    /// @return See the description of StateClientResult.
    ::bosch::vrte::exm::StateClientResult GetState(
            const char* const funcGroup,
            char* const funcGroupState,
            uint32_t funcGroupStateMaxSize,
            ::bosch::vrte::exm::IStateClientNotificator& notifier,
            bool hasTimeout,
            uint32_t timeout = 0U);

    /// @brief Implementation of the GetExecutionError call.
    /// See Channel for documentation.
    /// @param funcGroup Name of the function group
    /// @param process                  Pointer to a buffer to store the returning process name.
    /// @param processNameMaxSize       Maximum allowed size for the process string, i.e. size of the buffer.
    /// @param notifier                 Reference to an object which wants to be notified upon completion. The notification call shall not
    /// block.
    /// @return See the description of StateClientResult.
    ::bosch::vrte::exm::StateClientResult GetExecutionError(
            const char* const funcGroup,
            char* const process,
            uint32_t processNameMaxSize,
            ::bosch::vrte::exm::IStateClientNotificator& notifier);

private:
    utils::PipcChannelSTM& channel; ///< The channel to dispatch requests to.

    FuncGroupJob (&jobContainer)[fgclt::config::maxNrOfParallelJobs]; ///< The job container to retrieve jobs from.

    uint8_t currentTransactionId; ///< Identifier for current transaction.

    utils::Mutex transactionIdMutex; ///< Mutex to safely increment transaction ID.
};

} // namespace exm

#endif // EXM_FUNCGROUPCLIENTREQUESTHANDLER_HPP_INCLUDED
