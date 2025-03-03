//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//=============================================================================

#include "app.hpp"
#include "aracomutils.hpp"
#include "stringutils.hpp"

// Proxies
#include "ara/sm/default_fg/triggerinout_statedefaultfg_proxy.h"
#include "ara/sm/machine_state/triggerinout_statemachinestate_proxy.h"
#include "ara/sm/updatefg/triggerinout_stateupdatefg_proxy.h"

#include <algorithm>
#include <cstdlib>  // EXIT_FAILURE
#include <memory>
#include <string>

static constexpr char c_AppName[]       = "/FunctionGroupProxy";
static constexpr char c_aralogContext[] = "FGP";

/// @brief Perform parallel state change requests on function group triggerinout triggers.
/// 
/// Usage: FunctionGroupProxy DefaultFG;On UpdateFG;Off
///        This will spawn two threads requesting state changes for DefaultFG and UpdateFG.
///
/// @param argc     Number of arguments
/// @param argv     Arguments
/// @return         0 on success
int main(int argc, const char** argv)
{
    CApp app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    LOG_INFO() << "ConnectSync<ara::sm::default_fg::proxy::TriggerInOut_StateDefaultFGProxy>()";
    auto defaultFgProxy = ConnectSync<ara::sm::default_fg::proxy::TriggerInOut_StateDefaultFGProxy>(ara::com::InstanceIdentifier::Any);

    LOG_INFO() << "ConnectSync<ara::sm::machine_state::proxy::TriggerInOut_StateMachineStateProxy>()";
    auto machineFgProxy = ConnectSync<ara::sm::machine_state::proxy::TriggerInOut_StateMachineStateProxy>(ara::com::InstanceIdentifier::Any);

    LOG_INFO() << "ConnectSync<ara::sm::update_fg::proxy::TriggerInOut_StateMachineStateProxy>()";
    auto updateFgProxy = ConnectSync<ara::sm::updatefg::proxy::TriggerInOut_StateUpdateFgProxy>(ara::com::InstanceIdentifier::Any);

    Subscribe<ara::sm::default_fg::proxy::fields::Notifier, ara::sm::FunctionGroupStateResultType>(
        defaultFgProxy->Notifier, [](const ara::sm::FunctionGroupStateResultType& t_value) {
            LOG_INFO() << "DefaultFG: Notifier received (FGStateinResult: " << quote(ToStdString(t_value.FGStateinResult))
                       << ", FGError: " << static_cast<int>(t_value.FGError) << ")";
        });

    Subscribe<ara::sm::machine_state::proxy::fields::Notifier, ara::sm::FunctionGroupStateResultType>(
        machineFgProxy->Notifier, [](const ara::sm::FunctionGroupStateResultType& t_value) {
            LOG_INFO() << "MachineFG: Notifier received (FGStateinResult: " << quote(ToStdString(t_value.FGStateinResult))
                       << ", FGError: " << static_cast<int>(t_value.FGError) << ")";
        });

    Subscribe<ara::sm::updatefg::proxy::fields::Notifier, ara::sm::FunctionGroupStateResultType>(
        updateFgProxy->Notifier, [](const ara::sm::FunctionGroupStateResultType& t_value) {
            LOG_INFO() << "UpdateFG: Notifier received (FGStateinResult: " << quote(ToStdString(t_value.FGStateinResult))
                       << ", FGError: " << static_cast<int>(t_value.FGError) << ")";
        });

    // perform state change requests
    std::vector<std::thread> threads;
    for (int i = 1; i < argc; ++i)
    {
        auto request = SplitString(std::string(argv[i]), ';');
        if (request.size() == 2)
        {
            auto fgName = request[0];

            // Make lower
            std::transform(fgName.begin(), fgName.end(), fgName.begin(), [](unsigned char c){ return std::tolower(c); });

            if ("defaultfg" == fgName)
            {
                threads.push_back(std::thread([&] { defaultFgProxy->Trigger.Set(request[1]); }));
            }
            else if ("machinefg" == fgName)
            {
                threads.push_back(std::thread([&] { machineFgProxy->Trigger.Set(request[1]); }));
            }
            else if ("updatefg" == fgName)
            {
                threads.push_back(std::thread([&] { updateFgProxy->Trigger.Set(request[1]); }));
            }
            else
            {
                LOG_ERROR() << "Unknown function group: \"" << fgName << "\"";
            }
        }
        else
        {
            LOG_ERROR() << "Invalid function group state change request: \"" << argv[i] << "\"";
        }
    }

    for (auto& thread : threads)
    {
        thread.join();
    }

    machineFgProxy->Notifier.Unsubscribe();
    defaultFgProxy->Notifier.Unsubscribe();
    updateFgProxy->Notifier.Unsubscribe();

    return app.deinit();
}
