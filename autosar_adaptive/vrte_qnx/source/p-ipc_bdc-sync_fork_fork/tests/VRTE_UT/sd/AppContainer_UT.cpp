//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit under Test
#include "AppContainer.hpp"

#include <gtest/gtest.h>

using namespace pipc::sd;
using namespace ::testing;

namespace test
{
namespace sd_ut
{
// clang-format off    
/// @defgroup AppContainer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: AppContainer_UT
///     :id: TS_UT_AppContainer
///     :status: accepted
///     :tests: SC_PIPC_SD
///     :tags: test_interface, test_equi_class
///
///     **Test Design**
///         The main scope of this test is to check AppContainer's public class functions.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, different states for different public methods are tested.
///         - **boundary testing** is not applicable, no superior nor inferior limits are involved.
///         - **requirement based testing** is not applicable, requirements are not present, but they are tested in COM.
///         - **interface testing** applicable, the public functions of AppContainer class are tested.
///
///     **Extended test techniques rationale**
///         - AppEntry* pipc::sd::AppContainer::at(size_t idx)
///             - equivalence classes testing: applicable, two indexes are used that have different internal states
///             - interface testing: applicable, *at* is a public function of the AppContainer class and its return value is being tested
///
///     .. doxygengroup:: AppContainer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class AppContainer_UT : public ::testing::Test
{
public:
    /** @brief Test AppContainer. */
    AppContainer testAppContainer{};
};

// clang-format off
/// @addtogroup AppContainer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the at function.**
///
/// **Test Steps**
///     #. Call testAppContainer.begin() and set the first entry state to kUsed.
///     #. Call at with its parameter set to 0.
///     #. Call at with its parameter set to 1.
///
/// **Expected Result:**
///     #. at returns the first element and its entry state is kUsed.
///     #. at returns the second element and its entry state is kFree.
///
/// @endverbatim
// clang-format on
TEST_F(AppContainer_UT, TestAtFunction)
{
    testAppContainer.begin()->state = AppEntry::EntryState::kUsed;
    EXPECT_EQ(testAppContainer.at(0)->state, AppEntry::EntryState::kUsed);
    EXPECT_EQ(testAppContainer.at(1)->state, AppEntry::EntryState::kFree);
}

} // namespace sd_ut
} // namespace test