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
/// @brief
/// @copyright DENSO Corporation 2022-2024
/// @author    VRTE StM Team
//=============================================================================

#include "app.hpp"
#include "logging.hpp"

#include "ara/exec/execution_client.h"
#include "ara/nm/networkstate_skeleton.h"

#include <cstdlib>  // EXIT_FAILURE

static constexpr char c_AppName[]       = "/ara-netapp";
static constexpr char c_aralogContext[] = "NMMK";

const ara::core::StringView c_serviceInstanceIdentifier{"60000"};

int main()
{
    CApp app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

    // Reporting Running State to ExM
    if (!ara::exec::ExecutionClient().ReportExecutionState(ara::exec::ExecutionState::kRunning))
    {
        LOG_ERROR() << c_AppName << ": ExecutionState::kRunning FAILED";
        return EXIT_FAILURE;
    }

    using skeleton_t = ara::nm::skeleton::NetworkStateSkeleton;

    // The instance identifiers used by rb_stm are currently defined in
    // stm-aap-state-manager-project-shared-platform/include/bosch/vrte/stm/eh/aracominstanceidentifier.hpp
    ara::com::InstanceIdentifier instance(c_serviceInstanceIdentifier);
    std::unique_ptr<skeleton_t>  skeleton{
        new (std::nothrow) skeleton_t(instance, ara::com::MethodCallProcessingMode::kEventSingleThread)};

    if (!skeleton)
    {
        LOG_FATAL() << "out of memory";
        return EXIT_FAILURE;
    }

    networkStateType currentState{networkStateType::kNoCom};
    networkStateType requestedState{networkStateType::kNoCom};

    skeleton->NetworkCurrentState.RegisterGetHandler([&currentState]() {
        ara::core::Promise<networkStateType> promise;
        networkStateType                     field_data = currentState;
        promise.set_value(field_data);
        return promise.get_future();
    });

    skeleton->NetworkRequestedState.RegisterGetHandler([&requestedState]() {
        ara::core::Promise<networkStateType> promise;
        networkStateType                     field_data = requestedState;
        promise.set_value(field_data);
        return promise.get_future();
    });

    skeleton->NetworkRequestedState.RegisterSetHandler([&currentState, &requestedState](const networkStateType& newState) {
        ara::core::Promise<networkStateType> promise;
        requestedState = newState;
        currentState   = requestedState;
        promise.set_value(newState);
        return promise.get_future();
    });

    skeleton->NetworkCurrentState.Update(currentState);
    skeleton->NetworkRequestedState.Update(requestedState);

    skeleton->OfferService();

    LOG_INFO() << c_aralogContext << ": startup complete";

    app.execUntilSigterm([&skeleton, &currentState]() { skeleton->NetworkCurrentState.Update(currentState); },
                         std::chrono::seconds(2));

    skeleton->StopOfferService();

    return app.deinit();
}
