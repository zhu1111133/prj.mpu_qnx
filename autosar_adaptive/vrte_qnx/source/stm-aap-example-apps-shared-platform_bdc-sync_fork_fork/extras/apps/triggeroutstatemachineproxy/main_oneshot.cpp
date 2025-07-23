//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main_oneshot.cpp
/// @brief     State machine service proxy used to make requests
/// @copyright Robert Bosch GmbH
/// @author    STM Team
//=============================================================================

#include "app.hpp"
#include "aracomutils.hpp"
#include "stringutils.hpp"
// Proxies
#include "ara/sm/triggerout_statemachine_proxy.h"

#include <cstdlib>  // EXIT_FAILURE
#include <memory>
#include <string>

static constexpr char c_AppName[]       = "/ara-triggeroutsmproxyapp-oneshot";
static constexpr char c_aralogContext[] = "TOSM";

/// @brief Perform get requests on state machine trigger out skeleton.
int main(int argc, const char** argv)
{
    LOG_INFO() << argc;
    std::string instanceID = argc > 1 ? argv[1] : "";
    CApp        app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    LOG_INFO() << "ConnectSync<ara::sm::proxy::TriggerOut_StateMachineProxy>(" << instanceID << ")";
    auto proxy = ConnectSync<ara::sm::proxy::TriggerOut_StateMachineProxy>(ara::core::InstanceSpecifier{instanceID});
    if (nullptr == proxy)
    {
        return EXIT_FAILURE;
    }

    ara::sm::StateMachineStateType triggerOutSMState{};
    bool ret = NotifierGet(proxy, triggerOutSMState);
    if (ret == true)
    {
        LOG_INFO() << "Get current SM state: " << triggerOutSMState.StateMachineStateResult
                    << ", inTransition: "
                    << ((triggerOutSMState.SMError == ara::sm::StateMachineStateErrorSet::kInTransition)
                            ? "true"
                            : "false");
    }

    return app.deinit();
}
