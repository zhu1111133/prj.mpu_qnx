/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "gtest/gtest.h"

#include "ConnectionId.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
namespace ut
{
// Do not move this test. It must be here, so that Decrement() to be tested first
TEST(IpcUdsShmConnectionId, Decrement)
{
    connection_id::Decrement();

    uint64_t v = connection_id::Next();

    connection_id::Decrement();

    ASSERT_TRUE(connection_id::Next() == v);
}

TEST(IpcUdsShmConnectionId, Next)
{
    const auto first = connection_id::Next();
    const auto second = connection_id::Next();
    ASSERT_EQ(second, first + 1);

    const auto max = std::numeric_limits<std::uint64_t>::max();
    connection_id::Set(max);
    ASSERT_EQ(connection_id::Next(), max);
    ASSERT_EQ(connection_id::Next(), 0);
}

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
