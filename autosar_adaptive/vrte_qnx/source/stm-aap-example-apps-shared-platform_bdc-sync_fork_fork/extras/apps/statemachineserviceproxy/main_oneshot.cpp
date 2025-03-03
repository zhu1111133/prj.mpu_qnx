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
#include "ara/sm/statemachineservice_proxy.h"

#include <algorithm>
#include <cstdlib>  // EXIT_FAILURE
#include <string>

static constexpr char c_AppName[]       = "/ara-smsproxyapp-oneshot";
static constexpr char c_aralogContext[] = "SMSP";

/// @brief Perform state change requests on state machine service skeleton.
int main(int argc, const char** argv)
{
    if (argc != 3)
    {
        std::cout << "usage: " << argv[0] << " <instanceID> <trigger>" << std::endl;
        return EXIT_FAILURE;
    }

    CApp app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    std::string instanceID{argv[1]};
    LOG_INFO() << "ConnectSync<ara::sm::proxy::StateMachineServiceProxy>(" << instanceID << ")";
    auto proxy = ConnectSync<ara::sm::proxy::StateMachineServiceProxy>(ara::core::InstanceSpecifier{instanceID});
    if (nullptr == proxy)
    {
        return EXIT_FAILURE;
    }

    std::string trigger{argv[2]};
    auto        result = proxy->RequestState(std::stoi(trigger));
    if (result.wait_for(std::chrono::seconds(10)) == ara::core::future_status::kReady)
    {
        LOG_INFO() << "RequestState(" << trigger << ") returned: " << static_cast<uint32_t>(result.get().stmerror);
    }
    else
    {
        LOG_ERROR() << "RequestState(" << trigger << ") timed out.";
    }

    return app.deinit();
}
