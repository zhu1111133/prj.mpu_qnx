//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>

#include "ara/phm/phm_error_domain.h"
#include "ara/phm/recovery_action.h"
#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"
#include "bosch/vrte/saf/recovery/supervision/recoveryaction_proxy.h"

// Mocks
#include "MockFunctionGroup.hpp"
#include "MockISafetyLogger.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "libcpp/MockNewDeleteOperators.hpp"

using namespace bosch::vrte::saf;

using ::testing::_;
using ::testing::Eq;

namespace tests
{
namespace componenttests
{

/// @brief Recovery Notification Library (recoverynotification) Component Test
///
/// @page RecoveryNotificationCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: RecoveryNotification_SCT
///      :id: TS_COMPONENT_RECOVERY-NOTIFICATION
///      :status: accepted
///      :tests:
///         SWS_PHM_01140,
///         SWS_PHM_01141,
///         SWS_PHM_01143,
///         SWS_PHM_01144,
///         SWS_PHM_01146,
///         SWS_PHM_01149,
///         SWS_PHM_01151,
///         SWS_PHM_01240,
///         SC_ARA_PHM_RECOVERY-NOTIFICATION,
///         DD_RECOVERYNOTIFICATION_ARA-COM-METHOD-FOR-RECOVERY-HANDLER,
///         DD_RECOVERYNOTIFICATION_WRAPPER-FOR-RECOVERY-HANDLER
///
///      **Note** SWS_PHM_01140, SWS_PHM_01141, SWS_PHM_01143, SWS_PHM_01144 and SWS_PHM_01146 are applicable for all
///      tests.
///
///      **Test Scope**
///
///          This component test is focusing on Recovery Notification library (recoverynotification) component.
///          Interaction between the RecoveryAction interface class with the generated ara::com Skeleton class
///          is verified as it is shown in sequence diagram(s)
///
///          - :ref:`seq-phm-stm-recovery-notification`.
///
///      **Test Step**
///          Precondition: The pipcd must be running in the background for proxy\/skeleton communication
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///          - Recovery Notification Library (recoverynotification)
///
///          The real communication management is used to verify communication between proxy and skeleton.
///
///      **Test cases**
///
///      .. doxygenpage:: RecoveryNotificationCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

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

    MOCK_METHOD(void, RecoveryHandler, (const ara::exec::ExecutionErrorEvent&, ara::phm::TypeOfSupervision),
                (override));
};

using RecoveryProxy = bosch::vrte::saf::recovery::supervision::proxy::RecoveryActionProxy;

class RecoveryNotification_SCT : public ::testing::Test
{
public:
    void SetUp() override
    {
        // reset global flags
        ara::exec::mockFGCreationSuccessCondition = true;

        defaultErrorInfo.failedProcessExecutionError = 999U;
        defaultErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
        defaultErrorInfo.failedSupervisionType = static_cast<uint32_t>(ara::phm::TypeOfSupervision::AliveSupervision);
    }

    recovery::supervision::SupervisionErrorInfo defaultErrorInfo;
    ara::core::String defaultInstancePath{"DummyExe/DummyRootSwComp/DummyPort"};
    ara::core::InstanceSpecifier defaultInstanceSpecifier{
        ara::core::InstanceSpecifier::Create(defaultInstancePath).Value()};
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
/// Returns true if instance was found, else false
std::function<bool()> findServiceInstance = []() {
    const auto result = RecoveryProxy::FindService();
    if (result)
    {
        return (result->size() == 1);
    }
    return false;
};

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
std::unique_ptr<RecoveryProxy> getProxy()
{
    EXPECT_TRUE(wait_for(findServiceInstance));
    const auto result = RecoveryProxy::FindService();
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

/// @brief Test fixture with parameterized instance specifier value
class RecoveryNotification_ParameterizedInstanceSpecifier : public RecoveryNotification_SCT,
                                                            public ::testing::WithParamInterface<const char*>
{
};

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the successful interfacing between RecoveryAction and RecoveryActionSkeleton classes,
///  when the construction of RecoveryAction class was successful**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler()           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Scenario 1: Successful construction of RecoveryAction classes when PPortPrototype name              |
///|has less than 64 characters - Interfacing with RecoveryActionSkeleton class successful                   |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         | RecoveryActionSkeleton class   |
///|         |using the instance specifier containing PortPrototype name    | is constructed with the same   |
///|         |having less than 64 characters                                | PortPrototype name             |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Call the following public interfaces of RecoveryAction class: | Service is offered and         |
///|         |Offer(), StopOffer()                                          | instance can be found.         |
///|         |                                                              | Instance cannot be found after |
///|         |                                                              | call to StopOffer              |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Call GetGlobalSupervisionStatus() method of RecoveryAction    | Returned global supervision    |
///|         |class                                                         | status is kOK                  |
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Scenario 2: Successful construction of RecoveryAction classes when PPortPrototype name              |
///|has exactly 64 characters - Interfacing with RecoveryActionSkeleton class successful                     |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         | RecoveryActionSkeleton class   |
///|         |using the instance specifier containing PortPrototype name    | is constructed with the same   |
///|         |having exactly 64 characters                                  | PortPrototype name             |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |See Scenario 1 Step 2                                         | See Scenario 1 Step 2          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |See Scenario 1 Step 3                                         | See Scenario 1 Step 3          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Scenario 3: Successful construction of RecoveryAction classes when PPortPrototype name              |
///|has more than 64 characters - Interfacing with RecoveryActionSkeleton class successful                   |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         | RecoveryActionSkeleton class   |
///|         |using the instance specifier containing PortPrototype name    | is constructed with the        |
///|         |having more than 64 characters                                | PortPrototypeName having first |
///|         |                                                              | 64 characters                  |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |See Scenario 1 Step 2                                         | See Scenario 1 Step 2          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |See Scenario 1 Step 3                                         | See Scenario 1 Step 3          |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_P(RecoveryNotification_ParameterizedInstanceSpecifier, VerifyRecoveryActionConstruction_WithDifferentPPortLength)
{
    // Step 1
    ara::core::StringView serviceInstanceSpecifierPath(GetParam());
    ara::core::InstanceSpecifier serviceInstance{
        ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value()};
    RecoveryActionTest recoveryActionInstance(serviceInstance);

    // Step 2
    ASSERT_THAT(recoveryActionInstance.Offer(), HasValue());
    ASSERT_TRUE(wait_for(findServiceInstance));
    recoveryActionInstance.StopOffer();
    ASSERT_TRUE(wait_for([]() { return !findServiceInstance(); }));

    // Step 3
    ASSERT_THAT(recoveryActionInstance.GetGlobalSupervisionStatus(), Eq(ara::phm::GlobalSupervisionStatus::kOK));
}

/// Above test case is run multiple times with different instance specifiers
INSTANTIATE_TEST_SUITE_P(
    RecoveryActionConstructionTests, RecoveryNotification_ParameterizedInstanceSpecifier,
    ::testing::Values("StmPublisherExe/RootSwComp_0/SwCompPrototype_0/StmAdaptiveApp/PPortActionRedAlert",
                      "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/StmAdaptiveApp/"
                      "PPortActionRedAlertAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbc",
                      "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/StmAdaptiveApp/"
                      "PPortActionRedAlertAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcX"),
    /// Test Cases are named according to their PPort name length
    [](const testing::TestParamInfo<const char*>& info) {
        return "WithLength" + std::to_string(getPPortName(info.param).length());
    });

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that construction of RecoveryAction fails with std::bad_alloc exception in case of insufficient
///   memory**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler()           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Scenario: Construction of RecoveryAction classes fails due to insufficient heap memory              |
///+---------------------------------------------------------------------------------------------------------+
///| [:need:`SWS_PHM_01240`]                                                                                 |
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
    ASSERT_THROW(RecoveryActionTest{defaultInstanceSpecifier}, std::bad_alloc);
    s_mockNewfailNewOperation = false;
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that upon move construction of RecoveryAction class, Offer/StopOffer and invocation of
/// RecoveryHandler are successful**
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
///|      5  |Call GetGlobalSupervisionStatus() method of RecoveryAction    | Result for global supervision  |
///|         |class                                                         | status is available            |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, VerifyRecoveryActionMoveConstruction)
{
    // Step 1
    RecoveryActionTest recoveryActionInstance0(defaultInstanceSpecifier);
    RecoveryActionTest recoveryActionInstance1(std::move(recoveryActionInstance0));

    // Step 2
    ASSERT_THAT(recoveryActionInstance1.Offer(), HasValue());
    ASSERT_TRUE(wait_for(findServiceInstance));

    // Step 3
    EXPECT_CALL(recoveryActionInstance1, RecoveryHandler(_, _)).Times(1);
    EXPECT_CALL(recoveryActionInstance0, RecoveryHandler(_, _)).Times(0);
    auto recoveryProxy = getProxy();
    auto futureRecoveryHandlerWrapperResult = recoveryProxy->RecoveryHandlerWrapper(defaultErrorInfo);
    ASSERT_TRUE(wait_for_future(futureRecoveryHandlerWrapperResult));
    ASSERT_THAT(futureRecoveryHandlerWrapperResult.get().isSuccess, Eq(true));

    // Step 4
    recoveryActionInstance1.StopOffer();
    ASSERT_TRUE(wait_for([]() { return !findServiceInstance(); }));

    // Step 5
    ASSERT_THAT(recoveryActionInstance1.GetGlobalSupervisionStatus(), HasValue());
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that upon move assignment of RecoveryAction class, Offer/StopOffer and invocation of
/// RecoveryHandler are successful**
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
///|      6  |Call GetGlobalSupervisionStatus() method of RecoveryAction    | Result for global supervision  |
///|         |class                                                         | status is available            |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, VerifyRecoveryActionMoveAssignment)
{
    // Step 1
    ara::core::StringView serviceInstanceSpecifierPath =
        "StmPublisherExe/RootSwComp_2/SwCompPrototype_2/StmAdaptiveApp2/PPortActionRedAlert2";
    ara::core::InstanceSpecifier serviceInstance{
        ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value()};
    RecoveryActionTest recoveryActionInstance1(serviceInstance);
    RecoveryActionTest recoveryActionInstance2(defaultInstanceSpecifier);

    // Step 2
    recoveryActionInstance2 = std::move(recoveryActionInstance1);

    // Step 3
    ASSERT_THAT(recoveryActionInstance2.Offer(), HasValue());
    ASSERT_TRUE(wait_for(findServiceInstance));

    // Step 4
    EXPECT_CALL(recoveryActionInstance2, RecoveryHandler(_, _)).Times(1);
    EXPECT_CALL(recoveryActionInstance1, RecoveryHandler(_, _)).Times(0);
    auto recoveryProxy = getProxy();
    auto futureRecoveryHandlerWrapperResult = recoveryProxy->RecoveryHandlerWrapper(defaultErrorInfo);
    ASSERT_TRUE(wait_for_future(futureRecoveryHandlerWrapperResult));
    ASSERT_TRUE(futureRecoveryHandlerWrapperResult.get().isSuccess);

    // Step 5
    recoveryActionInstance2.StopOffer();
    ASSERT_TRUE(wait_for([]() { return !findServiceInstance(); }));

    // Step 6
    ASSERT_THAT(recoveryActionInstance2.GetGlobalSupervisionStatus(), HasValue());
}

/// @brief Test Fixture with parameterized error report
class RecoveryNotification_ParameterizedErrorReport
    : public RecoveryNotification_SCT,
      public ::testing::WithParamInterface<recovery::supervision::SupervisionErrorInfo>
{
};

/// @brief Manual comparison of ExecutionErrorEvent, as the class is lacking any equality operator
/// @param[in] lhs
/// @param[in] rhs
/// @return True if both are equal, else false
bool Equal(const ara::exec::ExecutionErrorEvent& lhs, const ara::exec::ExecutionErrorEvent& rhs)
{
    return (lhs.executionError == rhs.executionError) && (lhs.functionGroup.short_name == rhs.functionGroup.short_name);
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that RecoveryHandlerWrapper() method is invoked with the same SupervisionErrorInfo as received
///   by RecoveryHandlerWrapper and produces a successful result when the construction of ExecutionErrorEvent succeeds**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler() method.   |
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Scenario: Execution of RecoveryHandlerWrapper() method when the pre-construct of                    |
///|ara::exec::ExecutionErrorEvent structure succeeds for the given service instance specifier               |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Set the test value process execution error information        |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Check if the method ara::phm::RecoveryAction::RecoveryHandler |  Expected arguments received   |
///|         |method was called with the same error information             |  in the RecoveryHandler        |
///|         |which was passed to the                                       |  invocation                    |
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
TEST_P(RecoveryNotification_ParameterizedErrorReport, VerifyRecoveryHandlerInvocation)
{
    // Step 1
    RecoveryActionTest recoveryActionInstance(defaultInstanceSpecifier);
    ASSERT_THAT(recoveryActionInstance.Offer(), HasValue());

    // Step 2
    const recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo = GetParam();
    ara::phm::TypeOfSupervision expectedSupervisionFailure =
        static_cast<ara::phm::TypeOfSupervision>(testSupervisionErrorInfo.failedSupervisionType);
    const ara::exec::ExecutionErrorEvent expectedErrorEvent(
        testSupervisionErrorInfo.failedProcessExecutionError,
        ara::exec::FunctionGroup(testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier));

    // Step 3 + 4
    EXPECT_CALL(recoveryActionInstance, RecoveryHandler(_, expectedSupervisionFailure))
        .Times(1)
        .WillOnce(::testing::Invoke([&](const auto& receivedErrorEvent, const auto&) {
            // Custom equality check needed due to lack of operators in ExecutionErrorEvent class
            ASSERT_TRUE(Equal(receivedErrorEvent, expectedErrorEvent))
                << "Received ExecutionErrorEvent and expected event are different";
        }));
    auto recoveryProxy = getProxy();
    auto futureRecoveryHandlerWrapperResult = recoveryProxy->RecoveryHandlerWrapper(testSupervisionErrorInfo);

    // Step 5
    ASSERT_TRUE(wait_for_future(futureRecoveryHandlerWrapperResult));
    ASSERT_THAT(futureRecoveryHandlerWrapperResult.get().isSuccess, Eq(true));
}

/// Above test case is run multiple times with different SupervisionErrorInfo values
INSTANTIATE_TEST_SUITE_P(
    RecoveryHandlerExecution, RecoveryNotification_ParameterizedErrorReport,
    ::testing::Values(
        recovery::supervision::SupervisionErrorInfo{
            .failedProcessExecutionError = 0,
            .failedSupervisionType = static_cast<uint32_t>(ara::phm::TypeOfSupervision::DeadlineSupervision),
            .failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState"},
        recovery::supervision::SupervisionErrorInfo{
            .failedProcessExecutionError = 999,
            .failedSupervisionType = static_cast<uint32_t>(ara::phm::TypeOfSupervision::AliveSupervision),
            .failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState"},
        recovery::supervision::SupervisionErrorInfo{
            .failedProcessExecutionError = UINT32_MAX,
            .failedSupervisionType = static_cast<uint32_t>(ara::phm::TypeOfSupervision::LogicalSupervision),
            .failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState"}));

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that RecoveryHandler method is not called when the construction of ExecutionErrorEvent within
///   RecoveryHandlerWrapper fails**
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
    EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::warning, _)).Times(1);

    // Step 1
    RecoveryActionTest recoveryActionInstance(defaultInstanceSpecifier);
    ASSERT_THAT(recoveryActionInstance.Offer(), HasValue());

    // Step 2
    ara::exec::mockFGCreationSuccessCondition = false;

    // Step 3 + 4
    EXPECT_CALL(recoveryActionInstance, RecoveryHandler(_, _)).Times(0);
    auto recoveryProxy = getProxy();
    auto futureRecoveryHandlerWrapperResult = recoveryProxy->RecoveryHandlerWrapper(defaultErrorInfo);

    // Step 5
    ASSERT_TRUE(wait_for_future(futureRecoveryHandlerWrapperResult));
    ASSERT_THAT(futureRecoveryHandlerWrapperResult.get().isSuccess, Eq(false));
}

/// @page RecoveryNotificationCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that getGlobalSupervisionStatus() yields kOk before and yields kStopped
///   after the RecoveryHandlerWrapper() method is called, respectively**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|Setup    |Derive a class from ara::phm::RecoveryAction and define the method RecoveryHandler() method.   |
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Scenario: Execution of getGlobalSupervisionStatus() before and after the                            |
///|RecoveryHandlerWrapper() method is called                                                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check the default initialized value of the current global     | TRUE(current global status     |
///|         |supervision status                                            | is initialized to kOK)         |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Offer service and call the RecoveryHandlerWrapper() method    | Offer successful               |
///|         |                                                              | Handler successfully invoked   |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Check if the current global supervision status is set to      | TRUE(current global status     |
///|         |kStopped                                                      | is initialized to kStopped)    |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryNotification_SCT, VerifyGetGlobalSupervisionStatusBehavior)
{
    // Step 1
    RecoveryActionTest recoveryActionInstance(defaultInstanceSpecifier);

    // Step 2
    ASSERT_THAT(recoveryActionInstance.GetGlobalSupervisionStatus(), Eq(ara::phm::GlobalSupervisionStatus::kOK));

    // Step 3
    ASSERT_THAT(recoveryActionInstance.Offer(), HasValue());
    EXPECT_CALL(recoveryActionInstance, RecoveryHandler(_, _)).Times(1);
    auto recoveryProxy = getProxy();
    auto futureRecoveryHandlerWrapperResult = recoveryProxy->RecoveryHandlerWrapper(defaultErrorInfo);
    ASSERT_TRUE(wait_for_future(futureRecoveryHandlerWrapperResult));
    ASSERT_THAT(futureRecoveryHandlerWrapperResult.get().isSuccess, Eq(true));

    // Step 4
    ASSERT_THAT(recoveryActionInstance.GetGlobalSupervisionStatus(), Eq(ara::phm::GlobalSupervisionStatus::kStopped));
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

    delete logging::s_mockISafetyLogger_p;

    return result;
}
