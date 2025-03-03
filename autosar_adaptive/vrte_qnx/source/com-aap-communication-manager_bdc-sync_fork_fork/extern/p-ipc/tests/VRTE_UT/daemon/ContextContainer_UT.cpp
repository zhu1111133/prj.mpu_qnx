//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// File under test
#define private public
#include "pipc/daemon/ContextContainer.hpp"
#undef private

#include "gtest/gtest.h"

using namespace pipc;
using namespace daemon;
using namespace ::testing;

namespace test
{
namespace daemon_ut
{
// clang-format off
/// @defgroup ContextContainer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ContextContainer_UT
///     :id: TS_UT_ContextContainer
///     :status: accepted
///     :tests: SC_PIPC_DAEMON
///     :tags: test_equi_class, test_boundary, test_interface
///
///     **Test Design**
///
///         Scope of this UT is to test the public methods of ContextContainer class. It tests a series of operations, namely:
///
///         - iterators
///         - adding a context
///
///
///     *Test techniques rationale:*
///
///         - **equi class testing** is applicable, different equi classes for different public methods of the class are identified.
///         - **boundary testing method** is applicable, different superior and inferior limits are checked.
///         - **requirement based method** is not applicable, the requirements are tested in COM.
///         - **interface testing** is applicable, different public methods of the class are asserted for their return values.
///
///
///     .. doxygengroup:: UT_Daemon_ContextContainer_Test_Cases
///        :project: PIPC
///
/// @endverbatim
// clang-format on
class ContextContainer_UT : public ::testing::Test
{
public:
    using Permission = utils::Permission;

    static constexpr int MAX_CONTEX_ENTRIES{16};

    ContextContainer_UT()
    {
    }
    /** @brief Unit Under Test. */
    ContextContainer<MAX_CONTEX_ENTRIES> contexts;
};

// clang-format off
/// @addtogroup UT_Daemon_ContextContainer_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test context add.**
///
/// **Test Steps**
///     #. Add maximum number of context.
///     #. Add a duplicate.
///     #. Add one more context.
///
/// **Expected Result:**
///     #. Container returns ContextReturnCode::kOk until it gets full.
///     #. Container returns ContextReturnCode::kAlreadyPresent if there is a duplicate.
///     #. Container returns ContextReturnCode::kContainerFull if there is no more space.
///
/// @endverbatim
// clang-format on
TEST_F(ContextContainer_UT, add)
{
    ProcSocketEntry procEntryes[MAX_CONTEX_ENTRIES + 1];

    for (size_t i = 0U; i < MAX_CONTEX_ENTRIES; i++)
    {
        EXPECT_EQ(contexts.add(&procEntryes[i], nullptr, nullptr), ContextReturnCode::kOk);
    }

    EXPECT_EQ(contexts.add(&procEntryes[0], nullptr, nullptr), ContextReturnCode::kAlreadyPresent);
    EXPECT_EQ(contexts.add(&procEntryes[MAX_CONTEX_ENTRIES], nullptr, nullptr), ContextReturnCode::kContainerFull);
}

// clang-format off
/// @addtogroup UT_Daemon_ContextContainer_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test interator.**
///
/// **Test Steps**
///     #. Iterate over the context container.
///
/// **Expected Result:**
///     #. All entries are free.
///
/// @endverbatim
// clang-format on
TEST_F(ContextContainer_UT, iterators)
{
    for (auto& entry : contexts)
    {
        EXPECT_EQ(entry.isFree, true);
    }
}

// clang-format off
/// @addtogroup UT_Daemon_ContextContainer_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test const interator.**
///
/// **Test Steps**
///     #. Iterate over the context container.
///
/// **Expected Result:**
///     #. All entries are free.
///
/// @endverbatim
// clang-format on
TEST_F(ContextContainer_UT, constIterators)
{
    const ContextContainer<MAX_CONTEX_ENTRIES> container;
    for (const auto& entry : container)
    {
        EXPECT_EQ(entry.isFree, true);
    }
}

} // namespace daemon_ut
} // namespace test
