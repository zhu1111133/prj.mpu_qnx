//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <NmExclusiveControlObject.h>
#include <NmPnStateMachine.h>
#include <mutex>

namespace nm
{
CNmPnStateMachine::CNmPnStateMachine(const CNmPartialStateMachineConfig&,
                                     const ara::core::Vector<std::shared_ptr<CNmMessage>>&)
    : CNmStateMachine()
{
}

CNmPnStateMachine::~CNmPnStateMachine()
{
}

void CNmPnStateMachine::initialize()
{
}

void CNmPnStateMachine::terminate()
{
    unregisterRequestedStateUpdateCallback();
    removeNmMessageReceivedHandler();
}

/* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
void CNmPnStateMachine::addNmMessageReceivedHandler(const std::function<void(const CNmMessageData&)>&)
{
}

void CNmPnStateMachine::removeNmMessageReceivedHandler()
{
}

ENmStateType CNmPnStateMachine::getCurrentState()
{
    return ENmStateType::noCom;
}

void CNmPnStateMachine::setRequestedState(ENmStateType)
{
}

ENmStateType CNmPnStateMachine::updateState()
{
    return ENmStateType::noCom;
}

void CNmPnStateMachine::getLocalNodeIdentifier(ara::core::Vector<uint8_t>&)
{
}

void CNmPnStateMachine::onNmMessageReceived(const CNmMessageData&)
{
}

void CNmPnStateMachine::onNmMessageSent(const CNmMessageData&)
{
}

void CNmPnStateMachine::CNmMessageReceivedHandler::onNotified(const CNmMessageData&)
{
}

void CNmPnStateMachine::CNmMessageSentHandler::onNotified(const CNmMessageData&)
{
}

/* RULECHECKER_comment(2, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be implemented to OEM specifications.", true) */
void CNmPnStateMachine::registerRequestedStateUpdateCallback(const std::function<void(bool)>&)
{
}

/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be implemented to OEM specifications.", true) */
void CNmPnStateMachine::unregisterRequestedStateUpdateCallback()
{
}

} // namespace nm
