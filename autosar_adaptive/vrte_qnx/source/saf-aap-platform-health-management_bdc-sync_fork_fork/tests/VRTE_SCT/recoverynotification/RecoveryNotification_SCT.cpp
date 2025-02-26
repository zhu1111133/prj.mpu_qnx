//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Stub needs to be included before other ara::log mocks
#include <ara/core/future.h>
#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>

#include "LogStreamToCout.h"
#include "ara/phm/phm_error_domain.h"
#include "ara/phm/recovery_action.h"
#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"
#include "xaap/vrte/saf/recovery/supervision/recoveryaction_proxy.h"

// Mocks
#include "MockFunctionGroup.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "helper/string_conversion.hpp"
#include "libcpp/MockNewDeleteOperators.hpp"

using namespace bosch::vrte::saf;

using ::testing::_;
using ::testing::Eq;

namespace tests
{
namespace componenttests
{

// clang-format off
/// @brief Recovery Notification Library (recoverynotification) Component Test
///
/// @page RecoveryNotificationCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: RecoveryNotification_SCT
///      :id: TS_CT_RECOVERY-NOTIFICATION
///      :status: accepted
///      :tests:
///         SWS_PHM_01140,
///         SWS_PHM_01141,
///         SWS_PHM_01143,
///         SWS_PHM_01144,
///         SWS_PHM_01149,
///         SWS_PHM_01151,
///         SC_ARA_PHM_RECOVERY-NOTIFICATION,
///         PUB_ARA_PHM_RECOVERYACTION,
///         DD_RECOVERYNOTIFICATION_ARA-COM-METHOD-FOR-RECOVERY-HANDLER,
///         DD_RECOVERYNOTIFICATION_WRAPPER-FOR-RECOVERY-HANDLER,
///         SWS_SAF_PHM_RECOVERY_ACTION_00036,
///         SWS_PHM_01142
///      :tags:
///         no_test_TPS_MANI_01280,
///         no_test_TPS_MANI_03516,
///         test_SWS_PHM_01147,
///         test_SWS_PHM_01148,
///         test_boundary,
///         test_interface,
///         test_req_based,
///         test_equi_class,
///         test_fault_inj
///
///      **Note** SWS_PHM_01140, SWS_PHM_01141, SWS_PHM_01143 and SWS_PHM_01144 are applicable for all
///      tests.
///
///      **Test Scope**
///
///          This component test is focusing on :need:`SC_ARA_PHM_RECOVERY-NOTIFICATION` component.
///          Interaction between the :need:`SC_ARA_PHM_RECOVERY-NOTIFICATION` and the following elements is verified:
///
///             - Package: com-communication-manager: Skeleton/Proxy
///             - Package: exm-state-client-lib: FunctionGroup
///             - Component: logging
///
///          The following state diagram is verified:
///
///             - :ref:`arch_librb-recovery-notification_dynamic_overview`.
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///             - RecoveryNotification
///             - com-communication-manager: RecoveryActionProxy\/Skeleton
///             - Common
///
///          The following software components are mocked in order to gain test control possibilities:
///
///             - exm-state-client-lib: FunctionGroup
///             - Logging
///
///      .. note::
///         The arapipc daemon must be running in the background for proxy\/skeleton communication
///
///      **Test Method Rationales**
///
///        +-------------------------------------+-----------------+---------------------------------------------+----------------------------------------------------------------------------------+
///        | Interface                           | Test Method     | Details                                     | Test case reference                                                              |
///        +=====================================+=================+=============================================+==================================================================================+
///        | | RecoveryAction(instance)          | Equivalence,    | | - Success:                                | |                                                                                |
///        | | RecoveryAction(instance, memsize) | Boundary,       | |   - Valid specifier & Sufficient Memory,  | | `VerifyRecoveryActionConstruction_WithValidInstanceSpecifier`_                 |
///        |                                     | Fault Injection,| |     Default memsize                       | |                                                                                |
///        |                                     | Interface       | |   - Valid specifier & Sufficient Memory,  | | `VerifyRecoveryActionConstruction_WithValidInstanceSpecifier`_                 |
///        |                                     |                 | |     Mid value memsize (non-default value) | |                                                                                |
///        |                                     |                 | |   - Max value memsize not tested, memsize | | /                                                                              |
///        |                                     |                 | |     is only forwarded to ara::core        | |                                                                                |
///        |                                     |                 | | - Error:                                  | |                                                                                |
///        |                                     |                 | |   - Min memsize (0)                       | | `ConstructionFails_WithMinimalMemsize`_                                        |
///        |                                     |                 | |   - Insufficient memory                   | | `VerifyRecoveryActionConstruction_InCaseOfInsufficientMemory`_                 |
///        |                                     |                 | |   - COM error, configuration missing      | | `VerifyRecoveryActionConstructionFails_WithInvalidInstanceSpecifier`_          |
///        +-------------------------------------+-----------------+---------------------------------------------+----------------------------------------------------------------------------------+
///        | RecoveryAction(&&)                  | Interface       | none                                        | | `VerifyRecoveryActionMoveConstruction`_                                        |
///        +-------------------------------------+-----------------+---------------------------------------------+----------------------------------------------------------------------------------+
///        | operator=(RecoveryAction&&)         | Interface       | none                                        | | `VerifyRecoveryActionMoveAssignment`_                                          |
///        +-------------------------------------+-----------------+---------------------------------------------+----------------------------------------------------------------------------------+
///        | ~RecoveryAction                     | Interface       | none                                        | | `VerifyDestructorStopsOffering`_                                               |
///        +-------------------------------------+-----------------+---------------------------------------------+----------------------------------------------------------------------------------+
///        | RecoveryHandler()                   | Equivalence,    | | - Success:                                | |                                                                                |
///        |                                     | Boundary,       | |   - Min (Alive Sup., PEE 0)               | | `VerifyRecoveryHandlerInvocation`_                                             |
///        |                                     | Fault Injection,| |   - Mid (Deadline Sup., PEE 999)          | | `VerifyRecoveryHandlerInvocation`_                                             |
///        |                                     | Interface       | |   - Max (Logical Sup., PEE UINT32_MAX)    | | `VerifyRecoveryHandlerInvocation`_                                             |
///        |                                     |                 | |   (PEE = ProcessExecutionError)           | |                                                                                |
///        |                                     |                 | | - Error:                                  | |                                                                                |
///        |                                     |                 | |   - Insufficient memory                   | | `RecoveryHandlerFails_WithInsufficientMemory`_                                 |
///        |                                     |                 | |   - FG creation failed                    | | `VerifyRecoveryHandlerInvocationWhenFGCreationFails`_                          |
///        +-------------------------------------+-----------------+---------------------------------------------+----------------------------------------------------------------------------------+
///        | RecoveryHandlerAsync()              | Equivalence,    | | - Success:                                | |                                                                                |
///        |                                     | Boundary,       | |   - Min (Alive Sup.,  PEE 0)              | | `VerifyRecoveryHandlerAsyncInvocation`_                                        |
///        |                                     | Fault Injection,| |   - Mid (Deadline Sup., PEE 999)          | | `VerifyRecoveryHandlerAsyncInvocation`_                                        |
///        |                                     | Interface       | |   - Max (Logical Sup., PEE UINT32_MAX)    | | `VerifyRecoveryHandlerAsyncInvocation`_                                        |
///        |                                     |                 | | - Error:                                  | |                                                                                |
///        |                                     |                 | |   - Insufficient memory                   | | `RecoveryHandlerAsyncFails_WithInsufficientMemory`_                            |
///        |                                     |                 | |   - FG creation failed                    | | `VerifyRecoveryHandlerInvocationWhenFGCreationFails`_                          |
///        +-------------------------------------+-----------------+---------------------------------------------+----------------------------------------------------------------------------------+
///        | Offer()                             | Equivalence,    | | - Success                                 | | `VerifyRecoveryActionConstruction_WithValidInstanceSpecifier`_                 |
///        |                                     | Fault Injection,| | - Error                                   | | `OfferFails_OnInvalidRecoveryActionInstance`_                                  |
///        |                                     | Interface       | |                                           | |                                                                                |
///        +-------------------------------------+-----------------+---------------------------------------------+----------------------------------------------------------------------------------+
///        | StopOffer()                         | Equivalence,    | none                                        | | `VerifyRecoveryActionConstruction_WithValidInstanceSpecifier`_                 |
///        +-------------------------------------+-----------------+---------------------------------------------+----------------------------------------------------------------------------------+
///        | GetGlobalSupervisionStatus()        | Equivalence,    | none (Only dummy API)                       | | `VerifyRecoveryActionConstruction_WithValidInstanceSpecifier`_                 |
///        +-------------------------------------+-----------------+---------------------------------------------+----------------------------------------------------------------------------------+
///
///      **Test cases**
///
///      .. doxygenpage:: RecoveryNotificationCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

/// @brief RecoveryAction class used for testing with implementation of RecoveryHandler
class RecoveryActionTest : public ara::phm::RecoveryAction
{
public:
    // Use parent class constructor
    using ara::phm::RecoveryAction::RecoveryAction;

    RecoveryActionTest(const RecoveryActionTest&) = delete;
    RecoveryActionTest& operator=(const RecoveryActionTest&) & = delete;

    // Forward to parent class move constructor
    RecoveryActionTest(RecoveryActionTest&& rhs) noexcept : RecoveryAction(std::move(rhs))
    {
    }

    // Forward to parent class move assignment
    RecoveryActionTest& operator=(RecoveryActionTest&& rhs)
    {
        ara::phm::RecoveryAction::operator=(std::move(rhs));
        return *this;
    }

    void fillAllocator()
    {
        // keep allocating bytes until the memory resource is full,
        // but do not overflow it
        while (resourcePtr->probe_allocation(128))
        {
            resourcePtr->allocate(128);
        }
    }

    // Make allocator public for testing
    using ara::phm::RecoveryAction::allocator;

    MOCK_METHOD(void, RecoveryHandler, (const ara::exec::ExecutionErrorEvent&, ara::phm::TypeOfSupervision),
                (override));
};

class RecoveryActionAsyncTest : public RecoveryActionTest
{
public:
    // Use parent class constructor
    using RecoveryActionTest::RecoveryActionTest;

    RecoveryActionAsyncTest(const RecoveryActionAsyncTest&) = delete;
    RecoveryActionAsyncTest& operator=(const RecoveryActionAsyncTest&) & = delete;

    MOCK_METHOD(ara::phm::PmrFuture<bool>, RecoveryHandlerAsync,
                (const ara::exec::ExecutionErrorEvent&, ara::phm::TypeOfSupervision), (override));
};

using RecoveryProxy = xaap::vrte::saf::recovery::supervision::proxy::RecoveryActionProxy;

template <std::size_t S>
ara::core::String toString(const ara::core::Array<std::uint8_t, S>& array)
{
    const char* data = reinterpret_cast<const char*>(array.data());
    auto arrSize = array.size();
    const auto it = std::find(array.begin(), array.end(), 0U);
    if (it != array.end())
    {
        arrSize = it - array.begin();
    }
    ara::core::String str(data, arrSize);
    return str;
}

namespace
{
const ara::core::String defaultFGPath{"/RB/VRTE/Mode_Declaration_Groups/MachineState"};
const ara::core::String defaultRecoveryActionInstancePath{"SamplePublisherExe/RootSwc/SamplePPortProto"};
const ara::core::String defaultConsumerInstancePath{"SamplePublisherExe/RootSwc/Required_SamplePPortProto_COM"};
const ara::core::InstanceSpecifier defaultRecoveryActionInstanceSpecifier{
    ara::core::InstanceSpecifier::Create(defaultRecoveryActionInstancePath).Value()};
const ara::core::InstanceSpecifier defaultConsumerInstanceSpecifier{
    ara::core::InstanceSpecifier::Create(defaultConsumerInstancePath).Value()};
}  // namespace

class RecoveryNotification_SCT : public ::testing::Test
{
public:
    RecoveryNotification_SCT()
    {
        // Do nothing
    }

    void SetUp() override
    {
        // reset global flags
        ara::exec::s_mockFGCreationSuccessCondition = true;

        defaultErrorInfo.failedProcessExecutionError = 999U;
        defaultErrorInfo.failedfunctionGroupMetaModelIdentifier = toArray(defaultFGPath);
        defaultErrorInfo.failedSupervisionType = static_cast<uint32_t>(ara::phm::TypeOfSupervision::AliveSupervision);
    }

protected:
    xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo defaultErrorInfo{};
    test::LogCheck logCheck;
};

/// @brief Extract the PPort from the instance specifier
/// @param[in] specifier The instance specifier
/// @return The PPort Name or "" if not found
std::string getPPortName(const char* specifier)
{
    std::string str(specifier);
    auto index = str.find_last_of("/");
    if (index != std::string::npos)
    {
        index = index + 1 /*do not include the '/' */;
        return str.substr(index);
    }
    return "";
}

/// @brief Check if a service instance can be found
/// @param[in] specifier The instanceSpecifier for which to find service instances
/// @returns true if instance was found, else false
std::function<bool()> findServiceInstance(
    const ara::core::InstanceSpecifier& specifier = defaultConsumerInstanceSpecifier)
{
    return [specifier]() -> bool
    {
        const auto result = RecoveryProxy::FindService(specifier);
        if (result)
        {
            return (result->size() == 1);
        }
        return false;
    };
}

/// @brief Helper method for increasing robustness.
/// Checks periodically if the given predicate is true and returns if either the predicate is true or timeout occurs.
/// @param[in] predicate The predicate to continuously check
/// @param[in] timeoutMillis The maximum timeout in ms until which to abort
/// @param[in] stepMillis The sleep time between checks in ms
/// @return
bool wait_for(std::function<bool()> predicate, std::int32_t timeoutMillis = 1000, std::int32_t stepMillis = 100)
{
    const auto start = std::chrono::steady_clock::now();
    while (!predicate())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(stepMillis));
        const auto elapsed =
            std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start);
        if (elapsed.count() > timeoutMillis)
        {
            return false;
        }
    }
    return true;
}

/// @brief Waits until the future is ready or a timeout occurs
/// @tparam FutureType The type of future
/// @param[in] fut The future object
/// @param[in] timeoutMillis The maximum timeout in ms until which to wait for the future
/// @return True if future is valid and ready, else false
template <typename FutureType>
bool wait_for_future(FutureType& fut, std::int32_t timeoutMillis = 1000)
{
    if (fut.valid())
    {
        return wait_for([&]() { return fut.is_ready(); }, timeoutMillis);
    }
    return false;
}

/// @brief Retrieve the proxy instance of RecoveryAction service
/// @return The proxy instance or nullptr if proxy not found
std::unique_ptr<RecoveryProxy> getProxy(
    const ara::core::InstanceSpecifier& specifier = defaultConsumerInstanceSpecifier)
{
    EXPECT_TRUE(wait_for(findServiceInstance(specifier)));
    const auto result = RecoveryProxy::FindService(specifier);
    if (result.HasValue() && result->size() != 1)
    {
        // Test should always fail if proxy is not available here
        // ASSERT_X cannot be used, as it only works in void-returning methods
        throw std::runtime_error("RecoveryAction service instance not found");
    }
    return std::make_unique<RecoveryProxy>(result->front());
}

/// @brief Returns true if ara::core::Result has a value (i.e. does not contain an error)
/// Usage: ASSERT_THAT(recoveryActionInstance1.GetGlobalSupervisionStatus(), HasValue());
/// @returns True if the Result type has a value, else false
MATCHER(HasValue, "")
{
    return arg.HasValue();
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that RecoveryAction throws an exception if an invalid (meaning non-configured)
/// COM InstanceSpecifier is passed**
///
/// _`VerifyRecoveryActionConstructionFails_WithInvalidInstanceSpecifier`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|  Setup  | Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler()          |
///+---------+-----------------------------------------------------------------------------------------------+
///|    1    | Construct an object of ara::phm::RecoveryAction class        | Construction fails with        |
///|         | using a instance specifier with valid format                 | std::runtime_error             |
///|         | that is not part of the comclient configuration              |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, VerifyRecoveryActionConstructionFails_WithInvalidInstanceSpecifier)
{
    ara::core::InstanceSpecifier specifier{"SamplePublisherExe/RootSwc/SamplePPortProto123"};
    ASSERT_THROW(RecoveryActionTest{specifier}, std::runtime_error);
}

/// @brief Test fixture with parameterized instance specifier value
class RecoveryNotification_ParameterizedInstanceSpecifier : public RecoveryNotification_SCT,
                                                            public ::testing::WithParamInterface<const char*>
{
};

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the successful interfacing between RecoveryAction and RecoveryActionSkeleton classes,**
/// **when the construction of RecoveryAction class was successful**
///
/// _`VerifyRecoveryActionConstruction_WithValidInstanceSpecifier`
///
/// :need:`SWS_PHM_01147`
/// :need:`SWS_PHM_01148`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler()           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Scenario 1: Successful construction of RecoveryAction class with default memory size when a         |
///|valid InstanceSpecifier is provided, for which a COM service instance is configured                      |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         | RecoveryActionSkeleton class   |
///|         |using the instance specifier                                  | is constructed successfully    |
///|         |                                                              | (no exception)                 |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Call the following public interfaces of RecoveryAction class: | Service is offered and         |
///|         |Offer(), StopOffer()                                          | instance can be found.         |
///|         |                                                              | Instance cannot be found after |
///|         |                                                              | call to StopOffer              |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Call GetGlobalSupervisionStatus() method of RecoveryAction    | Returns error code as this     |
///|         |class                                                         | method is not supported        |
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Scenario 2: Successful construction of RecoveryAction class with **custom** memory size when a      |
///|valid InstanceSpecifier is provided, for which a COM service instance is configured                      |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         | RecoveryActionSkeleton class   |
///|         |using the instance specifier and custom memory size 4096      | is constructed successfully    |
///|         |                                                              | (no exception)                 |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |same as Scenario 1                                            | same as Scenario 1             |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |same as Scenario 1                                            | same as Scenario 1             |
///+---------+--------------------------------------------------------------+--------------------------------+
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, VerifyRecoveryActionConstruction_WithValidInstanceSpecifier)
{
    auto verifyMethods = [](RecoveryActionTest& recoveryActionInstance)
    {
        // Step 1.2 + 2.2
        ASSERT_THAT(recoveryActionInstance.Offer(), HasValue());
        ASSERT_TRUE(wait_for(findServiceInstance()));
        recoveryActionInstance.StopOffer();
        ASSERT_TRUE(wait_for([]() { return !findServiceInstance()(); }));

        // Step 1.3 + 2.3
        ASSERT_FALSE(recoveryActionInstance.GetGlobalSupervisionStatus().HasValue());
        ASSERT_THAT(recoveryActionInstance.GetGlobalSupervisionStatus().Error().Value(),
                    Eq(static_cast<ara::core::ErrorDomain::CodeType>(ara::phm::PhmErrc::kServiceNotAvailable)));
    };

    {
        // Scenario 1
        RecoveryActionTest recoveryActionInstance(defaultRecoveryActionInstanceSpecifier);
        verifyMethods(recoveryActionInstance);
    }
    {
        // Scenario 2
        RecoveryActionTest recoveryActionInstance(defaultRecoveryActionInstanceSpecifier, 4096U);
        verifyMethods(recoveryActionInstance);
    }
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyRecoveryActionConstruction_InCaseOfInsufficientMemory`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler()           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Scenario: Construction of RecoveryAction classes fails due to insufficient heap memory              |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         | Throws std::bad_alloc          |
///|         |while mocking new operator for RecoveryActionImpl             | RecoveryAction                 |
///|         |to simulate insufficient memory                               |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, VerifyRecoveryActionConstruction_InCaseOfInsufficientMemory)
{
    // Step 1
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(ara::phm::RecoveryActionImpl);
    ASSERT_THROW(RecoveryActionTest{defaultRecoveryActionInstanceSpecifier}, std::bad_alloc);
    s_mockNewfailNewOperation = false;
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`VerifyRecoveryActionMoveConstruction`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler()           |
///+---------+-----------------------------------------------------------------------------------------------+
///| [:need:`SWS_PHM_01149`]                                                                                 |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         | RecoveryActionSkeleton class   |
///|         |using the instance specifier containing PortPrototype name.   | is constructed with the same   |
///|         |Construct another object from above object using move         | PortPrototype name             |
///|         |construction.                                                 |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Offer the service using the move-constructed object           | Offer successful,              |
///|         |                                                              | Service Instance can be found  |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Invoke the RecoveryHandler method on the proxy object         | Method call is received only   |
///|         |                                                              | in the move-constructed object |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Stop offering the service using the move-constructed object   | StopOffer successful,          |
///|         |class                                                         | Service Instance not found     |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Call GetGlobalSupervisionStatus() method of RecoveryAction    | Returns error code as this     |
///|         |class                                                         | method is not supported        |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, VerifyRecoveryActionMoveConstruction)
{
    // Step 1
    RecoveryActionTest recoveryActionInstance0(defaultRecoveryActionInstanceSpecifier);
    RecoveryActionTest recoveryActionInstance1(std::move(recoveryActionInstance0));

    // Step 2
    ASSERT_THAT(recoveryActionInstance1.Offer(), HasValue());
    ASSERT_TRUE(wait_for(findServiceInstance()));

    // Step 3
    EXPECT_CALL(recoveryActionInstance1, RecoveryHandler(_, _)).Times(1);
    EXPECT_CALL(recoveryActionInstance0, RecoveryHandler(_, _)).Times(0);
    auto recoveryProxy = getProxy();
    auto futureRecoveryHandlerWrapperResult = recoveryProxy->RecoveryHandlerWrapper(defaultErrorInfo);
    ASSERT_TRUE(wait_for_future(futureRecoveryHandlerWrapperResult));
    ASSERT_THAT(futureRecoveryHandlerWrapperResult.get().isSuccess, Eq(true));

    // Step 4
    recoveryActionInstance1.StopOffer();
    ASSERT_TRUE(wait_for([]() { return !findServiceInstance()(); }));

    // Step 5
    ASSERT_FALSE(recoveryActionInstance1.GetGlobalSupervisionStatus().HasValue());
    ASSERT_THAT(recoveryActionInstance1.GetGlobalSupervisionStatus().Error().Value(),
                Eq(static_cast<ara::core::ErrorDomain::CodeType>(ara::phm::PhmErrc::kServiceNotAvailable)));
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyRecoveryActionMoveAssignment`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler()           |
///+---------+--------------------------------------------------------------+--------------------------------+
///| [:need:`SWS_PHM_01151`]                                                                                 |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct two objects of ara::phm::RecoveryAction class       |                                |
///|         |with different instance specifier                             |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Assign one instance to the other via move assignment operator |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Offer the service using the move-assigned object              | Offer successful,              |
///|         |                                                              | Service Instance can be found  |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Invoke the RecoveryHandler method on the proxy object         | Method call is received only   |
///|         |                                                              | in the move-assigned object    |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Stop offering the service using the move-assigned object      | StopOffer successful,          |
///|         |                                                              | Service Instance not found     |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      6  |Call GetGlobalSupervisionStatus() method of RecoveryAction    | Returns error code as this     |
///|         |class                                                         | method is not supported        |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, VerifyRecoveryActionMoveAssignment)
{
    // Step 1
    ara::core::StringView serviceInstanceSpecifierPath{"SamplePublisherExe/RootSwc/SamplePPortProto2"};
    ara::core::InstanceSpecifier recoveryActionSpecifier{
        ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value()};
    RecoveryActionTest recoveryActionInstance1(recoveryActionSpecifier);
    RecoveryActionTest recoveryActionInstance2(defaultRecoveryActionInstanceSpecifier);

    ara::core::StringView serviceInstanceConsumerSpecifierPath{
        "SamplePublisherExe/RootSwc/Required_SamplePPortProto2_COM"};
    ara::core::InstanceSpecifier consumerSpecifier{
        ara::core::InstanceSpecifier::Create(serviceInstanceConsumerSpecifierPath).Value()};

    // Step 2
    recoveryActionInstance2 = std::move(recoveryActionInstance1);

    // Step 3
    ASSERT_THAT(recoveryActionInstance2.Offer(), HasValue());
    ASSERT_TRUE(wait_for(findServiceInstance(consumerSpecifier)));

    // Step 4
    EXPECT_CALL(recoveryActionInstance2, RecoveryHandler(_, _)).Times(1);
    EXPECT_CALL(recoveryActionInstance1, RecoveryHandler(_, _)).Times(0);
    auto recoveryProxy = getProxy(consumerSpecifier);
    auto futureRecoveryHandlerWrapperResult = recoveryProxy->RecoveryHandlerWrapper(defaultErrorInfo);
    ASSERT_TRUE(wait_for_future(futureRecoveryHandlerWrapperResult));
    ASSERT_TRUE(futureRecoveryHandlerWrapperResult.get().isSuccess);

    // Step 5
    recoveryActionInstance2.StopOffer();
    ASSERT_TRUE(wait_for([consumerSpecifier]() { return !findServiceInstance(consumerSpecifier)(); }));

    // Step 6
    ASSERT_FALSE(recoveryActionInstance2.GetGlobalSupervisionStatus().HasValue());
    ASSERT_THAT(recoveryActionInstance2.GetGlobalSupervisionStatus().Error().Value(),
                Eq(static_cast<ara::core::ErrorDomain::CodeType>(ara::phm::PhmErrc::kServiceNotAvailable)));
}

/// @brief Test Fixture with parameterized error report
class RecoveryNotification_ParameterizedErrorReport
    : public RecoveryNotification_SCT,
      public ::testing::WithParamInterface<xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo>
{
};

/// @brief Manual comparison of ExecutionErrorEvent, as the class is lacking any equality operator
/// @param[in] actualErrorEvent The received ExecutionErrorEvent
/// @param[in] expectedExecutionError The expected value of ExecutionError
/// @param[in] expectedMetaModelIdentifier The expected metaModelIdentifier used when creating the FunctionGroup
/// @return True if both are equal, else false
bool Equal(const ara::exec::ExecutionErrorEvent& actualErrorEvent,
           const ara::exec::ExecutionError expectedExecutionError, const ara::core::String expectedMetaModelIdentifier)
{
    return (actualErrorEvent.executionError == expectedExecutionError) &&
           (actualErrorEvent.functionGroup.GetFunctionGroupNamePath() == expectedMetaModelIdentifier);
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyRecoveryHandlerInvocation`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the RecoveryHandler() method.          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Scenario: Execution of RecoveryHandlerWrapper() method when the pre-construct of                    |
///|ara::exec::ExecutionErrorEvent structure succeeds for the given service instance specifier               |
///+---------+--------------------------------------------------------------+--------------------------------+
///| [:need:`SWS_PHM_01142`]                                                                                 |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Verify that the ara::phm::RecoveryAction::RecoveryHandler     |  None                          |
///|         |method was not available before the offer() call              |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Set the test value process execution error information        |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Check if the method ara::phm::RecoveryAction::RecoveryHandler |  Expected arguments received   |
///|         |method was called with the same error information             |  in the RecoveryHandler        |
///|         |which was passed to the                                       |  invocation                    |
///|         |RecoveryHandlerWrapper() method                               |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      6  |Check if the method RecoveryHandlerWrapper()                  |                                |
///|         |method returned with a valid ara::core::Future result         |  1. Future result is valid     |
///|         |                                                              |  2. Future result is ready     |
///|         |                                                              |  3. Future result is           |
///|         |                                                              |     accessible without any     |
///|         |                                                              |     exception                  |
///|         |                                                              |  4. Result of RecoveryHandler  |
///|         |                                                              |     call is successful         |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_P(RecoveryNotification_ParameterizedErrorReport, VerifyRecoveryHandlerInvocation)
{
    // Step 1
    RecoveryActionTest recoveryActionInstance(defaultRecoveryActionInstanceSpecifier);

    // Step 2
    EXPECT_CALL(recoveryActionInstance, RecoveryHandler(_, _)).Times(0);
    EXPECT_FALSE(wait_for(findServiceInstance()));

    ASSERT_THAT(recoveryActionInstance.Offer(), HasValue());

    // step 3
    const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo = GetParam();
    ara::phm::TypeOfSupervision expectedSupervisionFailure =
        static_cast<ara::phm::TypeOfSupervision>(testSupervisionErrorInfo.failedSupervisionType);
    const ara::exec::ExecutionError expectedExecutionError{testSupervisionErrorInfo.failedProcessExecutionError};
    const ara::core::String expectedFGMetaModelIdentifier =
        toString(testSupervisionErrorInfo.failedfunctionGroupMetaModelIdentifier);

    // Step 4 + 5
    EXPECT_CALL(recoveryActionInstance, RecoveryHandler(_, expectedSupervisionFailure))
        .WillOnce(::testing::Invoke(
            [&](const auto& receivedErrorEvent, const auto&)
            {
                // Custom equality check needed due to lack of operators in ExecutionErrorEvent class
                ASSERT_TRUE(Equal(receivedErrorEvent, expectedExecutionError, expectedFGMetaModelIdentifier))
                    << "Received ExecutionErrorEvent and expected event are different";
            }));
    auto recoveryProxy = getProxy();
    auto futureRecoveryHandlerWrapperResult = recoveryProxy->RecoveryHandlerWrapper(testSupervisionErrorInfo);

    // Step 6
    ASSERT_TRUE(wait_for_future(futureRecoveryHandlerWrapperResult));
    ASSERT_THAT(futureRecoveryHandlerWrapperResult.get().isSuccess, Eq(true));
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyRecoveryHandlerAsyncInvocation`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the RecoveryHandlerAsync() method.     |
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Scenario: Execution of RecoveryHandlerWrapper() method when the pre-construct of                    |
///|ara::exec::ExecutionErrorEvent structure succeeds for the given service instance specifier               |
///+---------+-----------------------------------------------------------------------------------------------+
///| [:need:`SWS_SAF_PHM_RECOVERY_ACTION_00036`]                                                             |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Set the test value process execution error information        |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Check if the method                                           |  Expected arguments received   |
///|         |ara::phm::RecoveryAction::RecoveryHandler                     |  in the RecoveryHandler        |
///|         |method was called with the same error information             |  invocation                    |
///|         |which was passed to the                                       |                                |
///|         |RecoveryHandlerWrapper() method                               |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Check if the method RecoveryHandlerWrapper()                  |                                |
///|         |method returned with a valid ara::core::Future result         |  1. Future result is valid     |
///|         |                                                              |  2. Future result is ready     |
///|         |                                                              |  3. Future result is           |
///|         |                                                              |     accessible without any     |
///|         |                                                              |     exception                  |
///|         |                                                              |  4. Result of RecoveryHandler  |
///|         |                                                              |     call is successful         |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_P(RecoveryNotification_ParameterizedErrorReport, VerifyRecoveryHandlerAsyncInvocation)
{
    // Step 1
    RecoveryActionAsyncTest recoveryActionAsyncInstance(defaultRecoveryActionInstanceSpecifier);
    ASSERT_THAT(recoveryActionAsyncInstance.Offer(), HasValue());

    // Step 2
    const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo = GetParam();
    ara::phm::TypeOfSupervision expectedSupervisionFailure =
        static_cast<ara::phm::TypeOfSupervision>(testSupervisionErrorInfo.failedSupervisionType);
    const ara::exec::ExecutionError expectedExecutionError{testSupervisionErrorInfo.failedProcessExecutionError};
    const ara::core::String expectedFGMetaModelIdentifier =
        toString(testSupervisionErrorInfo.failedfunctionGroupMetaModelIdentifier);

    // Step 3 + 4
    ara::core::pmr::safe_memory_resource res{4096};
    ara::core::pmr::polymorphic_allocator<bool> allocator{&res};
    EXPECT_CALL(recoveryActionAsyncInstance, RecoveryHandlerAsync(_, expectedSupervisionFailure))
        .WillOnce(::testing::Invoke(
            [&](const auto& receivedErrorEvent, const auto&) mutable -> ara::phm::PmrFuture<bool>
            {
                // Custom equality check needed due to lack of operators in ExecutionErrorEvent class
                EXPECT_TRUE(Equal(receivedErrorEvent, expectedExecutionError, expectedFGMetaModelIdentifier))
                    << "Received ExecutionErrorEvent and expected event are different";
                ara::phm::PmrPromise<bool> promise{std::allocator_arg, allocator};
                promise.set_value(true);
                return promise.get_future();
            }));
    auto recoveryProxy = getProxy();
    auto futureRecoveryHandlerWrapperResult = recoveryProxy->RecoveryHandlerWrapper(testSupervisionErrorInfo);

    // Step 5
    ASSERT_TRUE(wait_for_future(futureRecoveryHandlerWrapperResult));
    ASSERT_THAT(futureRecoveryHandlerWrapperResult.get().isSuccess, Eq(true));
}

/// Above two test cases is run multiple times with different SupervisionErrorInfo values
INSTANTIATE_TEST_SUITE_P(
    RecoveryHandlerExecution, RecoveryNotification_ParameterizedErrorReport,
    ::testing::Values(
        xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo{
            0, static_cast<uint32_t>(ara::phm::TypeOfSupervision::DeadlineSupervision), toArray(defaultFGPath)},
        xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo{
            999, static_cast<uint32_t>(ara::phm::TypeOfSupervision::AliveSupervision), toArray(defaultFGPath)},
        xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo{
            UINT32_MAX, static_cast<uint32_t>(ara::phm::TypeOfSupervision::LogicalSupervision),
            toArray(defaultFGPath)}));

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyRecoveryHandlerInvocationWhenFGCreationFails`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler() method.   |
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Scenario: Execution of RecoveryHandlerWrapper() method when the pre-construct of                    |
///|ara::exec::ExecutionErrorEvent structure fails for the given service instance specifier                  |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  Offer successful              |
///|         |and offer the service                                         |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Set the test condition so that the pre-construct of the       |  None                          |
///|         |ara::exec::ExecutionErrorEvent fails                          |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Check if the method ara::phm::RecoveryAction::RecoveryHandler |  TRUE(RecoveryHandler method   |
///|         |method was NOT called                                         |  was NOT called)               |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Check if the method RecoveryHandlerWrapper()                  |                                |
///|         |method returned with a valid ara::core::Future result         |  1. Future result is valid     |
///|         |                                                              |  2. Future result is ready     |
///|         |                                                              |  3. Future result is           |
///|         |                                                              |     accessible without any     |
///|         |                                                              |     exception                  |
///|         |                                                              |  4. Result of RecoveryHandler  |
///|         |                                                              |     call is failure            |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, VerifyRecoveryHandlerInvocationWhenFGCreationFails)
{
    // Step 1
    RecoveryActionTest recoveryActionInstance(defaultRecoveryActionInstanceSpecifier);
    ASSERT_THAT(recoveryActionInstance.Offer(), HasValue());

    // Step 2
    ara::exec::s_mockFGCreationSuccessCondition = false;

    // Step 3 + 4
    EXPECT_CALL(recoveryActionInstance, RecoveryHandler(_, _)).Times(0);
    auto recoveryProxy = getProxy();
    logCheck.capture();
    auto futureRecoveryHandlerWrapperResult = recoveryProxy->RecoveryHandlerWrapper(defaultErrorInfo);

    // Step 5
    ASSERT_TRUE(wait_for_future(futureRecoveryHandlerWrapperResult));
    logCheck.expectLogs(__LINE__, {{"WARN", "Creation of FunctionGroup failed"}}, true /*permissive*/);
    ASSERT_THAT(futureRecoveryHandlerWrapperResult.get().isSuccess, Eq(false));
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyDestructorStopsOffering`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler()           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct ara::phm::RecoveryAction class                      | Service instance is offered    |
///|         |and invoke Offer() API                                        |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Destruct the ara::phm::RecoveryAction object                  | Service instance is no longer  |
///|         |                                                              | offered                        |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, VerifyDestructorStopsOffering)
{
    // Step 1
    {
        RecoveryActionTest recoveryActionInstance(defaultRecoveryActionInstanceSpecifier);
        recoveryActionInstance.Offer();
        EXPECT_TRUE(wait_for(findServiceInstance(defaultConsumerInstanceSpecifier)));
    }

    // Step 2
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    EXPECT_FALSE(wait_for(findServiceInstance(defaultConsumerInstanceSpecifier)));
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`OfferFails_OnInvalidRecoveryActionInstance`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler()           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Create ara::phm::RecoveryAction instance1                     |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Create ara::phm::RecoveryAction instance2 using move          |                                |
///|         |constructor, passing instance1                                |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Invoke Offer() on the moved-from instance1                    | Offer fails                    |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, OfferFails_OnInvalidRecoveryActionInstance)
{
    RecoveryActionTest recoveryAction1(defaultRecoveryActionInstanceSpecifier);
    RecoveryActionTest recoveryAction2(std::move(recoveryAction1));

    ASSERT_FALSE(recoveryAction1.Offer().HasValue());
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ConstructionFails_WithMinimalMemsize`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler()           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Create ara::phm::RecoveryAction instance with memsize 0       | Process terminates             |
///|         |                                                              | due to insufficient memory     |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, ConstructionFails_WithMinimalMemsize)
{
    // Step 1
    const std::size_t memsize = 0U;
    ASSERT_DEATH({ RecoveryActionTest recoveryActionInstance(defaultRecoveryActionInstanceSpecifier, memsize); }, "");
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`RecoveryHandlerFails_WithInsufficientMemory`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler()           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Create ara::phm::RecoveryAction instance                      | Construction and Offer is      |
///|         |and Offer() the instance                                      | successful                     |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Fill the safe memory resource (without causing overflow)      |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Trigger invocation of RecoveryHandler()                       | Process dies, due to memory    |
///|         |                                                              | resource getting exhausted     |
///+---------+--------------------------------------------------------------+--------------------------------+
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, RecoveryHandlerFails_WithInsufficientMemory)
{
    (void)(::testing::GTEST_FLAG(death_test_style) = "threadsafe");
    ASSERT_DEATH(
        {
            // Step 1
            RecoveryActionTest recoveryActionInstance(defaultRecoveryActionInstanceSpecifier);
            ASSERT_THAT(recoveryActionInstance.Offer(), HasValue());
            xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo{};
            // Step 2
            EXPECT_CALL(recoveryActionInstance, RecoveryHandler(_, _)).Times(1);
            recoveryActionInstance.fillAllocator();
            // Step 3
            auto recoveryProxy = getProxy();
            recoveryProxy->RecoveryHandlerWrapper(testSupervisionErrorInfo);
        },
        "");
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`RecoveryHandlerAsyncFails_WithInsufficientMemory`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandlerAsync()      |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Create ara::phm::RecoveryAction instance                      | Construction and Offer is      |
///|         |and Offer() the instance                                      | successful                     |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Fill the safe memory resource (without causing overflow)      |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Trigger invocation of RecoveryHandlerAsync()                  | Process dies, due to memory    |
///|         |                                                              | resource getting exhausted     |
///+---------+--------------------------------------------------------------+--------------------------------+
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, RecoveryHandlerAsyncFails_WithInsufficientMemory)
{
    (void)(::testing::GTEST_FLAG(death_test_style) = "threadsafe");
    ASSERT_DEATH(
        {
            // Step 1
            RecoveryActionAsyncTest recoveryActionInstance(defaultRecoveryActionInstanceSpecifier);
            ASSERT_THAT(recoveryActionInstance.Offer(), HasValue());
            xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo{};
            EXPECT_CALL(recoveryActionInstance, RecoveryHandlerAsync(_, _))
                .WillOnce(::testing::Invoke(
                    [&](const auto&, const auto&) -> ara::phm::PmrFuture<bool>
                    {
                        ara::phm::PmrPromise<bool> promise{std::allocator_arg, recoveryActionInstance.allocator};
                        promise.set_value(true);
                        return promise.get_future();
                    }));
            // Step 2
            recoveryActionInstance.fillAllocator();
            // Step 3
            auto recoveryProxy = getProxy();
            recoveryProxy->RecoveryHandlerWrapper(testSupervisionErrorInfo);
        },
        "");
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    // Initialization required for ara::com usage
    ara::core::Initialize();

    int result = RUN_ALL_TESTS();

    // Deinitialization for ara::com usage
    ara::core::Deinitialize();

    return result;
}
