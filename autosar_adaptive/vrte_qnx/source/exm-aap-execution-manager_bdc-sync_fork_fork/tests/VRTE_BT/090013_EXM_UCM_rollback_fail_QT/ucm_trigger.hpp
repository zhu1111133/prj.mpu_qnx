//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2017-2023, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
//
/// @file      ucm_trigger.hpp
/// @brief     ucm trigger mock
/// @copyright DENSO Corporation 2023
/// @author    Laura Strizu
//=============================================================================

#include "ucm/ipc/ipc_client.h"
#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/ExecutionClientExt.hpp"
#include <ara/log/logger.h>

using namespace bosch::vrte::ucm::ipc;

void exm_client(Message::Action act, Message::UpdateContext updateCtx, ara::log::Logger& logger)
{
    // kUpdate  action is requested to UCM and it's expected to fail due to missing/ corrupted configuration file
    lib::fun::string swc = "ucm-swc";
    const lib::fun::string socketName = "UCMS_IPC_EXM_SOCKET";
    IPC_Client ucm_client(socketName);
    Message::Result res = static_cast<Message::Result>(-1);

    logger.LogInfo() << "Request swc[" << swc << "], act[" << Message::action_cstr(act) << "], ctx["
                     << ((updateCtx == Message::UpdateContext::kRollback) ? "kRollback ]" : "kActivate ]");

    ucm_client.request(act, updateCtx, swc);

    swc.clear();
    act = static_cast<Message::Action>(-1);
    updateCtx = static_cast<Message::UpdateContext>(-1);
    ucm_client.response(act, updateCtx, res, swc);

    logger.LogInfo() << "Response swc[" << swc << "], act[" << Message::action_cstr(act) << "], ctx["
                     << ((updateCtx == Message::UpdateContext::kRollback) ? "kRollback" : "kActivate") << "], res["
                     << Message::result_cstr(res) << "]";

    if (res == Message::Result::kFailure)
    {
        logger.LogInfo()
                << "testing requirements SWS_EM_EXT_100113 : TEST_RESULT=PASS -->  The value set for the Result argument value is kFailure";
    }
    else
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100113 : TEST_RESULT=FAILED --> The value set for the Result argument value "
                             "is not kFailure";
    }

    return;
}
