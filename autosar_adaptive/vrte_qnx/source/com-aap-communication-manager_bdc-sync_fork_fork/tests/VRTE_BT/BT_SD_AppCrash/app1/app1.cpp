//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/runtime.h"
#include "com/testing/bt/ipc/testmethods_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <chrono>

#define APP_NAME "/app1" /* unique identifier */
using namespace com::testing::bt::ipc::proxy;

namespace tests
{
namespace binarytests
{
namespace bt_sd_app_crash
{
/// @page BT_SD_AppCrash_Tests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_SD_AppCrash
///     :id: TS_BT_SD_AppCrash
///     :status: accepted
///     :tests: SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_fault_inj
///
///     **Test Scope**
///
///         Testing of the SD server with crashing apps.
///
///     **Test Design**
///
///         A arapipcd daemon is started with two applications. One offers a
///         service, while the other consumes it. Then the offering service is
///         killed to simulate a crash and the following behavior is observed.
///
///     .. doxygenpage:: BT_SD_AppCrash_Test_Cases
///         :project: VRTE
///
/// @endverbatim
/// @}
class BT_SD_AppCrash : public testing::Test
{
public:
};

/// @page BT_SD_AppCrash_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that arapipcd allows reconnect of crashed app**
///
/// **Test Steps:**
///
///  1. Call StartFindService() with a callback that will check the number of
///     found handles.
///  2. Wait until the callback was called with 1 handle.
///  3. Notify the Pytatoo script to kill the other app.
///  4. Wait until the callback was called with 0 handle.
///  5. Wait until the callback was called with 1 handle.
///  6. Call StopFindService().
///
/// **Expected Result:**
///
///  1. The callback supplied to StartFindService() is executed as specified
///     above.
///
/// @endverbatim
/// @}
TEST_F(BT_SD_AppCrash, ReconnectAfterCrash)
{
    ara::Runtime::GetInstance(APP_NAME);

    pipc::utils::Semaphore sem{0, false};
    size_t expectedHandlesSize = 1;

    auto handle = TestMethodsProxy::StartFindService(
        [&](ara::com::ServiceHandleContainer<TestMethodsProxy::HandleType> handles, ara::com::FindServiceHandle) {
            // At the beginning we might get 0 handles because app2 is not connected, yet
            if (expectedHandlesSize == 1 && handles.size() == 0)
            {
                return;
            }

            EXPECT_EQ(handles.size(), expectedHandlesSize);
            expectedHandlesSize = expectedHandlesSize == 1 ? 0 : 1;
            sem.post();
        },
        app1app2InstanceIdentifier);
    ASSERT_TRUE(handle.HasValue());

    // Wait until the other app was found offering
    ASSERT_TRUE(sem.waitFor(10s));

    // Notify Pytatoo that the other app shall be killed
    std::cout << "Kill the other app now." << std::endl;

    // Wait until 0 handles were reported
    ASSERT_TRUE(sem.waitFor(10s));

    // Wait until the other app was found offering
    ASSERT_TRUE(sem.waitFor(10s));

    TestMethodsProxy::StopFindService(handle.Value());
}

} // namespace bt_sd_app_crash
} // namespace binarytests
} // namespace tests
