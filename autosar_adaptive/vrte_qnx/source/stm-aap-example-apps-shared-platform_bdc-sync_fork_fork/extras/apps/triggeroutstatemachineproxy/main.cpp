//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief     Trigger out state machine service proxy used to get state machine state
/// @copyright DENSO Corporation 2023
/// @author    PiNTeam
//=============================================================================

#include "app.hpp"
#include "aracomutils.hpp"
#include "filewatcher.hpp"
#include "stringutils.hpp"
// Proxies
#include "ara/sm/triggerout_statemachine_proxy.h"

#include <cstdlib>  // EXIT_FAILURE
#include <memory>
#include <string>

static constexpr char c_AppName[]       = "/ara-triggeroutsmproxyapp";
static constexpr char c_aralogContext[] = "TOSM";

/// @brief Get state
///
/// @param argc     Number of arguments
/// @param argv     Arguments
/// @return         0 on success
int main(int argc, const char** argv)
{
    LOG_INFO() << argc;
    std::string instanceID = argc > 1 ? argv[1] : "";
    CApp        app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    ara::core::InstanceSpecifier InstanceID(instanceID);
    LOG_INFO() << "ConnectSync<ara::sm::proxy::TriggerOut_StateMachineProxy>()";
    auto triggerOutProxy = ConnectSync<ara::sm::proxy::TriggerOut_StateMachineProxy>(InstanceID);
    Subscribe<ara::sm::proxy::fields::Notifier, ara::sm::StateMachineStateType>(
        triggerOutProxy->Notifier, [&](const ara::sm::StateMachineStateType& f_value) {
            std::string currentState{f_value.StateMachineStateResult.c_str()};
            std::string inTransition{(f_value.SMError == ara::sm::StateMachineStateErrorSet::kInTransition) ? "true"
                                                                                                            : "false"};

            LOG_INFO() << "Callback of current state of SM: " << currentState << ", inTransition: " << inTransition;
        });

    CFileWatcher fwRequestState("GetTriggerOutSMState");
    fwRequestState.start([&](const std::string& f_content) {
        if (f_content == "1")
        {
            ara::sm::StateMachineStateType triggerOutSMState{};
            bool                           ret = NotifierGet(triggerOutProxy, triggerOutSMState);
            if (ret == true)
            {
                LOG_INFO() << "Get current SM state: " << triggerOutSMState.StateMachineStateResult
                           << ", inTransition: "
                           << ((triggerOutSMState.SMError == ara::sm::StateMachineStateErrorSet::kInTransition)
                                   ? "true"
                                   : "false");
            }
        }
    });

    LOG_INFO() << c_aralogContext << ": startup complete";
    app.waitForSigterm();

    return app.deinit();
}