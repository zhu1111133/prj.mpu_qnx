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

// Mockins

// Unit under Test
#define private public
#define protected public
#include "pipc/rte/App.hpp"
#undef private
#undef protected

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte;

namespace test
{
namespace rte_ut
{
/// @defgroup App_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: App_UT
///     :id: TS_UT_App
///     :status: accepted
///     :tests: SC_PIPC_RTE
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking the construction and the destruction of the rte App object.
///         It contains a single test that creates the object, involving the call of the constructor
///         and of the destructor of the class. The creation of the object involves the registration
///         and the deregistration.
///
///     *Test techniques rationale*
///
///         - **equi class testing**: not applicable. The object is being created without additional parameters.
///         - **boundary testing**: not applicable. No values are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The creation of the object is happening, thus constructor and destructor are invoked.
///
///     .. doxygengroup:: App_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class App_UT : public ::testing::Test
{
public:
    /** @brief Test Class for App. */
    class MockApp
    {
    public:
        MockApp()
        {
            EXPECT_CALL(*this, doRegistration());
            EXPECT_CALL(*this, doUnregistration());
        }

    protected:
        MOCK_METHOD0(doRegistration, void());
        MOCK_METHOD0(doUnregistration, void());
    };
};

/// @addtogroup App_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Construction and destruction of an app.**
///
/// **Test Steps**
///     #. Create the app. This will involve:
///         #. The invocation of the app constructor. This involves:
///             #. The registration of the app
///             #. After this, the deregistration of the app
///
///         #. The invocation of the app destructor, further, after the block is left.
///
/// **Expected Result**
///     #. The constructor and the destructor of the app works as intended. 
///
/// @endverbatim
TEST_F(App_UT, Construction_Destruction)
{
    rte::App<MockApp> app;
}

} // namespace rte_ut
} // namespace test
