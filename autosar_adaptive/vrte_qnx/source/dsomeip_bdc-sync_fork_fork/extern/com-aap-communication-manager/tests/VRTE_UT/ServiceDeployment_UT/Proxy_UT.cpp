/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Common header for all service_deployment tests
#include "Common.hpp"

// Mocks
#include "mocks/ara/com/Mock_IProxyEvent.hpp"
#include "mocks/ara/com/Mock_IProxyField.hpp"
#include "mocks/ara/com/Mock_IProxyMethod.hpp"

// Unit Under Test
#define private public
#define protected public
#include "service_deployment/Proxy.hpp"
#undef private
#undef protected

// Other includes
#include "Config.hpp"
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace testing
{
using namespace ::testing;
using namespace ara::com;
using namespace ara::com::testing;
using namespace com::service_deployment;

/// @defgroup Proxy_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Proxy_UT
///     :id: TS_UT_PROXY
///     :status: accepted
///     :tests: SWS_CM_EXT_00501
///     :tags: test_interface, test_req_based
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the Proxy
///          class.
///
///      **Test Design**
///
///          Create an instance and execute the various member functions.
///
///          .. doxygengroup:: Proxy_UT_Test_Cases
///              :project: VRTE
/// @endverbatim
class Proxy_UT : public Test
{
public:
    Proxy_UT()
    {
        commonExpects();
    }

    /** @brief Unit under Test. */
    Proxy proxy;
};

/// @addtogroup Proxy_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Component initialization**
///
/// **Test Steps**
///
///  1. Call initComponent() with a mocked event.
///
/// **Expected Result**
///
///  1. initComponent() of the passed event was called.
///
/// @endverbatim
TEST_F(Proxy_UT, init)
{
    ProxyEvent<int> event;
    event.pImpl                      = std::make_unique<Mock_IProxyEvent<int>>();
    Mock_IProxyEvent<int>& mockEvent = *reinterpret_cast<Mock_IProxyEvent<int>*>(event.pImpl.get());
    EXPECT_CALL(mockEvent, init);
    proxy.initComponent(event);
}

/// @addtogroup Proxy_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Component deinitialization**
///
/// **Test Steps**
///
///  1. Call deinitComponent() with a mocked event.
///
/// **Expected Result**
///
///  1. The first call executed deinit() of the passed event
///
/// @endverbatim
TEST_F(Proxy_UT, deinit)
{
    // Deinit with one component
    {
        // Respect the call order of components
        InSequence s;

        ProxyEvent<int> event;
        event.pImpl                      = std::make_unique<Mock_IProxyEvent<int>>();
        Mock_IProxyEvent<int>& mockEvent = *reinterpret_cast<Mock_IProxyEvent<int>*>(event.pImpl.get());
        EXPECT_CALL(mockEvent, deinit);
        proxy.deinitComponent(event);
    }
}

/// @addtogroup Proxy_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check StopFindService()**
///
/// **Test Steps**
///
///  1. Call StopFindService().
///
/// **Expected Result**
///
///  1. stopFindService() of the runtime singleton was called.
///
/// @endverbatim
TEST_F(Proxy_UT, StopFindService)
{
    EXPECT_CALL(com::sd::Runtime::GetInstance(), stopFindService(_));

    proxy.StopFindService(FindServiceHandle{});
}

} // namespace testing
} // namespace com
