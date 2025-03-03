/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_S2S_DEFINITIONS_HPP
#define BT_S2S_DEFINITIONS_HPP

#include "ara/com/types.h"

const ara::com::InstanceIdentifier skeletonInstance("19");
const ara::com::InstanceIdentifier proxyInstance("20");

enum RequestType : uint8_t
{
    kGetLatestU8          = 1,
    kGetLatestU32         = 2,
    kGetLatestI16         = 3,
    kGetLatestI32         = 4,
    kGetLatestStruct      = 5,
    kGetLatestArray       = 6,
    kGetLatestStructE2E   = 7,
    kGetSMState           = 8,
    kGetE2EStatus         = 9,
    kGetSMStateFromNonE2E = 10
};

#endif
