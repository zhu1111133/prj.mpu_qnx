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

ara::com::InstanceIdentifier app3SkeletonInstance1("100");
ara::com::InstanceIdentifier app3SkeletonInstance2("101");
ara::com::InstanceIdentifier app3SkeletonInstance3("102");
ara::com::InstanceIdentifier skeletonIPCInstances[3] = {app3SkeletonInstance1,
                                                        app3SkeletonInstance2,
                                                        app3SkeletonInstance3};
#endif