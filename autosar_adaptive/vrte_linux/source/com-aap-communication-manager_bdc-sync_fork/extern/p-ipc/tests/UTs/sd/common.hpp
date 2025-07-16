/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef SD_UT_COMMON_HPP
#define SD_UT_COMMON_HPP

// Mockins
// Error callback first
#include "mockins/pipc/utils/ErrorHandler.hpp"
// Then MsgDispatcher
#include "mockins/pipc/transport/MsgDispatcher.hpp"
#include "mockins/pipc/transport/Runtime.hpp"
//
#include "mockins/pipc/network/Listener.hpp"
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/proc_reg/Client_Static.hpp"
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
