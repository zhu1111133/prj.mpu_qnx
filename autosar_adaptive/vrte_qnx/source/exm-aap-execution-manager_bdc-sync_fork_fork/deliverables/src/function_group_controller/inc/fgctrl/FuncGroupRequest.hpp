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
/// @file      FuncGroupRequest.hpp
/// @brief     Declaration/Definition of FuncGroupRequest
/// @author    baetz
//====================================================================================
#ifndef EXM_FUNCGROUPREQUEST_HPP_INCLUDED
#define EXM_FUNCGROUPREQUEST_HPP_INCLUDED

#include "fgm/IFuncGroup.hpp"
#include "fgm/IFuncGroupNotificator.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/PipcChannelSTM.hpp"
#include "bosch/vrte/exm/StateClientResult.hpp"
#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "apl/IAppInstPropertiesAccessor.hpp"

namespace exm
{

/// @brief Manages a single "set state" request arriving at Execution Management.
///
/// The class stores all information required to respond to the original request
/// once the Function Group Manager has completed the transition.
/// It is possible to make multiple SetRequest calls before calling ProcessRequest,
/// allowing very early cancellation of multiple requests for the same FuncGroup.
/// The class is not reentrant.
///
class FuncGroupRequest
{
public:
    /// @brief Constructor
    ///
    /// Initializes state to UNUSED.
    FuncGroupRequest();

    /// @brief Empty destructor.
    virtual ~FuncGroupRequest() = default;

    /// @brief prevent copy construction
    FuncGroupRequest(const FuncGroupRequest& other) = delete;

    /// @brief prevent copy assignment
    FuncGroupRequest& operator=(const FuncGroupRequest& other) = delete;

    // rule of five
    FuncGroupRequest(FuncGroupRequest&& other) = delete;
    FuncGroupRequest& operator=(FuncGroupRequest&& other) = delete;

    /// @brief Set data for a certain request.
    ///
    /// This call does not issue the request directly, but makes sure all
    /// needed parameters are stored.
    /// It does not check fgId and fgStateId for plausibility, this must be done
    /// beforehand.
    /// If state is already in WaitForProcessing, a cancellation response is sent to
    /// the original caller.
    /// Changes state to WaitForProcessing on success, in case of an error the state
    /// remains unchanged.
    /// @param[in] fgId         The function group id for which the request is intended
    /// @param[in] fgStateId    The function group state to set
    /// @param[in] transId      Transaction ID coming from the request message.
    /// @param[in] channel      The channel from which the request was received.
    /// @param[in] translator   The ID translator to convert IDs back to strings in case a response message is generated.
    /// @return OK on success, INVALID_STATE if FuncGroup is in use,
    StdReturnType SetRequest(
            FuncGroupId fgId,
            FuncGroupStateId fgStateId,
            uint8_t transId,
            utils::PipcChannelSTM* channel,
            fga::IFuncGroupUniqueIdTranslator& translator);

    /// @brief Forwards the currently stored request to Function Group Manager.
    ///
    /// Checks if request is actually in WaitForProcessing, returns silently if not.
    /// @param[in] target Reference to the actual IFuncGroup implementer to call.
    /// @param[in] notifier Object to pass for the notification callback.
    /// @param[in] translator   The ID translator to convert IDs back to strings in case a response message is generated.
    /// @param[in] processAccessor     Address of process accessor
    void ProcessRequest(
            IFuncGroup& target,
            IFuncGroupNotificator& notifier,
            fga::IFuncGroupUniqueIdTranslator& translator,
            apl::IAppInstPropertiesAccessor& processAccessor);

    /// @brief Implementation of notification call.
    ///
    /// Checks the returned state and composes a StateClientResult return code
    /// which is sent to the calling process in a SetStateResponse message.
    /// @param[in] state_ The new state of the Function Group.
    /// @param[in] translator   The ID translator to convert IDs back to strings in case a response message is generated.
    void FuncGroupStateChanged(const FuncGroupStateId state_, fga::IFuncGroupUniqueIdTranslator& translator);

    /// @brief Implementation of notification call.
    ///
    /// Calls SetStateResponse with the cause specified
    /// @param[in] state_ The new state of the Function Group.
    /// @param[in] translator  The ID translator to convert IDs back to strings in case a response message is generated.
    /// @param[in] cause  The StateClientResult to be transmitted
    void FuncGroupStateChanged(
            const FuncGroupStateId state_, fga::IFuncGroupUniqueIdTranslator& translator, ::bosch::vrte::exm::StateClientResult& cause);

    /// @brief Getter for the Function Group ID of this request.
    ///
    /// @return The Function Group ID.
    FuncGroupId GetFunctionGroupId() const;

    /// @brief Getter for the Function Group State ID of this request.
    ///
    /// @return The Function Group State ID.
    FuncGroupStateId GetFunctionGroupStateId() const;

    /// @brief Simple check if state is Unused.
    ///
    /// @return true if state is Unused, false else.
    bool IsUnused() const;

    /// @brief Simple check if state is WaitForResult.
    ///
    /// @return true if state is WaitForResult, false else.
    bool IsWaitingForResult() const;

    /// @brief Simple check if state is WaitForProcessing.
    ///
    /// @return true if state is WaitForProcessing, false else.
    bool IsWaitingForProcessing() const;

private:
    /// @brief Type definition of states of the FuncGroupRequest class.
    enum class State : uint8_t
    {
        Unused,            ///< Unused               The request is currently not in use.
        WaitForProcessing, ///< WaitForProcessing    SetRequest has been called at least once, but the request has not been forwarded yet.
        WaitForResult      ///< WaitForResult        ProcessRequest has been called, the request waits for notification.
    };
    State state; ///< State member of the class.

    uint8_t transactionId; ///< Transaction ID of the currently set request.

    utils::PipcChannelSTM* requestChannel; ///< The channel on which the request was received. Responses must be sent to that channel.

    FuncGroupId funcGroupId; ///< Function Group ID of the current request.

    FuncGroupStateId funcGroupStateId; ///< Requested Function Group State.

    State GetState() const; ///< Private getter for state. @return State

    void SetState(State state_); ///< Private setter for state. @param state Desired state

    /// @brief Prepeare and send a response message to caller.
    /// Will convert stored funcGroupId and FuncGroupStateID back to strings and tries to send the message and throw a debug message if it
    /// fails.
    /// @param[in] result       The result to transport in the response message.
    /// @param[in] translator   The ID translator to convert IDs back to strings in case a response message is generated.
    void SendSetStateResponse(::bosch::vrte::exm::StateClientResult result, fga::IFuncGroupUniqueIdTranslator& translator) const;
};

} // namespace exm

#endif // EXM_FUNCGROUPREQUEST_HPP_INCLUDED
