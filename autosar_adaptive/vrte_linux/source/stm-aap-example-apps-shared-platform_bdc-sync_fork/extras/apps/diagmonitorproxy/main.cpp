//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#include "app.hpp"
#include "aracomutils.hpp"
#include "filewatcher.hpp"
#include "logging.hpp"
#include "stringutils.hpp"

#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/crbdiagmonitor_proxy.h"

#include <cstdlib>  // EXIT_FAILURE
#include <map>
#include <memory>
#include <utility>  // pair
#include <vector>

static constexpr char c_AppName[]       = "/ara-diagmonapp";
static constexpr char c_aralogContext[] = "DIAM";

// Pairs of aralog instance identifier and proxy name.
// These instance identifiers are defined in
// stm_project/extras/plugins/ara_com/diagnostic_monitor/diagnosticmonitorplugin.cpp
static const std::vector<std::pair<std::string, std::string>> c_proxies{
    {"rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_DefaultFG", "DefaultFG"},
    {"rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_MachineStateFG",
     "MachineStateFG"},
    {"rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_diag/RP_DiagnosticMonitor_CM", "CM"}};

int main(int argc, const char** argv)
{
    CApp app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    using proxy_t    = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxy;
    using notifier_t = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction;

    std::vector<std::pair<std::unique_ptr<proxy_t>, std::string>> proxies;
    for (const auto& proxyConfig : c_proxies)
    {
        const auto& instance_id = std::get<0>(proxyConfig);
        const auto& name        = std::get<1>(proxyConfig);

        // DiagnosticMonitor appends "rb_stm$" to the instance specifier and calculates an FNV1A32 hash
        // in order to circumvent specifier length limitations in aracom.
        auto instance_id_hash = FNV1A32("rb_stm$" + instance_id);

        LOG_INFO() << "ConnectSync<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::"
                      "CRbDiagMonitorProxy>(FNV1A32("
                   << quote("rb_stm$" + instance_id) << "))";
        proxies.push_back({ConnectSync<proxy_t>(ara::com::InstanceIdentifier(instance_id_hash)), name});
    }

    for (auto& proxyPair : proxies)
    {
        auto& proxy = std::get<0>(proxyPair);
        auto& name  = std::get<1>(proxyPair);

        Subscribe<ara::com::ProxyEvent<notifier_t>, notifier_t>(proxy->m_monitorAction, [&](const notifier_t& f_value) {
            static const std::map<notifier_t, std::string> notifier2string = {
                {notifier_t::kClearPrestore, "kClearPrestore"},
                {notifier_t::kFailed, "kFailed"},
                {notifier_t::kFdcThreshodReached, "kFdcThreshodReached"},
                {notifier_t::kPassed, "kPassed"},
                {notifier_t::kPrestore, "kPrestore"},
                {notifier_t::kResetTestFailed, "kResetTestFailed"}};

            std::string str = std::to_string(static_cast<uint8_t>(f_value));

            const auto it = notifier2string.find(f_value);
            if (it != notifier2string.end())
            {
                str = it->second;
            }

            LOG_INFO() << "New value of DiagMonitor.Notify for " << quote(name) << " : " << quote(str);
        });
    }

    LOG_INFO() << argc;
    std::string inputtedReason = argc > 1 ? argv[1] : "";
    if (!inputtedReason.empty())
    {
        bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason reason;
        if ("kClear" == inputtedReason)
        {
            reason = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kClear;
        }
        else if ("kReenabled" == inputtedReason)
        {
            reason = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kReenabled;
        }
        else
        {
            LOG_ERROR() << "Invalid init reason: " << quote(inputtedReason);
            return EXIT_FAILURE;
        }

        for (auto& proxyPair : proxies)
        {
            auto& proxy = std::get<0>(proxyPair);
            LOG_INFO() << "Calling initMonitor(" << quote(inputtedReason) << ")";
            proxy->initMonitor(reason);
        }
    }

    LOG_INFO() << c_aralogContext << ": startup complete";

    app.waitForSigterm();

    return app.deinit();
}
