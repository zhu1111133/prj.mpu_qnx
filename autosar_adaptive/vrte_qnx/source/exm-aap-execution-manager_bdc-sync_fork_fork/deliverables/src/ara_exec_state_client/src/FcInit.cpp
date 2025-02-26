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
/// @file      FcInit.cpp
/// @brief     Declaration/Definition of FcInit
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author    Alin Dumitrovici
//====================================================================================

#include <cstdio>
#include "log/Log.hpp"
#include "log/Logger.hpp"
#include "ara_exec_state_client/FcInit.hpp"
#include "ara_exec_state_client/MemoryPool.hpp"
#include <ara/core/initialization.h>

extern "C" void ara_core_fcinit(ara::core::Vector<ara::core::String>* features, ara::core::Result<ara::core::InitializationStatus>* result)
{
    ara::core::Vector<ara::core::String> needed{};

    printf("exm-stateclient-lib: init invoked \n");

    if (features == nullptr || result == nullptr)
    {
        printf("exm-stateclient-lib: init failed features or result is null \n");
        return;
    }

    ara::exec::InitAraExecStateClientMemoryPool();

    features->push_back(ara::core::String("librb-ara-exec-state-client"));
    *result = ara::core::Result<ara::core::InitializationStatus>{ara::core::InitializationStatus::DONE};

    printf("exm-stateclient-lib: init done \n");
}

extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result)
{
    printf("exm-stateclient-lib: deinit invoked \n");

    if (result == nullptr)
    {
        printf("exm-stateclient-lib: deinit failed result is null \n");
        return;
    }

    ara::exec::DeInitAraExecStateClientMemoryPool();
    *result = ara::core::Result<void>::FromValue();

    printf("exm-stateclient-lib: deinit done \n");
}
