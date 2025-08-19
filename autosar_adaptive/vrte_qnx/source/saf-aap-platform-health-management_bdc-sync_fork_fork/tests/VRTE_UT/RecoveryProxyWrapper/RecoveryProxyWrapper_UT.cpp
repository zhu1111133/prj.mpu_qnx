//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
//
/// @file      RecoveryProxyWrapper_UT.cpp
/// @brief     This unit test case is to verify the RecoveryProxyWrapper implementation.
//=============================================================================

#include <ara/core/core_error_domain.h>
#include <ara/core/promise.h>

#include "MockPhmLoggerToCout.hpp"
#include "MockRecoveryActionImpl.hpp"
#include "bosch/vrte/saf/recovery/RecoveryProxyWrapper.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "helper/string_conversion.hpp"
#include "xaap/vrte/saf/recovery/supervision/recoveryaction_proxy.h"

using namespace bosch::vrte::saf::recovery;
using namespace xaap::vrte::saf::recovery::supervision;

// clang-format off
/// @brief Unit Test of RecoveryProxyWrapper class
///
/// @page RecoveryProxyWrapperUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: RecoveryProxyWrapper_UT
///     :id: TS_UT_RecoveryProxyWrapper
///     :status: accepted
///     :tests: SC_BOSCH_VRTE_SAF_RECOVERY
///     :tags:
///         test_equi_class,
///         no_test_req_based,
///         no_test_boundary,
///         test_fault_inj,
///         test_interface
///
///      **Test Method Rationales**
///
///          As there are no dedicated requirements for this wrapper, requirements based testing method is not
///          applicable. No relevant boundaries are identified for this wrapper, hence boundary testing is not applicable.
///
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+------------------------------------------------------------------------------------------------------------+
///         | API                                                                          | Test Method    | Details                                                |  Test                                                                                                      |
///         +==============================================================================+================+========================================================+============================================================================================================+
///         | Constructor                                                                  | Interface      | | - Default construction                               | | No observable behavior, constructor invoked in every test                                                |
///         |                                                                              |                | |                                                      | |                                                                                                          |
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+------------------------------------------------------------------------------------------------------------+
///         | Destructor                                                                   | Interface,     | | - Destructor stops looking for service instances     | | - `destructor_StopsFindingServiceInstances`_                                                             |
///         |                                                                              | Equivalence    | |                                                      | |                                                                                                          |
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+------------------------------------------------------------------------------------------------------------+
///         | bool initProxy(instanceSpecifierPath)                                        | Interface,     | | - StartFindService successful, proxy available       | | - `updateProxy_StopsFindingService`_                                                                     |
///         |                                                                              | Equivalence,   | | - StartFindService successful, proxy not available   | | - `initProxy_ReturnsTrueIfStartFindServiceSucceeds`_, `updateProxy_doesNothingIfHandleContainerEmpty`_   |
///         |                                                                              | Failure Inj.   | | - Failure                                            | |                                                                                                          |
///         |                                                                              |                | |   - InstanceSpecifier creation failed                | | - `initProxy_ReturnsFalseIfSpecifierConstructionFails`_                                                  |
///         |                                                                              |                | |   - StartFindService failed                          | | - `initProxy_ReturnsFalseIfStartFindServiceFails`_                                                       |
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+------------------------------------------------------------------------------------------------------------+
///         | bool isProxyAvailable()                                                      | Interface,     | | - Proxy available                                    | | - `isProxyAvailable_ReturnsTrueWhenProxyAvailable`_                                                      |
///         |                                                                              | Equivalence    | | - Proxy not available                                | | - `isProxyAvailable_ReturnsFalseWhenProxyUnavailable`_                                                   |
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+------------------------------------------------------------------------------------------------------------+
///         | Future<OutputRecoveryHandlerWrapper>                                         | Interface,     | | - Forwards call to proxy object                      | | - `recoveryHandlerWrapper_ReturnsFutureResult`_                                                          |
///         | recoveryHandlerWrapper(SupervisionErrorInfo)                                 | Failure Inj.   | |                                                      | |                                                                                                          |
///         +------------------------------------------------------------------------------+----------------+--------------------------------------------------------+------------------------------------------------------------------------------------------------------------+
///
///     .. doxygenpage:: RecoveryProxyWrapperUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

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
    void SetUp() override
    {
        testSupervisionErrorInfo.failedProcessExecutionError = 0U;
        testSupervisionErrorInfo.failedfunctionGroupMetaModelIdentifier =
            bosch::vrte::saf::toArray("/RB/VRTE/Mode_Declaration_Groups/MachineState");
        testSupervisionErrorInfo.failedSupervisionType = 0;

        proxy::s_mockEmptyServiceHandleContainer = false;
        proxy::s_mockNoValueServiceHandleContainer = false;
    }
    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(proxy::s_mockRecoveryActionProxy_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(skeleton::s_mockRecoveryActionSkeleton_p));
    }
    ~RecoveryProxyWrapper_UT()
    {
        // Do nothing
    }

    RecoveryProxyWrapper proxyWrapper;
    const ara::core::String recoveryInstanceSpecifier{
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/StmAdaptiveApp/PPortActionRedAlert"};
    SupervisionErrorInfo testSupervisionErrorInfo;
};
}  // namespace fixture
using fixture::RecoveryProxyWrapper_UT;

// start_initProxy_ReturnsTrueIfStartFindServiceSucceeds
TEST_F(RecoveryProxyWrapper_UT, initProxy_ReturnsTrueIfStartFindServiceSucceeds)
{
    proxy::s_mockNoValueServiceHandleContainer = false;

    const auto result = proxyWrapper.initProxy(recoveryInstanceSpecifier);

    ASSERT_TRUE(result);
    ASSERT_TRUE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
}
// end_initProxy_ReturnsTrueIfStartFindServiceSucceeds

// start_initProxy_ReturnsFalseIfSpecifierConstructionFails
TEST_F(RecoveryProxyWrapper_UT, initProxy_ReturnsFalseIfSpecifierConstructionFails)
{
    const ara::core::String invalidyInstanceSpecifier{"Invalid#Specifier#String"};
    const auto result = proxyWrapper.initProxy(invalidyInstanceSpecifier);

    ASSERT_FALSE(result);
    ASSERT_FALSE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
}
// end_initProxy_ReturnsFalseIfSpecifierConstructionFails

// start_initProxy_ReturnsFalseIfStartFindServiceFails
TEST_F(RecoveryProxyWrapper_UT, initProxy_ReturnsFalseIfStartFindServiceFails)
{
    proxy::s_mockNoValueServiceHandleContainer = true;

    const auto result = proxyWrapper.initProxy(recoveryInstanceSpecifier);

    ASSERT_FALSE(result);
    ASSERT_FALSE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
}
// end_initProxy_ReturnsFalseIfStartFindServiceFails

// start_updateProxy_doesNothingIfHandleContainerEmpty
TEST_F(RecoveryProxyWrapper_UT, updateProxy_doesNothingIfHandleContainerEmpty)
{
    proxy::s_mockEmptyServiceHandleContainer = true;
    // StartFindService callback is immediately invoked, assigning the proxyPtr
    ASSERT_TRUE(proxyWrapper.initProxy(recoveryInstanceSpecifier));
    ASSERT_TRUE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);

    ASSERT_FALSE(proxyWrapper.isProxyAvailable());
}
// end_updateProxy_doesNothingIfHandleContainerEmpty

// start_updateProxy_StopsFindingService
TEST_F(RecoveryProxyWrapper_UT, updateProxy_StopsFindingService)
{
    // StartFindService callback is immediately invoked, assigning the proxyPtr
    ASSERT_TRUE(proxyWrapper.initProxy(recoveryInstanceSpecifier));
    ASSERT_TRUE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
    ASSERT_TRUE(proxyWrapper.isProxyAvailable());

    // call StartFindService callback again
    ara::core::InstanceSpecifier specifier{ara::core::InstanceSpecifier::Create(recoveryInstanceSpecifier).Value()};
    proxy::RecoveryActionProxy::callFindServiceHandle(specifier);
    ASSERT_FALSE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
}
// end_updateProxy_StopsFindingService

/// @page RecoveryProxyWrapperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`initProxy_ReturnsTrueIfStartFindServiceSucceeds`
///
///     .. literalinclude:: ../RecoveryProxyWrapper/RecoveryProxyWrapper_UT.cpp
///        :language: cpp
///        :start-after: start_initProxy_ReturnsTrueIfStartFindServiceSucceeds
///        :end-before: end_initProxy_ReturnsTrueIfStartFindServiceSucceeds
///
/// _`initProxy_ReturnsFalseIfSpecifierConstructionFails`
///
///     .. literalinclude:: ../RecoveryProxyWrapper/RecoveryProxyWrapper_UT.cpp
///        :language: cpp
///        :start-after: start_initProxy_ReturnsFalseIfSpecifierConstructionFails
///        :end-before: end_initProxy_ReturnsFalseIfSpecifierConstructionFails
///
/// _`initProxy_ReturnsFalseIfStartFindServiceFails`
///
///     .. literalinclude:: ../RecoveryProxyWrapper/RecoveryProxyWrapper_UT.cpp
///        :language: cpp
///        :start-after: start_initProxy_ReturnsFalseIfStartFindServiceFails
///        :end-before: end_initProxy_ReturnsFalseIfStartFindServiceFails
///
/// _`updateProxy_doesNothingIfHandleContainerEmpty`
///
///     .. literalinclude:: ../RecoveryProxyWrapper/RecoveryProxyWrapper_UT.cpp
///        :language: cpp
///        :start-after: start_updateProxy_doesNothingIfHandleContainerEmpty
///        :end-before: end_updateProxy_doesNothingIfHandleContainerEmpty
///
/// _`updateProxy_StopsFindingService`
///
///     .. literalinclude:: ../RecoveryProxyWrapper/RecoveryProxyWrapper_UT.cpp
///        :language: cpp
///        :start-after: start_updateProxy_StopsFindingService
///        :end-before: end_updateProxy_StopsFindingService
///
/// @endverbatim
/// @}

// start_destructor_StopsFindingServiceInstances
TEST_F(RecoveryProxyWrapper_UT, destructor_StopsFindingServiceInstances)
{
    {
        bosch::vrte::saf::recovery::RecoveryProxyWrapper wrapper;
        ASSERT_TRUE(wrapper.initProxy(recoveryInstanceSpecifier));
        ASSERT_TRUE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
    }
    ASSERT_FALSE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
}
// end_destructor_StopsFindingServiceInstances

/// @page RecoveryProxyWrapperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`destructor_StopsFindingServiceInstances`
///
///     .. literalinclude:: ../RecoveryProxyWrapper/RecoveryProxyWrapper_UT.cpp
///        :language: cpp
///        :start-after: start_destructor_StopsFindingServiceInstances
///        :end-before: end_destructor_StopsFindingServiceInstances
///
/// @endverbatim
/// @}

// start_isProxyAvailable_ReturnsTrueWhenProxyAvailable
TEST_F(RecoveryProxyWrapper_UT, isProxyAvailable_ReturnsTrueWhenProxyAvailable)
{
    // StartFindService callback is immediately invoked, assigning the proxyPtr
    ASSERT_TRUE(proxyWrapper.initProxy(recoveryInstanceSpecifier));
    ASSERT_TRUE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);

    ASSERT_TRUE(proxyWrapper.isProxyAvailable());
}
// end_isProxyAvailable_ReturnsTrueWhenProxyAvailable

// start_isProxyAvailable_ReturnsFalseWhenProxyUnavailable
TEST_F(RecoveryProxyWrapper_UT, isProxyAvailable_ReturnsFalseWhenProxyUnavailable)
{
    proxy::s_mockNoValueServiceHandleContainer = true;
    ASSERT_FALSE(proxyWrapper.initProxy(recoveryInstanceSpecifier));

    ASSERT_FALSE(proxyWrapper.isProxyAvailable());
}
// end_isProxyAvailable_ReturnsFalseWhenProxyUnavailable

/// @page RecoveryProxyWrapperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`isProxyAvailable_ReturnsTrueWhenProxyAvailable`
///
///     .. literalinclude:: ../RecoveryProxyWrapper/RecoveryProxyWrapper_UT.cpp
///        :language: cpp
///        :start-after: start_isProxyAvailable_ReturnsTrueWhenProxyAvailable
///        :end-before: end_isProxyAvailable_ReturnsTrueWhenProxyAvailable
///
/// _`isProxyAvailable_ReturnsFalseWhenProxyUnavailable`
///
///     .. literalinclude:: ../RecoveryProxyWrapper/RecoveryProxyWrapper_UT.cpp
///        :language: cpp
///        :start-after: start_isProxyAvailable_ReturnsFalseWhenProxyUnavailable
///        :end-before: end_isProxyAvailable_ReturnsFalseWhenProxyUnavailable
///
/// @endverbatim
/// @}

// start_recoveryHandlerWrapper_ReturnsFutureResult
TEST_F(RecoveryProxyWrapper_UT, recoveryHandlerWrapper_ReturnsFutureResult)
{
    // Make sure proxy is available
    ASSERT_TRUE(proxyWrapper.initProxy(recoveryInstanceSpecifier));
    ASSERT_TRUE(proxy::RecoveryActionProxy::isSearchingForServiceInstances);
    ASSERT_TRUE(proxyWrapper.isProxyAvailable());

    // Return future object
    struct OutputRecoveryHandlerWrapper resultOfRecoveryHandler = {};
    resultOfRecoveryHandler.isSuccess = true;
    ara::core::Promise<OutputRecoveryHandlerWrapper> successRecoveryHandler;
    successRecoveryHandler.set_value(resultOfRecoveryHandler);
    EXPECT_CALL(*proxy::s_mockRecoveryActionProxy_p, RecoveryHandlerWrapper(::testing::_))
        .WillOnce([&] { return successRecoveryHandler.get_future(); });
    auto future = proxyWrapper.recoveryHandlerWrapper(testSupervisionErrorInfo);
    ASSERT_TRUE(future.is_ready());
}
// end_recoveryHandlerWrapper_ReturnsFutureResult

/// @page RecoveryProxyWrapperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`recoveryHandlerWrapper_ReturnsFutureResult`
///
///     .. literalinclude:: ../RecoveryProxyWrapper/RecoveryProxyWrapper_UT.cpp
///        :language: cpp
///        :start-after: start_recoveryHandlerWrapper_ReturnsFutureResult
///        :end-before: end_recoveryHandlerWrapper_ReturnsFutureResult
///
/// @endverbatim
/// @}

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

    delete proxy::s_mockRecoveryActionProxy_p;
    delete skeleton::s_mockRecoveryActionSkeleton_p;

    return retval;
}
