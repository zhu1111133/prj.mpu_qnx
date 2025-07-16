//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file      RecoveryProxyWrapper_UT.cpp
/// @brief     This unit test case is to verify the RecoveryProxyWrapper implementation.
//=============================================================================

#include <ara/core/core_error_domain.h>
#include <ara/core/promise.h>

#include "MockRecoveryActionImpl.hpp"
#include "bosch/vrte/saf/recovery/RecoveryProxyWrapper.hpp"
#include "bosch/vrte/saf/recovery/supervision/recoveryaction_proxy.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using namespace bosch::vrte::saf::recovery::supervision;

/// @brief Unit Test of RecoveryProxyWrapper class
///
/// @page RecoveryProxyWrapperUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: RecoveryProxyWrapper_UT
///     :id: TS_CLASS_RecoveryProxyWrapper
///     :status: accepted
///     :tests: SC_BOSCH_VRTE_SAF_RECOVERY
///
/// @endverbatim
/// @}

namespace tests
{
namespace unittests
{
namespace recoveryproxywrapper_ut
{

namespace fixture
{
class RecoveryProxyWrapper_UT : public ::testing::Test
{
protected:
    RecoveryProxyWrapper_UT()
    {
    }
    void SetUp()
    {
        testSupervisionErrorInfo.failedProcessExecutionError = 0U;
        testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
        testSupervisionErrorInfo.failedSupervisionType = 0;

        recovery::supervision::proxy::s_mockEmptyServiceHandleContainer = false;
        recovery::supervision::proxy::s_mockNoValueServiceHandleContainer = false;
    }
    void TearDown()
    {
        // Do nothing
    }
    ~RecoveryProxyWrapper_UT()
    {
        // Do nothing
    }

    recovery::RecoveryProxyWrapper proxyWrapper;
    const ara::core::String recoveryInstanceIdentifier{
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/StmAdaptiveApp/PPortActionRedAlert"};
    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo;
};
}  // namespace fixture
using fixture::RecoveryProxyWrapper_UT;

TEST_F(RecoveryProxyWrapper_UT, initProxy_ReturnsTrueIfStartFindServiceSucceeds)
{
    proxy::s_mockNoValueServiceHandleContainer = false;

    const auto result = proxyWrapper.initProxy(recoveryInstanceIdentifier);

    ASSERT_TRUE(result);
    ASSERT_TRUE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
}

TEST_F(RecoveryProxyWrapper_UT, initProxy_ReturnsFalseIfStartFindServiceFails)
{
    proxy::s_mockNoValueServiceHandleContainer = true;

    const auto result = proxyWrapper.initProxy(recoveryInstanceIdentifier);

    ASSERT_FALSE(result);
    ASSERT_FALSE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
}

TEST_F(RecoveryProxyWrapper_UT, destructor_StopsFindingServiceInstances)
{
    {
        recovery::RecoveryProxyWrapper wrapper;
        ASSERT_TRUE(wrapper.initProxy(recoveryInstanceIdentifier));
        ASSERT_TRUE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
    }
    ASSERT_FALSE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
}

TEST_F(RecoveryProxyWrapper_UT, isProxyAvailable_ReturnsTrueWhenProxyAvailable)
{
    // StartFindService callback is immediately invoked, assigning the proxyPtr
    ASSERT_TRUE(proxyWrapper.initProxy(recoveryInstanceIdentifier));
    ASSERT_TRUE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);

    ASSERT_TRUE(proxyWrapper.isProxyAvailable());
}

TEST_F(RecoveryProxyWrapper_UT, isProxyAvailable_ReturnsFalseWhenProxyUnavailable)
{
    proxy::s_mockNoValueServiceHandleContainer = true;
    ASSERT_FALSE(proxyWrapper.initProxy(recoveryInstanceIdentifier));

    ASSERT_FALSE(proxyWrapper.isProxyAvailable());
}

TEST_F(RecoveryProxyWrapper_UT, updateProxy_doesNothingIfHandleContainerEmpty)
{
    proxy::s_mockEmptyServiceHandleContainer = true;
    // StartFindService callback is immediately invoked, assigning the proxyPtr
    ASSERT_TRUE(proxyWrapper.initProxy(recoveryInstanceIdentifier));
    ASSERT_TRUE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);

    ASSERT_FALSE(proxyWrapper.isProxyAvailable());
}

TEST_F(RecoveryProxyWrapper_UT, updateProxy_StopsFindingService)
{
    // StartFindService callback is immediately invoked, assigning the proxyPtr
    ASSERT_TRUE(proxyWrapper.initProxy(recoveryInstanceIdentifier));
    ASSERT_TRUE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
    ASSERT_TRUE(proxyWrapper.isProxyAvailable());

    // call StartFindService callback again
    proxy::RecoveryActionProxy::callFindServiceHandle();
    ASSERT_FALSE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
}

TEST_F(RecoveryProxyWrapper_UT, recoveryHandlerWrapper_ReturnsFutureResult)
{
    // Make sure proxy is available
    ASSERT_TRUE(proxyWrapper.initProxy(recoveryInstanceIdentifier));
    ASSERT_TRUE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
    ASSERT_TRUE(proxyWrapper.isProxyAvailable());

    // Return future object
    struct recovery::supervision::OutputRecoveryHandlerWrapper resultOfRecoveryHandler = {};
    resultOfRecoveryHandler.isSuccess = true;
    ara::core::Promise<recovery::supervision::OutputRecoveryHandlerWrapper> successRecoveryHandler;
    successRecoveryHandler.set_value(resultOfRecoveryHandler);
    EXPECT_CALL(*proxy::s_mockRecoveryActionProxy_p, RecoveryHandlerWrapper(::testing::_)).WillOnce([&] {
        return successRecoveryHandler.get_future();
    });
    auto future = proxyWrapper.recoveryHandlerWrapper(testSupervisionErrorInfo);
    ASSERT_TRUE(future.is_ready());
}

}  // namespace recoveryproxywrapper_ut
}  // namespace unittests
}  // namespace tests

// main function of test script
int main(int argc, char** argv)
{
    int retval;

    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    retval = RUN_ALL_TESTS();

    delete recovery::supervision::proxy::s_mockRecoveryActionProxy_p;
    delete recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p;

    return retval;
}
