//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
// clang-format off
/// @defgroup ProcEntryPair_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcEntryPair_UT
///     :id: TS_UT_ProcEntryPair
///     :status: accepted
///     :tests: SC_PIPC_DAEMON
///     :tags: test_equi_class, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the rpc ProcEntryPair struct. It tests the equality operator of the struct, under different cases.
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the class. See extended rationale for more details.
///         - **boundary testing**: not applicable. No superior nor inferior limits are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///     *Extended test techniques rationale*
///
///     - bool pipc::daemon::ProcEntryPair::operator==(const pipc::daemon::ProcEntryPair \&other)
///         - equi class testing: applicable. Identified equi classes:
///             - the current object is equal to other
///             - the current object is not equal to other
///
///           In this UT, all the equi classes above are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are tested.
///         - interface testing: applicable. The method's return value is being asserted.
///
///
///     .. doxygengroup:: ProcEntryPair_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class ProcEntryPair_UT : public ::testing::Test
{
public:
    ProcEntryPair_UT()
    {
    }
};
// clang-format off
/// @addtogroup ProcEntryPair_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check whether the equal operator works as expected.**
///
/// **Test Steps**
///     #. Create 2 proc entries.
///     #. Create 2 pairs with the 2 entries: first containing the proc entry 0 and 1, the second containing proc entry 1 and 0.
///     #. Create one more pair containing the second entry and the third entry. Now compare the third pair with the second pair, expect that they differ.
///
/// **Expected Result:**
///     #. The equal operator for the proc entry pairs works as intended:
///         #. If the 2 pairs contain the same entries then the operator returns true (regardless of their order)
///         #. Otherwise, it returns false.
///
/// @endverbatim
// clang-format on
TEST_F(ProcEntryPair_UT, EqualOperator)
{
    ProcEntry entry0;
    ProcEntry entry1;
    ProcEntryPair pair0{&entry0, &entry1};
    ProcEntryPair pair1{&entry1, &entry0};

    ASSERT_EQ(pair0, pair1);

    ProcEntry entry2;
    ProcEntryPair pair2{&entry1, &entry2};

    // now test for inequality
    ASSERT_FALSE(pair1 == pair2);
}
} // namespace daemon_ut
} // namespace test
