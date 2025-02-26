//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef SD_UT_COMMON_HPP
#define SD_UT_COMMON_HPP

// Mockins
// Error callback first
#include "mockins/pipc/utils/extern/ErrorHandler.hpp"
// Then MsgDispatcher
#include "mockins/pipc/network/Listener.hpp"
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/proc_reg/Client_Static.hpp"
#include "mockins/pipc/sd/ProcConnectionListener.hpp"
#include "mockins/pipc/sd/SdThreadPool.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"
#include "mockins/pipc/transport/Runtime.hpp"
#include "mockins/pipc/utils/FastSemaphore.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IApp.hpp"

// Other includes
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace pipc::pimp;

namespace test
{
namespace sd_ut
{
template<typename RetType, typename ListType, typename KeyType>
RetType* findEntry(ListType& entryList, const KeyType& key)
{
    RetType* entry = entryList.find(key);
    if (entry == nullptr)
    {
        entry = entryList.end();
    }
    return entry;
}

} // namespace sd_ut
} // namespace test

#endif
