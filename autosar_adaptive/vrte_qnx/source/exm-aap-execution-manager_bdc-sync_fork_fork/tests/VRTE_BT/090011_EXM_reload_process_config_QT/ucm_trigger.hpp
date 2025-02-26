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
//
/// @file      ucm_trigger.hpp
/// @brief     ucm trigger mock
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Hiroki Seki
//====================================================================================

#include "ucm/ipc/ipc_client.h"
#include "ara/exec/execution_client.h"
#include "bosch/vrte/exm/ExecutionClientExt.hpp"
#include <ara/log/logger.h>

using namespace bosch::vrte::ucm::ipc;

void exm_client(ara::log::Logger& logger)
{
    bosch::vrte::ucm::ipc::lib::fun::string swc = "ucm-swc";
    const bosch::vrte::ucm::ipc::lib::fun::string socketName = "UCMS_IPC_EXM_SOCKET";
    IPC_Client ucm_client(socketName);
    Message::Result res = Message::Result::kFailure;
    Message::Action act = Message::Action::kInstall;
    Message::UpdateContext updateCtx = Message::UpdateContext::kActivate;
    logger.LogInfo() << "Request swc[" << swc << "], act[" << Message::action_cstr(act) << "]";

    ucm_client.request(act, updateCtx, swc);

    swc.clear();
    act = Message::Action::kFailure;
    ucm_client.response(act, updateCtx, res, swc);

    if (act == Message::Action::kInstall)
    {
        logger.LogInfo()
                << "testing requirements SWS_EM_EXT_100004 : TEST_RESULT=PASS --> The value set for the Action argument value is kInstall";
    }
    else
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100004 : TEST_RESULT=FAILED --> The value set for the Action argument value "
                             "is not kInstall";
    }

    if (res == Message::Result::kSuccess)
    {
        logger.LogInfo()
                << "testing requirements SWS_EM_EXT_100004 : TEST_RESULT=PASS -->  The value set for the Result argument value is kSuccess";
    }
    else
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100004 : TEST_RESULT=FAILED --> The value set for the Result argument value "
                             "is not kSuccess";
    }

    if (swc == "ucm-swc")
    {
        logger.LogInfo()
                << "testing requirements SWS_EM_EXT_100004 : TEST_RESULT=PASS -->  The value set for the SWC argument value is 'ucm-swc'";
    }
    else
    {
        logger.LogError() << "testing requirements SWS_EM_EXT_100004 : TEST_RESULT=FAILED --> The value set for the SWC argument value is "
                             "not 'ucm-swc' SWC:"
                          << swc;
    }

    logger.LogInfo() << "Response swc[" << swc << "], act[" << Message::action_cstr(act) << "], res[" << Message::result_cstr(res) << "]";

    return;
}
