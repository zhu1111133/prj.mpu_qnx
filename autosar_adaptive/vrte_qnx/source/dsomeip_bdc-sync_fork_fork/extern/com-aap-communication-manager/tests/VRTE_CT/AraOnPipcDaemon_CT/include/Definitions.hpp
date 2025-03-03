//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef CT_ARAONPIPCDAEMON_DEFINITIONS_HPP
#define CT_ARAONPIPCDAEMON_DEFINITIONS_HPP

#include "com/testing/ct/araonpipcdaemon/servicea_common.h"
#include "com/testing/ct/araonpipcdaemon/servicea_mapping.h"

#include <cstdint>
#include <string>

namespace com
{
namespace testing
{
namespace ct
{
namespace araonpipcdaemon
{

constexpr uint64_t APP1_UID{122};
constexpr uint64_t SERVICE_A_INTERFACE_ID{22};
constexpr uint64_t SERVICE_A_INSTANCE_ID_1{20};
constexpr uint64_t SERVICE_A_INSTANCE_ID_2{21};
const std::string SERVICE_A_INSTANCE_IDENTIFIER_1{"ipc:20:22"};
const std::string SERVICE_A_INSTANCE_IDENTIFIER_2{"ipc:21:22"};
const std::string SERVICE_A_EVENT_A_NAME{"EventA"};

static ::com::config::implicit::ProvidedServiceInstance
    ServiceA_ProvidedImplicitServiceInstances{&(GetServiceAServiceIntfCfg()), 0U};

struct AraOnPipcDaemon_CT_TestRequiredComponentGranted_Params
{
    uint64_t interfaceId;
    InstanceId instanceId;
    InstanceIdentifier instanceIdentifier;
    const ::com::config::implicit::ProvidedServiceInstance& providedServiceInstance;
    std::string eventName;
    bool granted;
} params[] = {
    {SERVICE_A_INTERFACE_ID,
     SERVICE_A_INSTANCE_ID_1,
     InstanceIdentifier{SERVICE_A_INSTANCE_IDENTIFIER_1},
     ServiceA_ProvidedImplicitServiceInstances,
     SERVICE_A_EVENT_A_NAME,
     true},
    {SERVICE_A_INTERFACE_ID,
     SERVICE_A_INSTANCE_ID_2,
     InstanceIdentifier{SERVICE_A_INSTANCE_IDENTIFIER_2},
     ServiceA_ProvidedImplicitServiceInstances,
     SERVICE_A_EVENT_A_NAME,
     true},
    {SERVICE_A_INTERFACE_ID,
     SERVICE_A_INSTANCE_ID_1,
     InstanceIdentifier{SERVICE_A_INSTANCE_IDENTIFIER_1},
     ServiceA_ProvidedImplicitServiceInstances,
     SERVICE_A_EVENT_A_NAME,
     false},
    {SERVICE_A_INTERFACE_ID,
     SERVICE_A_INSTANCE_ID_2,
     InstanceIdentifier{SERVICE_A_INSTANCE_IDENTIFIER_2},
     ServiceA_ProvidedImplicitServiceInstances,
     SERVICE_A_EVENT_A_NAME,
     false},
};

} // namespace araonpipcdaemon
} // namespace ct
} // namespace testing
} // namespace com

#endif
