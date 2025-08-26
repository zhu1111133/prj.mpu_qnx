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

#ifndef BT_LISTENER_THREADPOOL_DEFINITIONS_HPP
#define BT_LISTENER_THREADPOOL_DEFINITIONS_HPP

#include "ara/com/types.h"

ara::com::InstanceIdentifier app3SkeletonInstance1("ipc:100");
ara::com::InstanceIdentifier app3SkeletonInstance2("ipc:101");
ara::com::InstanceIdentifier app3SkeletonInstance3("ipc:102");
ara::com::InstanceIdentifier skeletonIPCInstances[3] = {app3SkeletonInstance1,
                                                        app3SkeletonInstance2,
                                                        app3SkeletonInstance3};
ara::com::InstanceIdentifier app1SkeletonInstance1("SOMEIP:103");
ara::com::InstanceIdentifier app1SkeletonInstance2("SOMEIP:104");
ara::com::InstanceIdentifier skeletonSOMEIPInstances[2] = {app1SkeletonInstance1, app1SkeletonInstance2};

#endif