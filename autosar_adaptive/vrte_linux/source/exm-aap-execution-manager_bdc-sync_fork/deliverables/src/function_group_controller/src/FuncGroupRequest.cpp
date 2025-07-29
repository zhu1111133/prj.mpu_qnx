//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FuncGroupRequest.cpp
/// @brief     Declaration/Definition of FuncGroupRequest
/// @author    baetz
//=============================================================================
#include "fgctrl/FuncGroupRequest.hpp"
#include "fgchnl/StateResponseMsg.hpp"
#include "log/Debug.hpp"

namespace exm
{

FuncGroupRequest::FuncGroupRequest() :
        state(State::Unused), transactionId(0U), requestChannel(nullptr), funcGroupId(
                FuncGroupId::INVALID), funcGroupStateId(
                FuncGroupStateId::INVALID)
{
}

FuncGroupRequest::~FuncGroupRequest()
{
}

StdReturnType FuncGroupRequest::SetRequest(FuncGroupId fgId,
        FuncGroupStateId fgStateId, uint8_t transId, IChannel* channel, fga::IFuncGroupUniqueIdTranslator& translator)
{
    if (IsWaitingForResult())
    {
        return StdReturnType::INVALID_STATE;
    }
    if (nullptr == channel)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    if (IsWaitingForProcessing())
    {
        //Overwrite, cancel existing request.
        SendSetStateResponse(::bosch::vrte::exm::StateClientResult::CANCELLED, translator);
    }
    funcGroupId = fgId;
    funcGroupStateId = fgStateId;
    transactionId = transId;
    requestChannel = channel;
    SetState(State::WaitForProcessing);
    return StdReturnType::OK;
}

void FuncGroupRequest::FuncGroupStateChanged(const FuncGroupStateId& state_, fga::IFuncGroupUniqueIdTranslator& translator)
{
    ::bosch::vrte::exm::StateClientResult result = ::bosch::vrte::exm::StateClientResult::FAILED;
    if (funcGroupStateId == state_)
    {
        result = ::bosch::vrte::exm::StateClientResult::OK;
    }
    else if (FuncGroupStateId::CANCELED == state_)
    {
        result = ::bosch::vrte::exm::StateClientResult::CANCELLED;
    }
    else
    {
        //No changes in all other cases.
    }
    FuncGroupStateChanged(state_, translator, result);
}

void FuncGroupRequest::FuncGroupStateChanged(const FuncGroupStateId& state_, fga::IFuncGroupUniqueIdTranslator& translator, ::bosch::vrte::exm::StateClientResult& cause)
{
    (void)state_;
    if (!IsWaitingForResult())
    {
        log::Log(Severity::WARN, "FuncGroupRequest::FuncGroupStateChanged: Invalid State.");
        return;
    }
    SendSetStateResponse(cause, translator);
    SetState(State::Unused);
}

FuncGroupId FuncGroupRequest::GetFunctionGroupId() const
{
    return funcGroupId;
}

FuncGroupStateId FuncGroupRequest::GetFunctionGroupStateId() const
{
    return funcGroupStateId;
}

void FuncGroupRequest::ProcessRequest(IFuncGroup& target,
        IFuncGroupNotificator& notifier, fga::IFuncGroupUniqueIdTranslator& translator)
{
    if (!IsWaitingForProcessing()) {
        //No need to do anything, request not in use.
        return;
    }

    StdReturnType result = target.SetState(funcGroupId,
            funcGroupStateId, notifier);
    log::Log(Severity::DEBUG, "setstate ok");

    if (result == StdReturnType::NOT_APPLICABLE)
    {
        // the StdReturnType::NOT_APPLICABLE value is used to signal the kInTransitionToSameState error has occured
        log::Log(Severity::DEBUG, "FGR::ProcessRequest returns kInTransitionToSameState");
        SendSetStateResponse(::bosch::vrte::exm::StateClientResult::IN_TRANSITION, translator);//set the response to the desired error
        SetState(State::Unused);
    }
    else if (result != StdReturnType::OK)
    {
        log::Log(Severity::DEBUG, "setstate != ok");
        SendSetStateResponse(::bosch::vrte::exm::StateClientResult::FAILED, translator);
        SetState(State::Unused);
    }
    else
    {
        SetState(State::WaitForResult);
    }
}

bool FuncGroupRequest::IsUnused() const
{
    return State::Unused == GetState();
}

FuncGroupRequest::State FuncGroupRequest::GetState() const
{
    return state;
}

bool FuncGroupRequest::IsWaitingForProcessing() const
{
    return (GetState() == State::WaitForProcessing);
}

void FuncGroupRequest::SetState(State state_)
{
    this->state = state_;
}

bool FuncGroupRequest::IsWaitingForResult() const
{
    return (GetState() == State::WaitForResult);
}

// NOTE:
// Here we won't report back errors. We assume that if the sending of the IPC is failing,
// then the requester (state manager) will catch that error using a timeout monitoring.
void FuncGroupRequest::SendSetStateResponse(::bosch::vrte::exm::StateClientResult result,
        fga::IFuncGroupUniqueIdTranslator& translator)
{
    fga::FuncGroupName funcGroupName;
    fga::FuncGroupStateName funcGroupStateName;

    // if retrieving the FG name and FG state name fails, then we send an empty name

    if(StdReturnType::OK != translator.GetFuncGroup(funcGroupId, funcGroupName))
    {
        log::Log(Severity::WARN, "FuncGroupRequest::SendSetStateResponse: Translating FGID failed.");
    }

    if(StdReturnType::OK != translator.GetFuncGroupState(funcGroupId, funcGroupStateId, funcGroupStateName))
    {
        log::Log(Severity::WARN, "FuncGroupRequest::SendSetStateResponse: Translating FGSID failed.");
    }

    //reply on channel immediately.
    StateResponseMsg response(transactionId, StateResponseMsg::MessageType::SET_STATE_RESPONSE, result, funcGroupName.AsStr(), funcGroupStateName.AsStr());
    //Ignore result, no retries
    if (requestChannel->SendMessage(&response) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "FuncGroupRequest::SendSetStateResponse: Sending response failed.");
    }
    static_cast<void>(response);
}

} // namespace exm
