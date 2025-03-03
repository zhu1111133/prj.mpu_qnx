//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      Notificators.hpp
/// @brief     Declarations of Notificator classes to service Get&Set State requests
/// @copyright Robert Bosch GmbH 2020
/// @author    crg2fe

#include "ara_exec_state_client/StateClientNotificator.hpp"
#include "ara_exec_state_client/ErrorConversion.hpp"

namespace ara
{

namespace exec
{

void StateClientNotificator::SetStatePartFinished(bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState)
{
    (void)result;
    (void)funcGroup;
    (void)funcGroupState;
    if(bosch::vrte::exm::StateClientResult::OK != result)
    {
        //take over the result (error) to SetStateFinished since this callback provides a more exact error
        errorPartFinished = result;
    }
}

void StateClientNotificator::SetStateFinished(bosch::vrte::exm::StateClientResult result, uint32_t nrOfFailedTransitions)
{
    auto errc = ara::exec::ExecErrc::kFailed;
    if(0U != nrOfFailedTransitions)
    {
        //set the promise to the error which was received as part of SetStatePartFinished to let the user know of the exact cause of the error
        (void)StateClientResultToExecErrc(errorPartFinished, errc);
        promise.SetError(errc);
    }
    else
    {         
        if (!StateClientResultToExecErrc(result, errc))
        {
            promise.set_value();
        }
        else
        {
            promise.SetError(errc);
        }
    }
    deallocate();
}

void StateClientNotificator::GetStateFinished(bosch::vrte::exm::StateClientResult result, const char* funcGroupState, uint32_t funcGroupStateSize)
{
    (void)funcGroupState;
    (void)funcGroupStateSize;
    auto errc = ara::exec::ExecErrc::kFailed;
    if (!GetInitialMachineStateResultToExecErrc(result, errc))
    {
        promise.set_value();
    }
    else
    {
        promise.SetError(errc);
    }

    deallocate();
}

void StateClientNotificator::GetExecutionErrorFinished(bosch::vrte::exm::StateClientResult result, const char* process, uint32_t processNameSize)
{
    (void)process;
    (void)processNameSize;
    auto errc = ara::exec::ExecErrc::kFailed;
    if (!StateClientResultToExecErrc(result, errc))
    {
        promise.set_value();
    }
    else
    {
        promise.SetError(errc);
    }

    deallocate();
}

void StateClientNotificator::retrieveOwnership(exm::utils::AllocObjPtr<StateClientNotificator>&& objPtr)
{
    self = std::move(objPtr);
}

void StateClientNotificator::deallocate()
{
    self.deallocate();
}


} // namespace ara

} // namespace exec
