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
/// @file      Psc_FcInit.cpp
/// @brief     Declaration/Definition of Psc_FcInit
/// @author    Alin Dumitrovici
//====================================================================================

#include "exm/psc/Psc_FcInit.hpp"
#include "exm/psc/MemoryPool.hpp"
#include <cstdio>

extern "C" void ara_core_fcinit(ara::core::Vector<ara::core::String>* features, ara::core::Result<ara::core::InitializationStatus>* result)
{
    ara::core::Vector<ara::core::String> needed{};

    printf("xaap-processstate-client: init invoked \n");

    if (features == nullptr || result == nullptr)
    {
        printf("xaap-processstate-client: init failed features or result is null \n");
        return;
    }

    exm::psc::InitPscMemoryPool();

    features->push_back(ara::core::String("libxaap-processstate-client"));
    *result = ara::core::Result<ara::core::InitializationStatus>{ara::core::InitializationStatus::DONE};

    printf("xaap-processstate-client: init done \n");
}

extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result)
{
    printf("xaap-processstate-client: deinit invoked \n");

    if (result == nullptr)
    {
        printf("xaap-processstate-client: deinit failed result is null \n");
        return;
    }

    exm::psc::DeInitPscMemoryPool();

    *result = ara::core::Result<void>::FromValue();

    printf("xaap-processstate-client: deinit done \n");
}
