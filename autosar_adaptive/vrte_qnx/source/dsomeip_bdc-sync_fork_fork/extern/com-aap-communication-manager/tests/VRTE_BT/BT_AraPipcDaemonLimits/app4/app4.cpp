//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Definitions.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "com/testing/bt/arapipcdaemonlimits/imethodapp_proxy.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

std::unique_ptr<TestControllerProxyImpl> controllerProxy1;

#include "gtest/gtest.h"
#include <atomic>
#include <chrono>
#include <memory>
#include <thread>

#define APP_NAME "/app4" /* unique identifier */
pipc::utils::Semaphore sem{0, false};
using namespace com::testing::bt::arapipcdaemonlimits::proxy;
using namespace com::testing::bt::arapipcdaemonlimits;

namespace tests
{
namespace binarytests
{
namespace bt_arapipcdaemonlimits
{
class BT_AraPipcDaemonLimits : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::Runtime::GetInstance(APP_NAME);
        controllerProxy1 = GetProxy<TestControllerProxyImpl>(testControllerInstance);
        if (controllerProxy1 == nullptr)
        {
            std::cerr << "Could not find test controller proxy for app4!" << std::endl;
            std::abort();
        }
    }

    static void TearDownTestSuite()
    {
        controllerProxy1.reset();
    }

public:
};

/// @page BT_AraPipcDaemonLimits_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Register more than the maximum number of users for single provider on SOMEIP deployment**
///
/// **Test Steps**
///
///  1. Request the test controller to start offering.
///  2. Call StartFindStartService and retrieve the handle for proxy creation. FindServiceHandler is called with an
///  empty ServiceHandleContainer on the first call due to a known limitation.
///  3. Create PIPC_MAX_USERS_PER_PROVIDER and check their method call results.
///  4. Create the PIPC_MAX_USERS_PER_PROVIDER + 1st proxy.
///  5. Check that the last proxy receives an error when performing the method call.
///
/// **Expected Result**
///  1. The PIPC_MAX_USERS_PER_PROVIDER+1st user should not be able to register.
///  2. The pipc::sd::AppContainer should be freed and the method call should return the ComErrc::kNetworkBindingFailure
///  error code.
///
/// @endverbatim
/// @}

TEST_F(BT_AraPipcDaemonLimits, MaxUsersPerProvider_SomeIP)
{
    std::deque<std::unique_ptr<IMethodAppProxy>> apps;

    auto serviceOffered = controllerProxy1->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::OfferService{});
    ASSERT_TRUE(serviceOffered.index() == TestControllerMsgs::kOk);

    IMethodAppProxy::HandleType handle{com::DeploymentType::SOME_IP, 0, 0, 0};

    IMethodAppProxy::StartFindService(
        [&](ara::com::ServiceHandleContainer<typename IMethodAppProxy::HandleType> handles,
            ara::com::FindServiceHandle) {
            if (handles.size() > 0)
            {
                handle = handles[0];
                sem.post();
            }
        },
        app4SomeipInstanceSpecifier);

    ASSERT_TRUE(sem.waitFor(timeout));

    for (std::size_t i = 0; i < pipc::PIPC_MAX_USERS_PER_PROVIDER; ++i)
    {
        std::unique_ptr<IMethodAppProxy> proxy(new IMethodAppProxy(handle));
        auto out = proxy->inOut(DataMessage{});
        auto res = out.GetResult();
        EXPECT_TRUE(res.HasValue());
        EXPECT_TRUE(res.Value().outData.data.size() > 0);
        apps.push_back(std::move(proxy));
    }

    IMethodAppProxy proxy(handle);

    auto out = proxy.inOut(DataMessage{});
    auto res = out.GetResult();
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), ara::com::ComErrc::kNetworkBindingFailure);
}

} // namespace bt_arapipcdaemonlimits
} // namespace binarytests
} // namespace tests
