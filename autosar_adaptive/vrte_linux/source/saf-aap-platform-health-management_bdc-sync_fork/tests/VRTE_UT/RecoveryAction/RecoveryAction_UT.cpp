//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <ara/core/core_error_domain.h>

#include "MockRecoveryActionImpl.hpp"
#include "ara/phm/phm_error_domain.h"
#include "ara/phm/recovery_action.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "libcpp/MockNewDeleteOperators.hpp"

using ::testing::_;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArgReferee;

using namespace ara::phm;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of RecoveryAction class
///
/// @page RecoveryActionUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: RecoveryAction_UT
///     :id: TS_CLASS_RecoveryAction
///     :status: accepted
///     :tests:
///        SC_ARA_PHM_RECOVERY-NOTIFICATION,
///        SWS_PHM_01240,
///        SWS_PHM_01146
///
///     **Test Scope**
///
///         This unit test case is to verify the functionalities of ara::phm::RecoveryAction class
///
///     **Test Design**
///
///         Google test with mocked interfaces for RecoveryActionImpl, RecoveryActionSkeleton
///         and FunctionGroup classes.
///
///     **Test cases**
///
///     .. doxygenpage:: RecoveryActionUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class RecoveryAction_UT : public ::testing::Test
{
protected:
    RecoveryAction_UT()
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
    ~RecoveryAction_UT()
    {
        // Do nothing
    }
};

/// @brief Helper function to test the functionality of RecoveryAction class during move construction and move
/// assignment operations.
void verifyFunctionalityInMoveOperations(ara::phm::RecoveryAction& f_sourceRecoveryActionInstance_r,
                                         ara::phm::RecoveryAction& f_movedRecoveryActionInstance_r)
{
    // *********** Offering service is successful using the move constructed/assigned object ***********
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(1);

    auto offerResult = f_movedRecoveryActionInstance_r.Offer();

    // Verify if the call to Offer() was successful
    EXPECT_EQ(offerResult.HasValue(), true);

    // *********** Stop offering service is successful using the move constructed/assigned object ***********
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(1);

    f_movedRecoveryActionInstance_r.StopOffer();

    // *********** Get Global Supervision Status kOK using the move constructed/assigned object ***********
    auto expectedGlobalSupResult = ara::phm::GlobalSupervisionStatus::kOK;

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, getGlobalSupervisionStatus())
        .Times(1)
        .WillOnce(Return(expectedGlobalSupResult));

    auto resultOfGetGlobalSupervisionStatus = f_movedRecoveryActionInstance_r.GetGlobalSupervisionStatus();

    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), true);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Value(), ara::phm::GlobalSupervisionStatus::kOK);

    // *********** Get Global Supervision Status kDeactivated using the move constructed/assigned object ***********
    expectedGlobalSupResult = ara::phm::GlobalSupervisionStatus::kDeactivated;

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, getGlobalSupervisionStatus())
        .Times(1)
        .WillOnce(Return(expectedGlobalSupResult));

    resultOfGetGlobalSupervisionStatus = f_movedRecoveryActionInstance_r.GetGlobalSupervisionStatus();

    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), true);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Value(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // *********** Get Global Supervision Status kFailed using the move constructed/assigned object ***********
    expectedGlobalSupResult = ara::phm::GlobalSupervisionStatus::kFailed;

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, getGlobalSupervisionStatus())
        .Times(1)
        .WillOnce(Return(expectedGlobalSupResult));

    resultOfGetGlobalSupervisionStatus = f_movedRecoveryActionInstance_r.GetGlobalSupervisionStatus();

    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), true);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Value(), ara::phm::GlobalSupervisionStatus::kFailed);

    // *********** Get Global Supervision Status kExpired using the move constructed/assigned object ***********
    expectedGlobalSupResult = ara::phm::GlobalSupervisionStatus::kExpired;

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, getGlobalSupervisionStatus())
        .Times(1)
        .WillOnce(Return(expectedGlobalSupResult));

    resultOfGetGlobalSupervisionStatus = f_movedRecoveryActionInstance_r.GetGlobalSupervisionStatus();

    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), true);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Value(), ara::phm::GlobalSupervisionStatus::kExpired);

    // *********** Get Global Supervision Status kStopped using the move constructed/assigned object ***********
    expectedGlobalSupResult = ara::phm::GlobalSupervisionStatus::kStopped;

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, getGlobalSupervisionStatus())
        .Times(1)
        .WillOnce(Return(expectedGlobalSupResult));

    resultOfGetGlobalSupervisionStatus = f_movedRecoveryActionInstance_r.GetGlobalSupervisionStatus();

    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), true);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Value(), ara::phm::GlobalSupervisionStatus::kStopped);

    // *********** Method calls from the original object are not possible anymore ***********
    // *********** if source and moved objects are different (no self reference cases) ***********
    if (&f_sourceRecoveryActionInstance_r != &f_movedRecoveryActionInstance_r)
    {
        EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(0);
        EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(0);
        EXPECT_CALL(*s_mockRecoveryActionImpl_p, getGlobalSupervisionStatus()).Times(0);

        offerResult = f_sourceRecoveryActionInstance_r.Offer();

        EXPECT_EQ(offerResult.HasValue(), false);
        EXPECT_EQ(offerResult.Error(), ara::phm::PhmErrc::kOfferFailed);

        f_sourceRecoveryActionInstance_r.StopOffer();

        resultOfGetGlobalSupervisionStatus = f_sourceRecoveryActionInstance_r.GetGlobalSupervisionStatus();

        EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), false);
        EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Error(), ara::phm::PhmErrc::kServiceNotAvailable);
    }
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of RecoveryAction class.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario 1: Successful construction of RecoveryAction class*                                       |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check if the construction of RecoveryAction class             |  TRUE(The public APIs of the   |
///|         |is successful by verifying that the public APIs can be        |  class are executed with       |
///|         |executed successfully with the created object.                |  desired outcome when called   |
///|         |                                                              |  using the object of the       |
///|         |                                                              |  RecoveryAction class)         |
///+---------+--------------------------------------------------------------+--------------------------------+
///|*Test Scenario 2: Failed construction of RecoveryAction class, due to insufficient heap memory*          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Set the test condition to true which would induce             |  None                          |
///|         |std::bad_alloc exception when the 'new' operator              |                                |
///|         |is called during the construction of RecoveryAction class     |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Check if the construction of RecoveryAction class             |  RecoveryAction construction   |
///|         |is NOT successful by verifying std::bad_alloc exception is    |  fails with std::bad_alloc     |
///|         |thrown.                                                       |  exception                     |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, VerifyConstruction)
{
    ara::core::StringView serviceInstanceSpecifierPath(
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert");

    ara::core::InstanceSpecifier serviceInstance{
        ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value()};

    // **************** Test Scenario 1: Successful construction of RecoveryAction class ***********
    RecoveryActionTestWrapper recoveryActionInstance(serviceInstance);

    // *************** Verification of Offer() when the construction is successful *****************
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(1);

    auto offerResult = recoveryActionInstance.Offer();

    // Verify if the call to Offer() was successful
    EXPECT_EQ(offerResult.HasValue(), true);

    // *************** Verification of StopOffer() when the construction is successful *****************
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(1);

    recoveryActionInstance.StopOffer();

    // *************** Verification of GetGlobalSupervisionStatus() when the construction is successful ****
    auto expectedGlobalSupResult = ara::phm::GlobalSupervisionStatus::kOK;

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, getGlobalSupervisionStatus())
        .Times(1)
        .WillOnce(Return(expectedGlobalSupResult));

    auto resultOfGetGlobalSupervisionStatus = recoveryActionInstance.GetGlobalSupervisionStatus();

    // Verify if the call to GetGlobalSupervisionStatus() was successful
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), true);

    // ****Test Scenario 2: Failed construction of RecoveryAction class, due to insufficient heap memory ******
    // Set the test conditions which will trigger std::bad_alloc exception from 'new' operator operating on
    // RecoveryActionImpl object
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(RecoveryActionImpl);

    ASSERT_THROW(RecoveryActionTestWrapper{serviceInstance}, std::bad_alloc);

    // Reset the test conditions to avoid any further std::bad_alloc exceptions from 'new' operator
    s_mockNewfailNewOperation = false;
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of API Offer()**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario: Successful construction of RecoveryAction class*                                         |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check if the calls to Offer() method succeeds                 |  TRUE(The Offer() APIs of the  |
///|         |                                                              |  returns with ara::core::Result|
///|         |                                                              |  object containing no error)   |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, VerifyOffer)
{
    ara::core::StringView serviceInstanceSpecifierPath(
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert");

    ara::core::InstanceSpecifier serviceInstance{
        ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value()};

    // **************** Test Scenario 1: Successful construction of RecoveryAction class ***********
    RecoveryActionTestWrapper recoveryActionInstance(serviceInstance);

    // *************** Verification of Offer() when the construction is successful *****************
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(1);
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(1);

    auto offerResult = recoveryActionInstance.Offer();

    // Verify if the call to Offer() was successful
    EXPECT_EQ(offerResult.HasValue(), true);
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of the destructor together with the API StopOffer()**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario 1: The RecoveryHandler service was not offered*                                           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check if the calls to StopOffer() method doesn't forward      |  TRUE(No calls are forwarded to|
///|         |the calls to stopOfferRecoveryHandlerService() method         |  the RecoveryActionImpl class  |
///|         |of RecoveryActionImpl class, when they are called without     |  method)                       |
///|         |a prior call to Offer() method                                |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|*Test Scenario 2: The RecoveryHandler service was offered*                                               |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check if the calls to StopOffer() method forward              |  TRUE(Calls are forwarded to   |
///|         |the calls to stopOfferRecoveryHandlerService() method         |  the RecoveryActionImpl class  |
///|         |of RecoveryActionImpl class, when they are called with        |  method)                       |
///|         |a prior call to Offer() method                                |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, VerifyDestruction_StopOffer)
{
    ara::core::StringView serviceInstanceSpecifierPath(
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert");

    ara::core::InstanceSpecifier serviceInstance{
        ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value()};

    // **************** Test Scenario 1: The RecoveryHandler service was not offered *****************
    // **************** When the Offer() was not called and StopOffer() is called ********************
    RecoveryActionTestWrapper* recoveryActionInstance_p{new RecoveryActionTestWrapper(serviceInstance)};

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(0);

    // Verify if the call to stopOfferRecoveryHandlerService() from RecoveryActionImpl class was not done
    // when the destructor is invoked
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(0);

    delete recoveryActionInstance_p;

    // ******* When the Offer() was not called as the construction of the object was unsuccessful *********
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(RecoveryActionImpl);

    recoveryActionInstance_p = new RecoveryActionTestWrapper(serviceInstance);

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(0);

    // Verify if the call to stopOfferRecoveryHandlerService() from RecoveryActionImpl class was not done
    // when the destructor is invoked
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(0);

    delete recoveryActionInstance_p;

    // **************** Test Scenario 2: The RecoveryHandler service was offered *********************
    recoveryActionInstance_p = new RecoveryActionTestWrapper(serviceInstance);

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(1);

    auto offerResult = recoveryActionInstance_p->Offer();

    // Verify if the call to Offer() was successful
    EXPECT_EQ(offerResult.HasValue(), true);

    // Verify if the call to stopOfferRecoveryHandlerService() from RecoveryActionImpl class was done
    // when the destructor is invoked
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(1);

    delete recoveryActionInstance_p;
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of API GetGlobalSupervisionStatus()**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario: Successful construction of RecoveryAction class*                                         |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check if the calls to GetGlobalSupervisionStatus() method     |  TRUE(The global supervision   |
///|         |succeeds by returning the values which are returned by        |  status is read successfully   |
///|         |the corresponding method from RecoveryActionImpl class        |  with the values returned by   |
///|         |                                                              |  RecoveryActionImpl class)     |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, VerifyGetGlobalSupervisionStatus)
{
    ara::core::StringView serviceInstanceSpecifierPath(
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert");

    ara::core::InstanceSpecifier serviceInstance{
        ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value()};

    // **************** Test Scenario 1: Successful construction of RecoveryAction class ***********
    RecoveryActionTestWrapper recoveryActionInstance(serviceInstance);

    // *************** When RecoveryActionImpl::getGlobalSupervisionStatus returns kOK *************
    auto expectedGlobalSupResult = ara::phm::GlobalSupervisionStatus::kOK;

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, getGlobalSupervisionStatus())
        .Times(1)
        .WillOnce(Return(expectedGlobalSupResult));

    auto resultOfGetGlobalSupervisionStatus = recoveryActionInstance.GetGlobalSupervisionStatus();

    // Verify if the call to GetGlobalSupervisionStatus() was successful
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), true);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Value(), ara::phm::GlobalSupervisionStatus::kOK);

    // *************** When RecoveryActionImpl::getGlobalSupervisionStatus returns kDeactivated *************
    expectedGlobalSupResult = ara::phm::GlobalSupervisionStatus::kDeactivated;

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, getGlobalSupervisionStatus())
        .Times(1)
        .WillOnce(Return(expectedGlobalSupResult));

    resultOfGetGlobalSupervisionStatus = recoveryActionInstance.GetGlobalSupervisionStatus();

    // Verify if the call to GetGlobalSupervisionStatus() was successful
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), true);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Value(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // *************** When RecoveryActionImpl::getGlobalSupervisionStatus returns kFailed *************
    expectedGlobalSupResult = ara::phm::GlobalSupervisionStatus::kFailed;

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, getGlobalSupervisionStatus())
        .Times(1)
        .WillOnce(Return(expectedGlobalSupResult));

    resultOfGetGlobalSupervisionStatus = recoveryActionInstance.GetGlobalSupervisionStatus();

    // Verify if the call to GetGlobalSupervisionStatus() was successful
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), true);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Value(), ara::phm::GlobalSupervisionStatus::kFailed);

    // *************** When RecoveryActionImpl::getGlobalSupervisionStatus returns kExpired *************
    expectedGlobalSupResult = ara::phm::GlobalSupervisionStatus::kExpired;

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, getGlobalSupervisionStatus())
        .Times(1)
        .WillOnce(Return(expectedGlobalSupResult));

    resultOfGetGlobalSupervisionStatus = recoveryActionInstance.GetGlobalSupervisionStatus();

    // Verify if the call to GetGlobalSupervisionStatus() was successful
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), true);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Value(), ara::phm::GlobalSupervisionStatus::kExpired);

    // *************** When RecoveryActionImpl::getGlobalSupervisionStatus returns kStopped *************
    expectedGlobalSupResult = ara::phm::GlobalSupervisionStatus::kStopped;

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, getGlobalSupervisionStatus())
        .Times(1)
        .WillOnce(Return(expectedGlobalSupResult));

    resultOfGetGlobalSupervisionStatus = recoveryActionInstance.GetGlobalSupervisionStatus();

    // Verify if the call to GetGlobalSupervisionStatus() was successful
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), true);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Value(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the move construction of RecoveryAction class**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Move construct an object of ara::phm::RecoveryAction class    |  None                          |
///|         |from the previously constructed source object                 |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Check if the functionalities of RecoveryAction class          |  TRUE(The public APIs of the   |
///|         |is executed successfully by the move constructed object       |  class are executed with       |
///|         |but not anymore with the source object                        |  desired outcome when called   |
///|         |                                                              |  using only the move           |
///|         |                                                              |  constructed object of         |
///|         |                                                              |  RecoveryAction class)         |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, VerifyMoveConstruction)
{
    ara::core::StringView serviceInstanceSpecifierPath(
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert");

    ara::core::InstanceSpecifier serviceInstance{
        ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value()};

    RecoveryActionTestWrapper recoveryActionInstance_1(serviceInstance);

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, updateRecoveryActionInstance(_)).Times(1);

    RecoveryActionTestWrapper recoveryActionInstance_2 = std::move(recoveryActionInstance_1);

    // Verify all the functionalities of RecoveryAction class using the source and move constructed objects
    verifyFunctionalityInMoveOperations(recoveryActionInstance_1, recoveryActionInstance_2);
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the move assignment of RecoveryAction class**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario 1: Verification of behavior of RecoveryAction class instances with the source object      |
///|and the move assigned object*                                                                            |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Move assign an object of ara::phm::RecoveryAction class       |  None                          |
///|         |from the previously constructed source object                 |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Check if the functionalities of RecoveryAction class          |  TRUE(The public APIs of the   |
///|         |is executed successfully by the move assigned object          |  class are executed with       |
///|         |but not anymore with the source object                        |  desired outcome when called   |
///|         |                                                              |  using only the move           |
///|         |                                                              |  assigned object of            |
///|         |                                                              |  RecoveryAction class)         |
///+---------+--------------------------------------------------------------+--------------------------------+
///|*Test Scenario 2: Move assignment in case of self references*                                            |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Move assign the object with itself (self reference)           |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      3  |Check if the functionalities of RecoveryAction class          |  TRUE(The public APIs of the   |
///|         |is executed successfully by the move assigned object          |  class are executed with       |
///|         |                                                              |  desired outcome when called   |
///|         |                                                              |  using the move                |
///|         |                                                              |  assigned object of            |
///|         |                                                              |  RecoveryAction class)         |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, VerifyMoveAssignment)
{
    ara::core::StringView serviceInstanceSpecifierPath(
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert");

    ara::core::InstanceSpecifier serviceInstance{
        ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value()};

    // ******* Test Scenario 1: Verification of behavior of RecoveryAction class instances: **************
    // ******* 1. With the source object                                                    **************
    // ******* 2. With the move assigned object                                             **************
    RecoveryActionTestWrapper recoveryActionInstance_1(serviceInstance);

    RecoveryActionTestWrapper recoveryActionInstance_2(serviceInstance);

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, updateRecoveryActionInstance(_)).Times(1);

    recoveryActionInstance_2 = std::move(recoveryActionInstance_1);

    // Verify all the functionalities of RecoveryAction class using the source and move assigned objects
    verifyFunctionalityInMoveOperations(recoveryActionInstance_1, recoveryActionInstance_2);

    // ******* Test Scenario 2: Move assignment in case of self references **************
    RecoveryActionTestWrapper recoveryActionInstance_4(serviceInstance);

    recoveryActionInstance_4 = std::move(recoveryActionInstance_4);

    // Verify all the functionalities of RecoveryAction class using the source and move assigned objects
    verifyFunctionalityInMoveOperations(recoveryActionInstance_4, recoveryActionInstance_4);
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
    delete s_mockRecoveryActionInstance_p;
    delete s_mockRecoveryActionImpl_p;

    return retval;
}
