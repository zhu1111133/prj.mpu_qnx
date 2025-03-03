//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief
/// @copyright DENSO Corporation 2023
/// @author    PiNTeam
//=============================================================================

#include "app.hpp"
#include "aracomutils.hpp"
#include "filewatcher.hpp"
#include "stringutils.hpp"

// Proxies
#include "ara/sm/updateallowedservice_proxy.h"

#include <cstdlib>  // EXIT_FAILURE

static constexpr char c_AppName[]       = "/ara-updateallowed";
static constexpr char c_aralogContext[] = "UPAL";

int main(int argc, const char** argv)
{
    std::chrono::seconds c_defaultResponseTimeout(5);

    CApp app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    LOG_INFO() << "ConnectSync<ara::sm::proxy::UpdateAllowedServiceProxy>()";
    auto proxy = ConnectSync<ara::sm::proxy::UpdateAllowedServiceProxy>(ara::core::InstanceSpecifier("update_allowed_proxy_exe/RootSwComponentPrototype_update_allowed_proxy/SwComponentPrototype_UPAL/RP_UpdateAllowedService"));

    CFileWatcher fwUpdateAllowed("UpdateAllowed");
    fwUpdateAllowed.start([&](const std::string& f_content) {
        if (f_content == "true")
        {
            auto resp = proxy->UpdateAllowed.Set(ara::sm::UpdateAllowedType::kUpdateAllowed);
            if (resp.wait_for(c_defaultResponseTimeout) == ara::core::future_status::kReady)
            {
                LOG_INFO() << "setUpdateAllowed(" << f_content << ") returned something";
            }
            else
            {
                LOG_ERROR() << "setUpdateAllowed(" << f_content << ") timed out after 5s";
            }
        }
        else if (f_content == "false")
        {
            auto resp = proxy->UpdateAllowed.Set(ara::sm::UpdateAllowedType::kUpdateNotAllowed);
            if (resp.wait_for(c_defaultResponseTimeout) == ara::core::future_status::kReady)
            {
                LOG_INFO() << "setUpdateAllowed(" << f_content << ") returned something";
            }
            else
            {
                LOG_ERROR() << "setUpdateAllowed(" << f_content << ") timed out after 5s";
            }
        }
    });

    LOG_INFO() << c_aralogContext << ": startup complete";
    app.waitForSigterm();

    return app.deinit();
}