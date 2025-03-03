//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024 ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BT_IAM_DISABLED_DEFINITIONS_HPP
#define BT_IAM_DISABLED_DEFINITIONS_HPP

#include "ara/com/types.h"
#include "binding_pipc/ProviderId.hpp"

ara::com::InstanceIdentifier testEventOfferGrantedInstance("ipc:802");
ara::com::InstanceIdentifier testEventNotOfferGrantedInstance("ipc:803");
ara::com::InstanceIdentifier testEventMixedInstance("ipc:804");
ara::com::InstanceIdentifier testMethodsMixedInstance("ipc:805");
ara::com::InstanceIdentifier testFieldsMixedInstance("ipc:806");
ara::com::InstanceIdentifier testEventFindGrantedInstance_01("ipc:807");
ara::com::InstanceIdentifier testEventFindGrantedInstance_02("ipc:808");
ara::com::InstanceIdentifier testEventFindGrantedInstance_03("ipc:809");
ara::com::InstanceIdentifier testEventNotFindGrantedInstance("ipc:810");
ara::com::InstanceIdentifier testDummyInterfaceInstance("1337");

auto fakeProviderId = static_cast<pipc::session::ProviderId>(
    com::binding_pipc::IpcProviderId{static_cast<uint16_t>(12U),
                                     static_cast<uint16_t>(811U),
                                     static_cast<uint16_t>(228U | 0x8000U), // Component id not relevant
                                     static_cast<uint8_t>(1U)});

#endif
