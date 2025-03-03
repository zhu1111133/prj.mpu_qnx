//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//=============================================================================

#include "app.hpp"
#include "aracomutils.hpp"
#include "filewatcher.hpp"
#include "stringutils.hpp"

#include "ara/sm/update_request/updaterequest_proxy.h"

#include <cstdlib>  // EXIT_FAILURE

static constexpr char c_AppName[]       = "/ara-urproxyapp";
static constexpr char c_aralogContext[] = "UPRP";

// @todo: There is no reason for this app to use filewatchers.
//        It could be run like this as well: updaterequestproxy "PrepareUpdate" "FG1;FG2"

int main()
{
    constexpr std::chrono::seconds c_defaultSotaResponseTimeout(10);

    CApp app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    using proxy_t = ara::sm::update_request::proxy::UpdateRequestProxy;
    LOG_INFO() << "ConnectSync<ara::sm::update_request::proxy::UpdateRequestProxy>()";
    auto proxy = ConnectSync_WithRetries<proxy_t>(ara::com::InstanceIdentifier("Any"));

    CFileWatcher fwResetMachine("ResetMachine");
    fwResetMachine.start([&](const std::string& f_content) {
        if (f_content == "1")
        {
            auto result = proxy->ResetMachine();
            if (result.wait_for(c_defaultSotaResponseTimeout) == ara::core::future_status::kReady)
            {
                LOG_INFO() << "ResetMachine() returned: " << static_cast<uint32_t>(result.get().stmerror);
            }
            else
            {
                LOG_ERROR() << "ResetMachine() timed out";
            }
        }
    });

    CFileWatcher fwStopUpdateSession("StopUpdateSession");
    fwStopUpdateSession.start([&](const std::string& f_content) {
        if (f_content == "1")
        {
            auto result = proxy->StopUpdateSession();
            if (result.wait_for(c_defaultSotaResponseTimeout) == ara::core::future_status::kReady)
            {
                LOG_INFO() << "StopUpdateSession() returned: " << static_cast<uint32_t>(result.get().stmerror);
            }
            else
            {
                LOG_ERROR() << "StopUpdateSession() timed out";
            }
        }
    });

    CFileWatcher fwStartUpdateSession("StartUpdateSession");
    fwStartUpdateSession.start([&](const std::string& f_content) {
        if (f_content == "1")
        {
            auto result = proxy->RequestUpdateSession();
            if (result.wait_for(c_defaultSotaResponseTimeout) == ara::core::future_status::kReady)
            {
                LOG_INFO() << "RequestUpdateSession() returned: " << static_cast<uint32_t>(result.get().stmerror);
            }
            else
            {
                LOG_ERROR() << "RequestUpdateSession() timed out";
            }
        }
    });

    CFileWatcher fwPrepareUpdate("PrepareUpdate");
    fwPrepareUpdate.start([&](const std::string& f_content) {
        auto functionGroups = SplitString(f_content, ';');
        if (functionGroups.size() > 0)
        {
            auto result = proxy->PrepareUpdate(functionGroups);
            if (result.wait_for(c_defaultSotaResponseTimeout) == ara::core::future_status::kReady)
            {
                LOG_INFO() << "PrepareUpdate(" << f_content
                           << ") returned: " << static_cast<uint32_t>(result.get().stmerror);
            }
            else
            {
                LOG_ERROR() << "PrepareUpdate(" << f_content << ") timed out";
            }
        }
    });

    CFileWatcher fwVerifyUpdate("VerifyUpdate");
    fwVerifyUpdate.start([&](const std::string& f_content) {
        auto functionGroups = SplitString(f_content, ';');
        if (functionGroups.size() > 0)
        {
            auto result = proxy->VerifyUpdate(functionGroups);
            if (result.wait_for(c_defaultSotaResponseTimeout) == ara::core::future_status::kReady)
            {
                LOG_INFO() << "VerifyUpdate(" << f_content
                           << ") returned: " << static_cast<uint32_t>(result.get().stmerror);
            }
            else
            {
                LOG_ERROR() << "VerifyUpdate()" << f_content << " timed out";
            }
        }
    });

    CFileWatcher fwPrepareRollback("PrepareRollback");
    fwPrepareRollback.start([&](const std::string& f_content) {
        auto functionGroups = SplitString(f_content, ';');
        if (functionGroups.size() > 0)
        {
            auto result = proxy->PrepareRollback(functionGroups);
            if (result.wait_for(c_defaultSotaResponseTimeout) == ara::core::future_status::kReady)
            {
                LOG_INFO() << "PrepareRollback(" << f_content
                           << ") returned: " << static_cast<uint32_t>(result.get().stmerror);
            }
            else
            {
                LOG_ERROR() << "PrepareRollback(" << f_content << ") timed out";
            }
        }
    });

    LOG_INFO() << c_aralogContext << ": startup complete";

    app.waitForSigterm();

    return app.deinit();
}
