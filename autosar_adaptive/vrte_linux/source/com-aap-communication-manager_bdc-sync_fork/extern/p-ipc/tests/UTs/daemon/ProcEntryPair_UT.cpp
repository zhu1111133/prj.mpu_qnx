#include "mockins/pipc/network/Listener.hpp"
#include "mockins/pipc/network/Socket.hpp"

// Unit under test
#include "pipc/daemon/ProcEntryPair.hpp"

#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace daemon;
using namespace ::testing;

namespace test
{
namespace daemon_ut
{
/**
 * @brief Basic function test.
 */
class ProcEntryPair_UT : public ::testing::Test
{
public:
    ProcEntryPair_UT()
    {
    }
};

/**
 * @test Check whether the equal operator works as expected.
 */
TEST_F(ProcEntryPair_UT, EqualOperator)
{
    ProcEntry entry0;
    ProcEntry entry1;
    ProcEntryPair pair0{&entry0, &entry1};
    ProcEntryPair pair1{&entry1, &entry0};

    ASSERT_EQ(pair0, pair1);
}
} // namespace daemon_ut
} // namespace test
