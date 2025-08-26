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
#include "StandaloneRuntime.cpp"
#undef private
#undef protected

// Regular includes
#include "mocks/pipc/rte/Mock_IApp.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte;

namespace test
{
namespace rte_ut
{
/// @defgroup StandaloneRuntime_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: StandaloneRuntime_UT
///     :id: TS_UT_StandaloneRuntime
///     :status: accepted
///     :tests: SC_PIPC_RTE
///     :tags: test_equi_class, test_interface
///
///
///     **Test design**
///
///         This test is about checking the public methods of the StandaloneRuntime class, namely:
///
///         - getting the dispatcher
///         - registering a provider and a user
///         - unregistration of a provider or a user
///         - start and stop offering
///         - getting the node ID
///
///     *Test techniques rationale*
///
///         - **equi class testing**: not applicable. Just the mocked methods of the interface are being tested.
///         - **boundary testing**: not applicable. No limits are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The return codes and values of the methods are being asserted.
///
///     .. doxygengroup:: StandaloneRuntime_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class StandaloneRuntime_UT : public ::testing::Test
{
public:
    StandaloneRuntime_UT()
    {
    }

    /** @brief Test app. */
    mock::Mock_IApp app;

    /** @brief Unit under Test. */
    StandaloneRuntime& runtime{StandaloneRuntime::GetInstance(42)};
};

/// @addtogroup StandaloneRuntime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Checking getDispatcher method.**
///
/// **Test Steps**
///     #. Call getDispatcher on the current runtime.
///
/// **Expected Result**
///     #. Expectation is that getDispatcher works accordingly.
///
/// @endverbatim
TEST_F(StandaloneRuntime_UT, getDispatcher)
{
    static_cast<void>(runtime.getDispatcher());
}

/// @addtogroup StandaloneRuntime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Registering a provider on an already initialised application.**
///
/// **Test Steps**
///     #. Initialise the application.
///     #. Register the provider on the application.
///
/// **Expected Result**
///     #. Expectation is that for an already initialised application, registering a provider works accordingly.
///
/// @endverbatim
TEST_F(StandaloneRuntime_UT, registerProvider)
{
    EXPECT_CALL(app, init(true));
    ASSERT_EQ(runtime.registerProvider(app), ReturnCode::kOk);
}

/// @addtogroup StandaloneRuntime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Registering a new user to the active app.**
///
/// **Test Steps**
///     #. Initialise the application.
///     #. Register the new user to the application.
///
/// **Expected Result**
///     #. Expectation is that for an already initialised application, registering a new user works accordingly.
///
/// @endverbatim
TEST_F(StandaloneRuntime_UT, registerUser)
{
    EXPECT_CALL(app, init(true));
    ASSERT_EQ(runtime.registerUser(app), ReturnCode::kOk);
}

/// @addtogroup StandaloneRuntime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Unregistering an already registered provider from the active app.**
///
/// **Test Steps**
///     #. Unregister the already registered provider from the active application.
///
/// **Expected Result**
///     #. Expectation is that for an already initialised application, unregistering an already registered
///        provider works accordingly.
///
/// @endverbatim
TEST_F(StandaloneRuntime_UT, unregisterProvider)
{
    runtime.unregisterProvider(app);
}

/// @addtogroup StandaloneRuntime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Unregistering an already registered user from the active app.**
///
/// **Test Steps**
///     #. Unregister the already registered user from the active application.
///
/// **Expected Result**
///     #. Expectation is that for an already initialised application, unregistering an already registered
///        user works accordingly.
///
/// @endverbatim
TEST_F(StandaloneRuntime_UT, unregisterUser)
{
    runtime.unregisterUser(app);
}

/// @addtogroup StandaloneRuntime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Start offering on the active app.**
///
/// **Test Steps**
///     #. Start offering.
///
/// **Expected Result**
///     #. Expectation is that for an already initialised application, offering service works accordingly.
///
/// @endverbatim
TEST_F(StandaloneRuntime_UT, startOffer)
{
    runtime.startOffer(app);
}

/// @addtogroup StandaloneRuntime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Stop offering on the active app.**
///
/// **Test Steps**
///     #. Stop offering.
///
/// **Expected Result**
///     #. Expectation is that for an already initialised application, stop offering service works accordingly.
///
/// @endverbatim
TEST_F(StandaloneRuntime_UT, stopOffer)
{
    runtime.stopOffer(app);
}

/// @addtogroup StandaloneRuntime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Checking the node ID of the runtime.**
///
/// **Test Steps**
///     #. Get the node ID of the runtime.
///
/// **Expected Result**
///     #. Expectation is that the node ID of the current runtime is set to 42 in this case.
///
/// @endverbatim
TEST_F(StandaloneRuntime_UT, getNodeId)
{
    ASSERT_EQ(runtime.getNodeId(), 42);
}

} // namespace rte_ut
} // namespace test
