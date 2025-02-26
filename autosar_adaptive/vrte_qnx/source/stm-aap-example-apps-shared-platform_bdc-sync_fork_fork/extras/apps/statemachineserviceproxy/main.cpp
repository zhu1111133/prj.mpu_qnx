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
/// @brief     State machine service proxy used to make requests
/// @copyright DENSO Corporation 2023
/// @author    PiNTeam
//=============================================================================

#include "app.hpp"
#include "aracomutils.hpp"
#include "filewatcher.hpp"
#include "stringutils.hpp"

// Proxies
#include "ara/sm/statemachineservice_proxy.h"

#include <algorithm>
#include <cstdlib>  // EXIT_FAILURE
#include <memory>
#include <string>

static constexpr char c_AppName[]       = "/ara-smsproxyapp";
static constexpr char c_aralogContext[] = "SMSP";

/// @brief Perform state change requests on state machine service skeleton.
///
/// @param argc     Number of arguments
/// @param argv     Arguments
/// @return         0 on success
int main(int argc, const char** argv)
{
    LOG_INFO() << argc;
    std::string instanceID     = argc > 1 ? argv[1] : "";
    std::string timeout        = argc > 2 ? argv[2] : "";
    uint32_t    defaultTimeout = 5;
    if (timeout != "")
    {
        defaultTimeout += std::stoi(timeout);
    }
    std::chrono::seconds         c_defaultResponseTimeout(defaultTimeout);
    CApp                         app(c_AppName, c_aralogContext);
    static constexpr const char* CANCEL_TRIGGER = "106";
    static constexpr const char* ERROR_RECOVERY_TRIGGER = "2005";
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    ara::core::InstanceSpecifier SMSInstanceID(instanceID);
    LOG_INFO() << "ConnectSync<ara::sm::proxy::StateMachineServiceProxy>()";
    auto smsProxy1 = ConnectSync<ara::sm::proxy::StateMachineServiceProxy>(SMSInstanceID);

    CFileWatcher fwRequestState("RequestState");
    fwRequestState.start([&](const std::string& f_content) {
        if (f_content == ERROR_RECOVERY_TRIGGER)
        {
            auto smsProxy2 = ConnectSync<ara::sm::proxy::StateMachineServiceProxy>(SMSInstanceID);
            auto r1        = smsProxy1->RequestState(std::stoi(f_content));
            if (r1.wait_for(c_defaultResponseTimeout) == ara::core::future_status::kReady)
            {
                auto r2 = smsProxy2->RequestState(std::stoi(f_content));
                LOG_INFO() << "RequestState(" << f_content
                           << ") returned: " << static_cast<uint32_t>(r1.get().stmerror);

                if (r2.wait_for(c_defaultResponseTimeout) == ara::core::future_status::kReady)
                {
                    LOG_INFO() << "RequestState(" << f_content
                            << ") returned: " << static_cast<uint32_t>(r2.get().stmerror);
                }
                else
                {
                    LOG_ERROR() << "RequestState(" << f_content << ") timed out after 5s";
                }
            }
            else
            {
                LOG_ERROR() << "RequestState(" << f_content << ") timed out after 5s";
            }
        }
        else if (f_content == CANCEL_TRIGGER)
        {
            auto smsProxy2 = ConnectSync<ara::sm::proxy::StateMachineServiceProxy>(SMSInstanceID);
            auto r1        = smsProxy1->RequestState(std::stoi(f_content));
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            auto r2 = smsProxy2->RequestState(std::stoi(f_content));

            if (r1.wait_for(c_defaultResponseTimeout) == ara::core::future_status::kReady)
            {
                LOG_INFO() << "RequestState(" << f_content
                           << ") returned: " << static_cast<uint32_t>(r1.get().stmerror);
            }
            else
            {
                LOG_ERROR() << "RequestState(" << f_content << ") timed out after 5s";
            }

            if (r2.wait_for(c_defaultResponseTimeout) == ara::core::future_status::kReady)
            {
                LOG_INFO() << "RequestState(" << f_content
                           << ") returned: " << static_cast<uint32_t>(r2.get().stmerror);
            }
            else
            {
                LOG_ERROR() << "RequestState(" << f_content << ") timed out after 5s";
            }
        }
        else
        {
            auto result = smsProxy1->RequestState(std::stoi(f_content));
            if (result.wait_for(c_defaultResponseTimeout) == ara::core::future_status::kReady)
            {
                LOG_INFO() << "RequestState(" << f_content
                           << ") returned: " << static_cast<uint32_t>(result.get().stmerror);
            }
            else
            {
                LOG_ERROR() << "RequestState(" << f_content << ") timed out after 5s";
            }
        }
    });

    LOG_INFO() << c_aralogContext << ": startup complete";
    app.waitForSigterm();

    return app.deinit();
}