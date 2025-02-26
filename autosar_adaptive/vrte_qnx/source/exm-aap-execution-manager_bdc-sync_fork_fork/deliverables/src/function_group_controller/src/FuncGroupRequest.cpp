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
/// @file      FuncGroupRequest.cpp
/// @brief     Declaration/Definition of FuncGroupRequest
/// @author    baetz
//====================================================================================
#include "fgctrl/FuncGroupRequest.hpp"
#include "log/Debug.hpp"
#include "log/ILog.hpp"
#include "ara/core/string.h"

namespace exm
{

FuncGroupRequest::FuncGroupRequest()
        : state(State::Unused),
          transactionId(0U),
          requestChannel(nullptr),
          funcGroupId(FuncGroupId::INVALID),
          funcGroupStateId(FuncGroupStateId::INVALID)
{
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType FuncGroupRequest::SetRequest(
        FuncGroupId fgId,
        FuncGroupStateId fgStateId,
        uint8_t transId,
        utils::PipcChannelSTM* channel,
        fga::IFuncGroupUniqueIdTranslator& translator)
{
    // auto result = StdReturnType::OK;
    if (IsWaitingForResult())
    {
        return StdReturnType::INVALID_STATE;
    }
    if (nullptr == channel)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    requestChannel = channel;
    if (IsWaitingForProcessing())
    {
        // Overwrite, cancel existing request.
        SendSetStateResponse(::bosch::vrte::exm::StateClientResult::CANCELLED, translator);
    }
    funcGroupId = fgId;
    funcGroupStateId = fgStateId;
    transactionId = transId;
    SetState(State::WaitForProcessing);
    return StdReturnType::OK;
}

void FuncGroupRequest::FuncGroupStateChanged(const FuncGroupStateId state_, fga::IFuncGroupUniqueIdTranslator& translator)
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
        // No changes in all other cases.
    }
    FuncGroupStateChanged(state_, translator, result);
}

void FuncGroupRequest::FuncGroupStateChanged(
        const FuncGroupStateId state_, fga::IFuncGroupUniqueIdTranslator& translator, ::bosch::vrte::exm::StateClientResult& cause)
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

/* RULECHECKER_comment(3, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
/* RULECHECKER_comment(0, 3, check_max_parameters, "The 4 parameters is better handled individually instead of further\combining under a
 * data structure", true_no_defect) */
void FuncGroupRequest::ProcessRequest(
        IFuncGroup& target,
        IFuncGroupNotificator& notifier,
        fga::IFuncGroupUniqueIdTranslator& translator,
        apl::IAppInstPropertiesAccessor& processAccessor)
{
    if (!IsWaitingForProcessing())
    {
        // No need to do anything, request not in use.
        return;
    }

    StdReturnType result = target.SetAppPropertiesAccessor(processAccessor, funcGroupId, translator);

    if (result != StdReturnType::OK)
    {
        log::Log(Severity::DEBUG, "FuncGroupRequest::ProcessRequest - unable to set app properties accessor");
    }

    result = target.SetState(funcGroupId, funcGroupStateId, notifier);
    log::Log(Severity::DEBUG, "setstate ok");

    if (result == StdReturnType::NOT_APPLICABLE)
    {
        // the StdReturnType::NOT_APPLICABLE value is used to signal the kInTransitionToSameState error has occured
        log::Log(Severity::DEBUG, "FGR::ProcessRequest returns kInTransitionToSameState");
        SendSetStateResponse(::bosch::vrte::exm::StateClientResult::IN_TRANSITION, translator); // set the response to the desired error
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
void FuncGroupRequest::SendSetStateResponse(
        ::bosch::vrte::exm::StateClientResult result, fga::IFuncGroupUniqueIdTranslator& translator) const
{
    fga::FuncGroupArPath funcGroupName;
    fga::FuncGroupStateArPath funcGroupStateName;

    // If retrieving the FG name and FG state name fails, then we send an empty name.

    if (StdReturnType::OK != translator.GetFuncGroup(funcGroupId, funcGroupName))
    {
        log::Log(Severity::WARN, "FuncGroupRequest::SendSetStateResponse: Translating FGID failed.");
    }

    log::Log(Severity::CT_DEBUG, "FuncGroupData::GetFuncGroup successfully retrieved FG");

    if (StdReturnType::OK != translator.GetFuncGroupState(funcGroupId, funcGroupStateId, funcGroupStateName))
    {
        log::Log(Severity::WARN, "FuncGroupRequest::SendSetStateResponse: Translating FGSID failed.");
    }

    log::Log(Severity::CT_DEBUG, "FuncGroupData::GetFuncGroupState successfully retrieved FG state");

    // Rreply on channel immediately.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    PipcMessageSTM pipcResponse{
            transactionId, PipcMessageSTM::MessageType::SET_STATE_RESPONSE, result, funcGroupName.AsStr(), funcGroupStateName.AsStr()};
// Ignore result, no retries.

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as SendMessage cannot be forced to fail. Uncovered route is reviewed that it matches design.>
    #    pragma CTC SKIP
    #endif

    if (requestChannel->SendMessage(pipcResponse) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "FuncGroupRequest::SendSetStateResponse: Sending response failed.");
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    static_cast<void>(pipcResponse);
}

} // namespace exm
