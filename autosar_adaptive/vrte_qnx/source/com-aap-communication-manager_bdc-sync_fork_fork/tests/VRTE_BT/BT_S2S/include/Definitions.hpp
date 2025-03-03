//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BT_S2S_DEFINITIONS_HPP
#define BT_S2S_DEFINITIONS_HPP

#include "ara/com/types.h"

const ara::com::InstanceIdentifier skeletonInstance("SOMEIP:19");
const ara::com::InstanceIdentifier proxyInstance("SOMEIP:20");

enum ScapyRequest : uint8_t
{
    kGetLatestU8            = 1,
    kGetLatestU32           = 2,
    kGetLatestI16           = 3,
    kGetLatestI32           = 4,
    kGetLatestStruct        = 5,
    kGetLatestArray         = 6,
    kGetLatestStructE2E     = 7,
    kGetLatestEnum          = 8,
    kGetSMState             = 9,
    kGetE2EStatus           = 10,
    kGetSMStateFromNonE2E   = 11,
    kGetE2EStatusFromNonE2E = 12
};

#endif
