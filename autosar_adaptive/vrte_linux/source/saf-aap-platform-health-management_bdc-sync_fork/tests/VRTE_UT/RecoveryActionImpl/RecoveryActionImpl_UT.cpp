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

#include <cstring>

#include "MockFunctionGroup.hpp"
#include "MockISafetyLogger.hpp"
#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "libcpp/MockNewDeleteOperators.hpp"

using ::testing::_;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArgReferee;

using namespace ara::phm;
using namespace bosch::vrte::saf;

namespace ara
{
namespace phm
{

/// @brief The following are the stub implementation for RecoveryAction methods
/// @note The reason why Mock of RecoveryAction class is not used here is that the mock of RecoveryAction
/// class contains stub definition of the RecoveryActionImpl class which would then conflict with the real
/// RecoveryActionImpl class method definitions in this UT.
RecoveryAction::RecoveryAction(const ara::core::InstanceSpecifier& instance) noexcept(false)
{
    static_cast<void>(instance);
}

RecoveryAction::RecoveryAction(RecoveryAction&& ra) noexcept
{
    static_cast<void>(ra);
}

RecoveryAction& RecoveryAction::operator=(RecoveryAction&& ra) noexcept
{
    static_cast<void>(ra);
    return *this;
}

RecoveryAction::~RecoveryAction() noexcept
{
}

ara::core::Result<void> RecoveryAction::Offer() noexcept(true)
{
    ara::core::Result<void> offerResult;
    return offerResult;
}

void RecoveryAction::StopOffer() noexcept(true)
{
}

ara::core::Result<GlobalSupervisionStatus> RecoveryAction::GetGlobalSupervisionStatus(void) const noexcept(true)
{
    ara::core::Result<GlobalSupervisionStatus> getGlobalSupervisionStatusResult{GlobalSupervisionStatus::kDeactivated};
    return getGlobalSupervisionStatusResult;
}

}  // namespace phm
}  // namespace ara

namespace tests
{
namespace unittests
{

/// @brief Unit Test of RecoveryActionImpl class
///
/// @page RecoveryActionImplUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: RecoveryActionImpl_UT
///     :id: TS_CLASS_RecoveryActionImpl
///     :status: accepted
///     :tests: SC_ARA_PHM_RECOVERY-NOTIFICATION
///
///     **Test Scope**
///
///         This unit test case is to verify interfacing of the generated ara::com RecoveryActionSkeleton class with
///         PHM Recovery notification, using RecoveryActionImpl class
///
///     **Test Design**
///
///         Google test with mocked interfaces for RecoveryAction and RecoveryActionSkeleton classes.
///
///     **Test cases**
///
///     .. doxygenpage:: RecoveryActionImplUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}

/// @brief Test wrapper class for ara::phm::RecoveryAction, to provide a dummy implementation of the
/// RecoveryHandler method
class RecoveryActionTestWrapper : public RecoveryAction
{
public:
    RecoveryActionTestWrapper(const ara::core::InstanceSpecifier& instance) : ara::phm::RecoveryAction(instance)
    {
    }

    RecoveryActionTestWrapper(const RecoveryActionTestWrapper&) = delete;
    RecoveryActionTestWrapper(RecoveryActionTestWrapper&&) noexcept = default;
    RecoveryActionTestWrapper& operator=(const RecoveryActionTestWrapper&) & = delete;
    RecoveryActionTestWrapper& operator=(RecoveryActionTestWrapper&&) & noexcept = default;

    void RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                         ara::phm::TypeOfSupervision supervision) override;
};

/// @brief GMock of Test wrapper class for ara::phm::RecoveryAction, such that EXPECT_CALL(...) can be performed
/// on the ara::phm::RecoveryAction::RecoveryHandler method
class MockRecoveryActionTestWrapper : public RecoveryActionTestWrapper
{
public:
    MockRecoveryActionTestWrapper(const ara::core::InstanceSpecifier& instance) : RecoveryActionTestWrapper(instance)
    {
    }

    MockRecoveryActionTestWrapper(const MockRecoveryActionTestWrapper&) = delete;
    MockRecoveryActionTestWrapper(MockRecoveryActionTestWrapper&&) noexcept = default;
    MockRecoveryActionTestWrapper& operator=(const MockRecoveryActionTestWrapper&) & = delete;
    MockRecoveryActionTestWrapper& operator=(MockRecoveryActionTestWrapper&&) & noexcept = default;

    MOCK_METHOD2(RecoveryHandler,
                 void(const ara::exec::ExecutionErrorEvent& executionError, TypeOfSupervision supervision));
};

ara::core::StringView s_mockServiceInstanceSpecifierPath(
    "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
    "StmAdaptiveApp/PPortActionRedAlert");

ara::core::InstanceSpecifier s_mockServiceInstanceSpecifier{
    ara::core::InstanceSpecifier::Create(s_mockServiceInstanceSpecifierPath).Value()};

MockRecoveryActionTestWrapper* s_mockRecoveryAction_p{
    new MockRecoveryActionTestWrapper(s_mockServiceInstanceSpecifier)};

void RecoveryActionTestWrapper::RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                                                ara::phm::TypeOfSupervision supervision)
{
    s_mockRecoveryAction_p->RecoveryHandler(executionError, supervision);
}

class RecoveryActionImpl_UT : public ::testing::Test
{
protected:
    RecoveryActionImpl_UT()
    {
        // Do nothing
    }
    void SetUp()
    {
        // Do nothing
    }
    void TearDown()
    {
        // Do nothing
    }
    ~RecoveryActionImpl_UT()
    {
        // Do nothing
    }
};

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of RecoveryActionImpl class, along with the extraction of port prototype
/// name from the given input Recovery Handler service instance specifier path.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario 1: Construction of RecoveryActionImpl and RecoveryActionSkeleton classes with             |
///|instance specifier containing PPortPrototype name*                                                       |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///|         |using the instance specifier containing PortPrototype name    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check if the construction of RecoveryActionImpl and           |  TRUE(RecoveryActionSkeleton   |
///|         |RecoveryActionSkeleton classes are successful and the         |  class was constructed with    |
///|         |by verifying that the PPortPrototype name was extracted from  |  the PPortPrototype name from  |
///|         |the input instance specifier string and passed on to the      |  the instance specifier string)|
///|         |RecoveryActionSkeleton class constructor                      |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Check the default initialization of the class members         |                                |
///|         |constructor                                                   |  1. Current global supervision |
///|         |                                                              |     status is initialized to   |
///|         |                                                              |     kOk                        |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}

TEST_F(RecoveryActionImpl_UT, VerifyConstruction)
{
    // ****** Test Scenario 1: Construction of RecoveryActionImpl and RecoveryActionSkeleton classes *************
    // ******************* with PPortPrototype name having less than 64 characters *******************************
    ara::core::StringView serviceInstanceSpecifierPath(
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert");

    ara::core::InstanceSpecifier serviceInstance{
        ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value()};

    RecoveryActionTestWrapper recoveryActionInstance(serviceInstance);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, serviceInstance);

    // Verify that the RecoveryActionSkeleton class was constructed with the expected instance identifier
    // (the expected instance identifier is the last token of the input instance specifier string)
    EXPECT_STREQ(recovery::supervision::skeleton::s_mockServiceInstanceIdentifierResult.data(),
                 "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/StmAdaptiveApp/PPortActionRedAlert");

    // Verify the default initialization of current global supervision status
    EXPECT_EQ(recoveryActionImplInstance.getGlobalSupervisionStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // ****** Test Scenario 2: Construction of RecoveryActionImpl and RecoveryActionSkeleton classes *************
    // ******************* with PPortPrototype name having exactly 64 characters *********************************
    serviceInstanceSpecifierPath =
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlertAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbc";

    serviceInstance = ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value();

    RecoveryActionTestWrapper recoveryActionInstance_2(serviceInstance);
    RecoveryActionImpl recoveryActionImplInstance_2(&recoveryActionInstance_2, serviceInstance);

    // Verify that the RecoveryActionSkeleton class was constructed with the expected instance identifier
    // (the expected instance identifier contains only the first 64 characters of the PPort prototype name)
    EXPECT_STREQ(recovery::supervision::skeleton::s_mockServiceInstanceIdentifierResult.data(),
                 "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
                 "StmAdaptiveApp/PPortActionRedAlertAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbc");

    // Verify the default initialization of current global supervision status
    EXPECT_EQ(recoveryActionImplInstance_2.getGlobalSupervisionStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    serviceInstanceSpecifierPath =
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlertAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcX";

    serviceInstance = ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value();

    RecoveryActionTestWrapper recoveryActionInstance_3(serviceInstance);
    RecoveryActionImpl recoveryActionImplInstance_3(&recoveryActionInstance_3, serviceInstance);

    EXPECT_STREQ(recovery::supervision::skeleton::s_mockServiceInstanceIdentifierResult.data(),
                 "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
                 "StmAdaptiveApp/PPortActionRedAlertAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcX");

    // Verify the default initialization of current global supervision status
    EXPECT_EQ(recoveryActionImplInstance_3.getGlobalSupervisionStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of RecoveryHandlerWrapper() method.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario 1: Execution of RecoveryHandlerWrapper() method when the pre-construct of                 |
///|ara::exec::ExecutionErrorEvent structure succeeds for the given service instance specifier*              |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Set the test condition so that the pre-construct of the       |  None                          |
///|         |ara::exec::ExecutionErrorEvent succeeds                       |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Set the test value process execution error information        |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Check if the method ara::phm::RecoveryAction::RecoveryHandler |  TRUE(RecoveryHandler method   |
///|         |method was called with the same type of failed supervision    |  was called with the same      |
///|         |which was passed to the RecoveryHandlerWrapper() method       |  supervision type)             |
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
///|*Test Scenario 2: Execution of RecoveryHandlerWrapper() method when the pre-construct of                 |
///|ara::exec::ExecutionErrorEvent structure fails for the given service instance specifier*                 |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Set the test condition so that the pre-construct of the       |  None                          |
///|         |ara::exec::ExecutionErrorEvent fails                          |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Set the test value process execution error information        |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Check if the method ara::phm::RecoveryAction::RecoveryHandler |  TRUE(RecoveryHandler method   |
///|         |method was NOT called                                         |  was NOT called)               |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      6  |Check if the method RecoveryHandlerWrapper()                  |                                |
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
TEST_F(RecoveryActionImpl_UT, VerifyRecoveryHandlerWrapper)
{
    bool isRecoveryHandlerExecutionSuccess{false};

    // ******** Test Scenario 1: When the Preconstruct of FunctionGroup class succeeds **********************
    // ******** for the given FG metamodel identifier *******************************************************
    RecoveryActionTestWrapper recoveryActionInstance(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, s_mockServiceInstanceSpecifier);

    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo;

    // Set the supervision error information to be sent to the RecoveryHandler method
    // **************** Case-1: When a deadline supervision error is reported **************************
    testSupervisionErrorInfo.failedProcessExecutionError = 0U;
    testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::DeadlineSupervision);

    // Set the test condition so that the pre-construct of the ara::exec::ExecutionErrorEvent succeeds
    ara::exec::mockFGCreationSuccessCondition = true;
    auto expectedFailedSupervisionType = ara::phm::TypeOfSupervision::DeadlineSupervision;

    // Verify if the method ara::phm::RecoveryAction::RecoveryHandler was called
    EXPECT_CALL(*s_mockRecoveryAction_p, RecoveryHandler(_, expectedFailedSupervisionType)).Times(1);

    auto futureRecoveryHandlerWrapperResult =
        recoveryActionImplInstance.RecoveryHandlerWrapper(testSupervisionErrorInfo);

    // Lambda expression to read the result of the recovery handler execution using the future object
    auto readRecoveryHandlerResult = [&]() -> void {
        isRecoveryHandlerExecutionSuccess = futureRecoveryHandlerWrapperResult.get().isSuccess;
    };

    // Verify the result of the call to RecoveryHandlerWrapper method using its ara::core::Future object
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.valid(), true);
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.is_ready(), true);

    EXPECT_NO_THROW(readRecoveryHandlerResult());
    EXPECT_EQ(isRecoveryHandlerExecutionSuccess, true);

    // **************** Case-2: When an alive supervision error is reported **************************
    testSupervisionErrorInfo.failedProcessExecutionError = 999U;
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::AliveSupervision);
    expectedFailedSupervisionType = ara::phm::TypeOfSupervision::AliveSupervision;

    // Verify if the method ara::phm::RecoveryAction::RecoveryHandler was called
    EXPECT_CALL(*s_mockRecoveryAction_p, RecoveryHandler(_, expectedFailedSupervisionType)).Times(1);

    futureRecoveryHandlerWrapperResult = recoveryActionImplInstance.RecoveryHandlerWrapper(testSupervisionErrorInfo);

    // Verify the result of the call to RecoveryHandlerWrapper method using its ara::core::Future object
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.valid(), true);
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.is_ready(), true);

    isRecoveryHandlerExecutionSuccess = false;

    EXPECT_NO_THROW(readRecoveryHandlerResult());
    EXPECT_EQ(isRecoveryHandlerExecutionSuccess, true);

    // **************** Case-3: When a logical supervision error is reported **************************
    testSupervisionErrorInfo.failedProcessExecutionError = UINT32_MAX;
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::LogicalSupervision);
    expectedFailedSupervisionType = ara::phm::TypeOfSupervision::LogicalSupervision;

    // Verify if the method ara::phm::RecoveryAction::RecoveryHandler was called
    EXPECT_CALL(*s_mockRecoveryAction_p, RecoveryHandler(_, expectedFailedSupervisionType)).Times(1);

    futureRecoveryHandlerWrapperResult = recoveryActionImplInstance.RecoveryHandlerWrapper(testSupervisionErrorInfo);

    // Verify the result of the call to RecoveryHandlerWrapper method using its ara::core::Future object
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.valid(), true);
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.is_ready(), true);

    isRecoveryHandlerExecutionSuccess = false;

    EXPECT_NO_THROW(readRecoveryHandlerResult());
    EXPECT_EQ(isRecoveryHandlerExecutionSuccess, true);

    // ******** Test Scenario 2: When the Preconstruct of FunctionGroup class fails ****************************
    // ******** for the given FG metamodel identifier **********************************************************
    EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::warning, _)).Times(1);
    RecoveryActionTestWrapper recoveryActionInstance_2(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance_2(&recoveryActionInstance_2, s_mockServiceInstanceSpecifier);

    // Set the supervision error information to be sent to the RecoveryHandler method
    testSupervisionErrorInfo.failedProcessExecutionError = 999U;
    testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::AliveSupervision);

    // Set the test condition so that the pre-construct of the ara::exec::ExecutionErrorEvent fails
    ara::exec::mockFGCreationSuccessCondition = false;
    expectedFailedSupervisionType = ara::phm::TypeOfSupervision::AliveSupervision;

    // Verify if the method ara::phm::RecoveryAction::RecoveryHandler was NOT called
    EXPECT_CALL(*s_mockRecoveryAction_p, RecoveryHandler(_, expectedFailedSupervisionType)).Times(0);

    futureRecoveryHandlerWrapperResult = recoveryActionImplInstance_2.RecoveryHandlerWrapper(testSupervisionErrorInfo);

    // Reset the test condition so that the pre-construct
    ara::exec::mockFGCreationSuccessCondition = true;

    // Verify the result of the call to RecoveryHandlerWrapper method using its ara::core::Future object
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.valid(), true);
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.is_ready(), true);

    isRecoveryHandlerExecutionSuccess = true;

    EXPECT_NO_THROW(readRecoveryHandlerResult());
    EXPECT_EQ(isRecoveryHandlerExecutionSuccess, false);
}

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of getGlobalSupervisionStatus() method.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario 1: Execution of getGlobalSupervisionStatus() method when the                              |
///|RecoveryHandlerWrapper() method is not called (default initialized value)*                               |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check the default initialized value of the current global     | TRUE(current global status     |
///|         |supervision status                                            | is initialized to kOK)         |
///+---------+--------------------------------------------------------------+--------------------------------+
///|*Test Scenario 2: Execution of getGlobalSupervisionStatus() method when the                              |
///|RecoveryHandlerWrapper() method was called*                                                              |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     | None                           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Set the test condition so that the pre-construct of the       | None                           |
///|         |ara::exec::ExecutionErrorEvent succeeds                       |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Call the RecoveryHandlerWrapper() method                      | None                           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Check if the current global supervision status is set to      | TRUE(current global status     |
///|         |'kStopped'                                                    | is initialized to kStopped)    |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryActionImpl_UT, VerifyGetGlobalSupervisionStatus)
{
    // ******************* Test Scenario 1: When the RecoveryHandlerWrapper() method was not yet called ***********
    RecoveryActionTestWrapper recoveryActionInstance(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, s_mockServiceInstanceSpecifier);

    // Verify that the global supervision status reported is 'kOK' since the RecoveryHandlerWrapper() method
    // was not called (default initialized global supervision status)
    EXPECT_EQ(recoveryActionImplInstance.getGlobalSupervisionStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // ******************* Test Scenario 2: When the RecoveryHandlerWrapper() method was called ********************
    RecoveryActionTestWrapper recoveryActionInstance_2(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance_2(&recoveryActionInstance_2, s_mockServiceInstanceSpecifier);

    // Set the supervision error information to be sent to the RecoveryHandler method
    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo;
    testSupervisionErrorInfo.failedProcessExecutionError = 0U;
    testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::DeadlineSupervision);

    // Set the test condition so that the pre-construct of the ara::exec::ExecutionErrorEvent succeeds
    ara::exec::mockFGCreationSuccessCondition = true;

    // Verify if the method ara::phm::RecoveryAction::RecoveryHandler was NOT called
    EXPECT_CALL(*s_mockRecoveryAction_p, RecoveryHandler(_, _)).Times(1);

    static_cast<void>(recoveryActionImplInstance_2.RecoveryHandlerWrapper(testSupervisionErrorInfo));

    // Verify that the global supervision status reported is 'kStopped' since the RecoveryHandlerWrapper() method
    // was already called
    EXPECT_EQ(recoveryActionImplInstance_2.getGlobalSupervisionStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    /// @todo Add further test cases for other global supervision status when the RecoveryActionImpl class supports
    /// retrieving of other global supervision status. Currently, it supports only 'kOK' and 'kStopped' states
}

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of offerRecoveryHandlerService() method.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario 1: Verify method offerRecoveryHandlerService() is called and returns an empty result*     |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Call the method offerRecoveryHandlerService() one or more     | result.HasValue(TRUE)          |
///|         |times                                                         |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Check if the OfferService() method from RecoveryActionSkeleton| TRUE(OfferService() method     |
///|         |class was called the same number of times                     | was called the same number of  |
///|         |                                                              | times)                         |
///+---------+--------------------------------------------------------------+--------------------------------+
///|*Test Scenario 2: Verify method offerRecoveryHandlerService() is called and returns a                    |
///|a specific error code*                                                                                   |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Call the method offerRecoveryHandlerService() one or more     | result.HasValue(FALSE)         |
///|         |times                                                         |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Check if the OfferService() method from RecoveryActionSkeleton| TRUE(OfferService() method     |
///|         |class was called the same number of times                     | was called the same number of  |
///|         |                                                              | times)                         |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryActionImpl_UT, VerifyOfferRecoveryHandlerService)
{
    RecoveryActionTestWrapper recoveryActionInstance(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, s_mockServiceInstanceSpecifier);

    ara::core::Result<void> expectedResultOk;
    ara::core::Result<void> expectedResultError(ara::core::CoreErrc::kInvalidArgument);
    ara::core::Result<void> result;

    // *****Test Scenario 1: Verify method offerRecoveryHandlerService() is called and returns an empty result*****
    // *************** When the offerRecoveryHandlerService() is called  once ******************
    EXPECT_CALL(*recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p, OfferService())
        .Times(1)
        .WillOnce(Return(expectedResultOk));

    result = recoveryActionImplInstance.offerRecoveryHandlerService();
    EXPECT_EQ(result.HasValue(), true);

    // *************** When the offerRecoveryHandlerService() is called more than once ******************
    EXPECT_CALL(*recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p, OfferService()).Times(2);

    recoveryActionImplInstance.offerRecoveryHandlerService();
    recoveryActionImplInstance.offerRecoveryHandlerService();

    // *****Test Scenario 2: Verify method offerRecoveryHandlerService() is called and returns a ******
    // *****a specific error code *****
    // *************** When the offerRecoveryHandlerService() is called  once ******************
    EXPECT_CALL(*recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p, OfferService())
        .Times(1)
        .WillOnce(Return(expectedResultError));

    result = recoveryActionImplInstance.offerRecoveryHandlerService();
    EXPECT_EQ(result.HasValue(), false);
}

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of stopOfferRecoveryHandlerService() method.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Call the method stopOfferRecoveryHandlerService() one or more | None                           |
///|         |times                                                         |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Check if the StopOfferService() method from                   | TRUE(StopOfferService() method |
///|         |RecoveryActionSkeleton class was called the same number of    | was called the same number of  |
///|         |times                                                         | times)                         |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryActionImpl_UT, VerifyStopOfferRecoveryHandlerService)
{
    RecoveryActionTestWrapper recoveryActionInstance(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, s_mockServiceInstanceSpecifier);

    // *************** When the stopOfferRecoveryHandlerService() is called  once ******************
    EXPECT_CALL(*recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p, StopOfferService()).Times(1);

    recoveryActionImplInstance.stopOfferRecoveryHandlerService();

    // *************** When the stopOfferRecoveryHandlerService() is called more than once ******************
    EXPECT_CALL(*recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p, StopOfferService()).Times(2);

    recoveryActionImplInstance.stopOfferRecoveryHandlerService();
    recoveryActionImplInstance.stopOfferRecoveryHandlerService();
}

/// @page RecoveryActionImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of updateRecoveryActionInstance() method.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario 1: Behavior of RecoveryHandlerWrapper() method using the RecoveryAction class instance    |
///|which was initialized during construction of RecoveryActionImpl class (when                              |
///|updateRecoveryActionInstance() method was not called)*                                                   |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryActionImpl class     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Set the test condition so that the pre-construct of the       |  None                          |
///|         |ara::exec::ExecutionErrorEvent succeeds                       |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Set the test value process execution error information        |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Check if the method ara::phm::RecoveryAction::RecoveryHandler |  TRUE(RecoveryHandler method   |
///|         |method was called with the same type of failed supervision    |  was called with the same      |
///|         |which was passed to the RecoveryHandlerWrapper() method       |  supervision type)             |
///|         |(this method will be called on the RecoveryAction instance)   |                                |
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
///|*Test Scenario 2: Behavior of RecoveryHandlerWrapper() method using the RecoveryAction class instance    |
///|which was updated by call to updateRecoveryActionInstance() method*                                      |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Update the internal RecoveryAction class instance in the      |  None                          |
///|         |previously created ara::phm::RecoveryActionImpl class object  |                                |
///|         |by calling the method updateRecoveryActionInstance()          |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Set the test condition so that the pre-construct of the       |  None                          |
///|         |ara::exec::ExecutionErrorEvent succeeds                       |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Set the test value process execution error information        |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      4  |Call the RecoveryHandlerWrapper() method                      |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      5  |Check if the method ara::phm::RecoveryAction::RecoveryHandler |  TRUE(RecoveryHandler method   |
///|         |method was still called with the same type of failed          |  was called with the same      |
///|         |supervision which was passed to the RecoveryHandlerWrapper()  |  supervision type)             |
///|         |(this method will be called on the RecoveryAction instance)   |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      6  |Check if the method RecoveryHandlerWrapper()                  |                                |
///|         |method still returned with a valid ara::core::Future result   |  1. Future result is valid     |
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
TEST_F(RecoveryActionImpl_UT, VerifyUpdateRecoveryActionInstance)
{
    bool isRecoveryHandlerExecutionSuccess{false};

    // ***** Test Scenario 1: Execution of RecoveryHandlerWrapper with the initial instance of RecoveryAction class
    // ******
    RecoveryActionTestWrapper recoveryActionInstance(s_mockServiceInstanceSpecifier);
    RecoveryActionImpl recoveryActionImplInstance(&recoveryActionInstance, s_mockServiceInstanceSpecifier);

    // Set the supervision error information to be sent to the RecoveryHandler method
    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo;

    testSupervisionErrorInfo.failedProcessExecutionError = 0U;
    testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::DeadlineSupervision);

    // Set the test condition so that the pre-construct of the ara::exec::ExecutionErrorEvent succeeds
    ara::exec::mockFGCreationSuccessCondition = true;
    auto expectedFailedSupervisionType = ara::phm::TypeOfSupervision::DeadlineSupervision;

    // Verify if the method ara::phm::RecoveryAction::RecoveryHandler was called
    EXPECT_CALL(*s_mockRecoveryAction_p, RecoveryHandler(_, expectedFailedSupervisionType)).Times(1);

    auto futureRecoveryHandlerWrapperResult =
        recoveryActionImplInstance.RecoveryHandlerWrapper(testSupervisionErrorInfo);

    // Lambda expression to read the result of the recovery handler execution using the future object
    auto readRecoveryHandlerResult = [&]() -> void {
        isRecoveryHandlerExecutionSuccess = futureRecoveryHandlerWrapperResult.get().isSuccess;
    };

    // Verify the result of the call to RecoveryHandlerWrapper method using its ara::core::Future object
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.valid(), true);
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.is_ready(), true);

    EXPECT_NO_THROW(readRecoveryHandlerResult());
    EXPECT_EQ(isRecoveryHandlerExecutionSuccess, true);

    // ***** Test Scenario 2: Execution of RecoveryHandlerWrapper with a new instance of RecoveryAction class ********
    s_mockServiceInstanceSpecifierPath =
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlertAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbcXyzAbc";

    s_mockServiceInstanceSpecifier = ara::core::InstanceSpecifier::Create(s_mockServiceInstanceSpecifierPath).Value();

    RecoveryActionTestWrapper recoveryActionInstance_2(s_mockServiceInstanceSpecifier);

    // Update the instance of RecoveryAction class in the previous object of RecoveryActionImpl class
    recoveryActionImplInstance.updateRecoveryActionInstance(&recoveryActionInstance_2);

    // Set the supervision error information to be sent to the RecoveryHandler method
    testSupervisionErrorInfo.failedProcessExecutionError = 15654U;
    testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::LogicalSupervision);

    // Set the test condition so that the pre-construct of the ara::exec::ExecutionErrorEvent succeeds
    ara::exec::mockFGCreationSuccessCondition = true;
    expectedFailedSupervisionType = ara::phm::TypeOfSupervision::LogicalSupervision;

    // Verify if the method ara::phm::RecoveryAction::RecoveryHandler was called (on the updated RecoveryAction class
    // object)
    EXPECT_CALL(*s_mockRecoveryAction_p, RecoveryHandler(_, expectedFailedSupervisionType)).Times(1);

    futureRecoveryHandlerWrapperResult = recoveryActionImplInstance.RecoveryHandlerWrapper(testSupervisionErrorInfo);

    // Verify the result of the call to RecoveryHandlerWrapper method using its ara::core::Future object
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.valid(), true);
    EXPECT_EQ(futureRecoveryHandlerWrapperResult.is_ready(), true);

    EXPECT_NO_THROW(readRecoveryHandlerResult());
    EXPECT_EQ(isRecoveryHandlerExecutionSuccess, true);
}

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

    delete recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p;
    delete tests::unittests::s_mockRecoveryAction_p;
    delete logging::s_mockISafetyLogger_p;

    return retval;
}
