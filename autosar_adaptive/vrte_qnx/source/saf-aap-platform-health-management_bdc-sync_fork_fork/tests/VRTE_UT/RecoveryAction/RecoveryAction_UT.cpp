//================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//================================================================================

#include <ara/core/core_error_domain.h>

#include "MockRecoveryActionImpl.hpp"
#include "ara/phm/phm_error_domain.h"
#include "ara/phm/recovery_action.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "libcpp/MockNewDeleteOperators.hpp"

using ::testing::_;
using ::testing::Eq;
using namespace ara::phm;
using namespace xaap::vrte::saf;

namespace tests
{
namespace unittests
{

// clang-format off
/// @brief Unit Test of RecoveryAction class
///
/// @page RecoveryActionUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: RecoveryAction_UT
///     :id: TS_UT_RECOVERYNOTIFICATION-RECOVERYACTION
///     :status: accepted
///     :tests:
///        SC_ARA_PHM_RECOVERY-NOTIFICATION,
///        SWS_PHM_01240,
///        SWS_PHM_01138,
///        SWS_PHM_01150,
///        SWS_PHM_01152,
///        SWS_PHM_01145
///     :tags:
///        test_req_based,
///        test_boundary,
///        test_equi_class,
///        test_fault_inj,
///        test_interface,
///        test_SWS_SAF_PHM_RECOVERY_ACTION_MEMORY_RESOURCE_CONSTRUCTOR_00042,
///        test_SWS_SAF_PHM_RECOVERY_ACTION_00036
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
///     **Test Method Rationales**
///
///        +-------------------------------------+------------------+-----------------------------------------------------------------+----------------------------------------------------------------------------------------------+
///        | Method                              | Test Method      | Details                                                         | Test case reference                                                                          |
///        +=====================================+==================+=================================================================+==============================================================================================+
///        | RecoveryAction                      | Fault Injection, | | - Successful construction with default memory pool size       | | - `VerifyRecoveryConstruction`_                                                            |
///        | (InstanceSpecifier)                 | Interface,       | | - Error during construction                                   | |                                                                                            |
///        |                                     | Equivalence      | |   - Failure to allocate heap memory                           | | - `VerifyRecoveryConstruction`_                                                            |
///        |                                     |                  | |   - Failure to construct dependent class                      | | - `PropagateExceptions_FromRecoveryActionImplConstruction`_                                |
///        |                                     |                  | |     RecoveryActionImpl                                        | |                                                                                            |
///        +-------------------------------------+------------------+-----------------------------------------------------------------+----------------------------------------------------------------------------------------------+
///        | RecoveryAction                      | Fault Injection, | | - Successful construction with custom memory pool size        | | - `VerifyRecoveryConstruction_WithMemoryResourceSize`_                                     |
///        | (InstanceSpecifier,                 | Interface,       | |   (no boundary test as size is just passed to external        | |                                                                                            |
///        | memory_resource_size)               | Equivalence      | |   class ara::core::pmr::thread_safe_memory_resource )         | |                                                                                            |
///        |                                     |                  | | - Error during construction                                   | |                                                                                            |
///        |                                     |                  | |   - Failure to allocate heap memory                           | | - `VerifyRecoveryConstruction_WithMemoryResourceSize`_                                     |
///        |                                     |                  | |   - Failure to construct dependent class                      | | - `PropagateExceptions_FromRecoveryActionImplConstruction`_                                |
///        |                                     |                  | |     RecoveryActionImpl                                        | |                                                                                            |
///        +-------------------------------------+------------------+-----------------------------------------------------------------+----------------------------------------------------------------------------------------------+
///        | RecoveryAction(RecoveryAction&&)    | Interface        | | /                                                             | | - `VerifyMoveConstruction`_                                                                |
///        |                                     |                  | |                                                               | |                                                                                            |
///        |                                     |                  | |                                                               | |                                                                                            |
///        +-------------------------------------+------------------+-----------------------------------------------------------------+----------------------------------------------------------------------------------------------+
///        | operator=(RecoveryAction&&)         | Interface        | | /                                                             | | - `VerifyMoveAssignment`_                                                                  |
///        |                                     |                  | |                                                               | |                                                                                            |
///        |                                     |                  | |                                                               | |                                                                                            |
///        +-------------------------------------+------------------+-----------------------------------------------------------------+----------------------------------------------------------------------------------------------+
///        | ~RecoveryAction                     | Interface        | | - Destructor stops offering service                           | | - `VerifyDestruction_StopOffer`_                                                           |
///        |                                     |                  | |                                                               | |                                                                                            |
///        |                                     |                  | |                                                               | |                                                                                            |
///        +-------------------------------------+------------------+-----------------------------------------------------------------+----------------------------------------------------------------------------------------------+
///        | RecoveryHandler                     | Interface,       | | - Boundary Test:                                              | | - `InvokeRecoveryHandler_Directly`_                                                        |
///        | (ExecutionErrorEvent,               | Boundary,        | |   - ProcessExecutionError: [0, UINT32]                        | |                                                                                            |
///        | TypeOfSupervision)                  |                  | |   - TypeOfSupervision: [0, 1, 2]                              | |                                                                                            |
///        +-------------------------------------+------------------+-----------------------------------------------------------------+----------------------------------------------------------------------------------------------+
///        | RecoveryHandlerAsync                | Interface,       | | - Boundary Test:                                              | | - `InvokeRecoveryHandler_ViaDefaultAsyncImpl`, `InvokeRecoveryHandlerAsync_ViaDirectCall`_ |
///        | (ExecutionErrorEvent,               | Equivalence,     | |   - ProcessExecutionError: [0, UINT32]                        | |                                                                                            |
///        | TypeOfSupervision)                  | Boundary         | |   - TypeOfSupervision: [0, 1, 2]                              | |                                                                                            |
///        |                                     |                  | |   - Return value: [true, false]                               | |                                                                                            |
///        |                                     |                  | | - Default Implementation used (forward to RecoveryHandler)    | | - `InvokeRecoveryHandler_ViaDefaultAsyncImpl`_                                             |
///        |                                     |                  | | - Custom Implementation used (no forward to RecoveryHandler)  | | - `InvokeRecoveryHandlerAsync_ViaDirectCall`                                               |
///        +-------------------------------------+------------------+-----------------------------------------------------------------+----------------------------------------------------------------------------------------------+
///        | Offer()                             | Fault Injection, | | - Offer successful                                            | | - `VerifyOffer`_                                                                           |
///        |                                     | Interface,       | | - Offer failed                                                | | - `VerifyOffer`_                                                                           |
///        |                                     | Equivalence      | |                                                               | |                                                                                            |
///        +-------------------------------------+------------------+-----------------------------------------------------------------+----------------------------------------------------------------------------------------------+
///        | StopOffer()                         | Interface        | | - StopOffer successful                                        | | - `VerifyDestruction_StopOffer`_                                                           |
///        |                                     |                  | |                                                               | |                                                                                            |
///        |                                     |                  | |                                                               | |                                                                                            |
///        +-------------------------------------+------------------+-----------------------------------------------------------------+----------------------------------------------------------------------------------------------+
///        | GetGlobalSupervisionStatus()        | Interface        | | - Return error kServiceNotAvailable (not implemented)         | | - `VerifyGetGlobalSupervisionStatus`_                                                      |
///        |                                     |                  | |                                                               | |                                                                                            |
///        +-------------------------------------+------------------+-----------------------------------------------------------------+----------------------------------------------------------------------------------------------+
///        | MakeErrorCode(PhmErrc,              | Interface,       | | - Possible values:                                            | | - `VerifyMakeErrorCode`_                                                                   |
///        | SupportDataType)                    | Equivalence,     | |   - PhmErrc: kServiceNotAvailable, kOfferFailed               | |                                                                                            |
///        |                                     | Boundary         | |   - SupportDataType: [0, UINT32_MAX]                          | |                                                                                            |
///        +-------------------------------------+------------------+-----------------------------------------------------------------+----------------------------------------------------------------------------------------------+
///
///     **Test cases**
///
///     .. doxygenpage:: RecoveryActionUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
class RecoveryAction_UT : public ::testing::Test
{
protected:
    RecoveryAction_UT()
    {
        // Do nothing
    }
    void SetUp() override
    {
        // Do nothing
    }
    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(
            recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(s_mockRecoveryActionInstance_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(s_mockRecoveryActionImpl_p));
    }
    ~RecoveryAction_UT()
    {
        // Do nothing
    }

    ara::core::String serviceInstanceSpecifierPath{
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert"};

    ara::core::InstanceSpecifier serviceInstance{
        ara::core::InstanceSpecifier::Create(serviceInstanceSpecifierPath).Value()};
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

    // *********** GetGlobalSupervisionStatus always returns an error using the move constructed/assigned object
    // ***********
    auto resultOfGetGlobalSupervisionStatus = f_movedRecoveryActionInstance_r.GetGlobalSupervisionStatus();

    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), false);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Error(), ara::phm::PhmErrc::kServiceNotAvailable);

    // *********** Method calls from the original object are not possible anymore ***********
    // *********** if source and moved objects are different (no self reference cases) ***********
    if (&f_sourceRecoveryActionInstance_r != &f_movedRecoveryActionInstance_r)
    {
        EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(0);
        EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(0);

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
/// _`VerifyRecoveryConstruction`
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
TEST_F(RecoveryAction_UT, VerifyRecoveryConstruction)
{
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
    auto resultOfGetGlobalSupervisionStatus = recoveryActionInstance.GetGlobalSupervisionStatus();

    // Verify if the call to GetGlobalSupervisionStatus() was successful
    // GetGlobalSupervisionStatus() will always return an error
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), false);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Error(), ara::phm::PhmErrc::kServiceNotAvailable);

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
/// **Test case: Verify the construction of RecoveryAction class by providing a memory resource size.**
///
/// :need:`SWS_SAF_PHM_RECOVERY_ACTION_MEMORY_RESOURCE_CONSTRUCTOR_00042`
/// _`VerifyRecoveryConstruction_WithMemoryResourceSize`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario 1: Successful construction of RecoveryAction class by providing a memory resource size*   |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier and the            |                                |
///|         |memory resource size.                                         |                                |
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
///|         |by providing the mocked instance specifier and the            |                                |
///|         |memory resource size.                                         |                                |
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
TEST_F(RecoveryAction_UT, VerifyRecoveryConstruction_WithMemoryResourceSize)
{
    // **************** Test Scenario 1: Successful construction of RecoveryAction class ***********
    RecoveryActionTestWrapper recoveryActionInstance(serviceInstance, 4096);

    // *************** Verification of Offer() when the construction is successful *****************
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(1);

    auto offerResult = recoveryActionInstance.Offer();

    // Verify if the call to Offer() was successful
    EXPECT_EQ(offerResult.HasValue(), true);

    // *************** Verification of StopOffer() when the construction is successful *****************
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(1);

    recoveryActionInstance.StopOffer();

    // *************** Verification of GetGlobalSupervisionStatus() when the construction is successful ****
    auto resultOfGetGlobalSupervisionStatus = recoveryActionInstance.GetGlobalSupervisionStatus();

    // Verify if the call to GetGlobalSupervisionStatus() was successful
    // GetGlobalSupervisionStatus() will always return an error
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), false);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Error(), ara::phm::PhmErrc::kServiceNotAvailable);

    // ****Test Scenario 2: Failed construction of RecoveryAction class, due to insufficient heap memory ******
    // Set the test conditions which will trigger std::bad_alloc exception from 'new' operator operating on
    // RecoveryActionImpl object
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(RecoveryActionImpl);

    ASSERT_THROW(RecoveryActionTestWrapper(serviceInstance, 4096), std::bad_alloc);

    // Reset the test conditions to avoid any further std::bad_alloc exceptions from 'new' operator
    s_mockNewfailNewOperation = false;
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that exceptions from RecoveryActionImpl constructor are propagated to the user**
///
/// _`PropagateExceptions_FromRecoveryActionImplConstruction`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|      1  |Construct an object of ara::phm::RecoveryAction class         | Exception is propagated        |
///|         |where RecoveryActionImpl constructor throws                   | via RecoveryAction             |
///|         |using constructor with default memory size                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Construct an object of ara::phm::RecoveryAction class         | Exception is propagated        |
///|         |where RecoveryActionImpl constructor throws                   | via RecoveryAction             |
///|         |using constructor with custom memory size                     |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, PropagateExceptions_FromRecoveryActionImplConstruction)
{
    s_RecoveryActionImplConstructorThrows = true;
    ASSERT_THROW(RecoveryActionTestWrapper{serviceInstance}, std::runtime_error);
    s_RecoveryActionImplConstructorThrows = false;

    s_RecoveryActionImplConstructorThrows = true;
    ASSERT_THROW(RecoveryActionTestWrapper(serviceInstance, 4096), std::runtime_error);
    s_RecoveryActionImplConstructorThrows = false;
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of API Offer()**
///
/// _`VerifyOffer`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario 1: Successful Offer()*                                                                    |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check if the calls to Offer() method succeeds                 |  TRUE(The Offer() APIs of the  |
///|         |                                                              |  returns with ara::core::Result|
///|         |                                                              |  object containing no error)   |
///+---------+--------------------------------------------------------------+--------------------------------+
///|*Test Scenario 2: Failed Offer()*                                                                        |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Invoke Offer(), make dependent class RecoveryActionImp        | Returned ara::core::Result     |
///|         |return an error                                               | contains error kOfferFailed    |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, VerifyOffer)
{
    // **************** Test Scenario 1: Successful Offer() ***********
    RecoveryActionTestWrapper recoveryActionInstance(serviceInstance);

    // *************** Verification of Offer() when the construction is successful *****************
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(1);
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(1);
    auto offerResult = recoveryActionInstance.Offer();
    // Verify if the call to Offer() was successful
    EXPECT_EQ(offerResult.HasValue(), true);

    // **************** Test Scenario 2: Failed Offer() ***********
    EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService())
        .WillOnce(::testing::Return(ara::core::Result<void>::FromError(ara::phm::PhmErrc::kOfferFailed)));
    offerResult = recoveryActionInstance.Offer();
    EXPECT_EQ(offerResult.HasValue(), false);
    EXPECT_EQ(offerResult.Error().Value(), static_cast<int>(ara::phm::PhmErrc::kOfferFailed));
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of the destructor together with the API StopOffer()**
///
/// _`VerifyDestruction_StopOffer`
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
///|*Test Scenario 2: The RecoveryHandler service was offered and StopOffer called*                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check if the calls to StopOffer() method forward              |  TRUE(Calls are forwarded to   |
///|         |the calls to stopOfferRecoveryHandlerService() method         |  the RecoveryActionImpl class  |
///|         |of RecoveryActionImpl class, when they are called with        |  method)                       |
///|         |a prior call to Offer() method                                |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|*Test Scenario 3: The RecoveryHandler service was offered and StopOffer not called*                      |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Invoke Offer() method                                         |  Offer successful              |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Delete RecoveryAction object                                  |  StopOffer was invoked by      |
///|         |                                                              |  destructor                    |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, VerifyDestruction_StopOffer)
{
    // Test Scenario 1: The RecoveryHandler service was not offered
    // When the Offer() was not called and StopOffer() is called
    {
        RecoveryActionTestWrapper recoveryActionInstance{serviceInstance};
        EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(0);

        // Verify if the call to stopOfferRecoveryHandlerService() from RecoveryActionImpl class was not done
        // when the destructor is invoked
        EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(0);
        recoveryActionInstance.StopOffer();
    }
    // Test Scenario 2: The RecoveryHandler service was offered and StopOffer called
    {
        RecoveryActionTestWrapper recoveryActionInstance{serviceInstance};
        EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(1);
        auto offerResult = recoveryActionInstance.Offer();
        // Verify if the call to Offer() was successful
        EXPECT_EQ(offerResult.HasValue(), true);
        EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(1);
        recoveryActionInstance.StopOffer();
    }
    // Test Scenario 3: The RecoveryHandler service was offered and StopOffer not called
    {
        RecoveryActionTestWrapper recoveryActionInstance{serviceInstance};
        EXPECT_CALL(*s_mockRecoveryActionImpl_p, offerRecoveryHandlerService()).Times(1);
        auto offerResult = recoveryActionInstance.Offer();

        // Verify if the call to Offer() was successful
        EXPECT_EQ(offerResult.HasValue(), true);

        // Verify if the call to stopOfferRecoveryHandlerService() from RecoveryActionImpl class was done
        // when the destructor is invoked
        EXPECT_CALL(*s_mockRecoveryActionImpl_p, stopOfferRecoveryHandlerService()).Times(1);
    }
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of API GetGlobalSupervisionStatus()**
///
/// _`VerifyGetGlobalSupervisionStatus`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario: Successful construction of RecoveryAction class*                                         |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of ara::phm::RecoveryAction class         |  None                          |
///|         |by providing the mocked instance specifier                    |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Call GetGlobalSupervisionStatus() method                      | Returns an error code since    |
///|         |                                                              | this method is not supported   |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, VerifyGetGlobalSupervisionStatus)
{
    // **************** Test Scenario 1: Successful construction of RecoveryAction class ***********
    RecoveryActionTestWrapper recoveryActionInstance(serviceInstance);
    auto resultOfGetGlobalSupervisionStatus = recoveryActionInstance.GetGlobalSupervisionStatus();
    // GetGlobalSupervisionStatus() will always return an error
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.HasValue(), false);
    EXPECT_EQ(resultOfGetGlobalSupervisionStatus.Error(), ara::phm::PhmErrc::kServiceNotAvailable);
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the move construction of RecoveryAction class**
///
/// _`VerifyMoveConstruction`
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
    RecoveryActionTestWrapper recoveryActionInstance_1(serviceInstance);

    EXPECT_CALL(*s_mockRecoveryActionImpl_p, updateRecoveryActionInstance(_)).Times(1);

    RecoveryActionTestWrapper recoveryActionInstance_2(std::move(recoveryActionInstance_1));

    // Verify all the functionalities of RecoveryAction class using the source and move constructed objects
    verifyFunctionalityInMoveOperations(recoveryActionInstance_1, recoveryActionInstance_2);
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the move assignment of RecoveryAction class**
///
/// _`VerifyMoveAssignment`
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

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the execution of API MakeErrorCode()**
///
/// :need:`SWS_PHM_01240`
///
/// _`VerifyMakeErrorCode`
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario: Successful construction of ErrorCode object*                                             |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  | | Construct an object of ara::core::ErrorCode class          | | None                         |
///|         | | by providing the PhmErrc error code and SupportDataType.   | |                              |
///|         | | PhmErrc:kOfferFailed, kServiceNotAvailable                 | |                              |
///|         | | SupportDataType:0, UINT32_MAX                              | |                              |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check if object has the correct attributes                    |  The attributes are the        |
///|         |                                                              |  same as set in step 1         |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, VerifyMakeErrorCode)
{
    constexpr ara::core::ErrorCode offerCode = MakeErrorCode(PhmErrc::kOfferFailed, 0);
    EXPECT_EQ(offerCode.Value(), static_cast<ara::core::ErrorDomain::CodeType>(PhmErrc::kOfferFailed));
    EXPECT_EQ(offerCode.SupportData(), 0);

    constexpr ara::core::ErrorCode serviceCode = MakeErrorCode(PhmErrc::kServiceNotAvailable, UINT32_MAX);
    EXPECT_EQ(serviceCode.Value(), static_cast<ara::core::ErrorDomain::CodeType>(PhmErrc::kServiceNotAvailable));
    EXPECT_EQ(serviceCode.SupportData(), UINT32_MAX);
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test TypeOfSupervision enum values and type matches requirement definition**
///
/// | _`ReqBasedTest_SWS_PHM_01138_TypeOfSupervision`
/// | :need:`SWS_PHM_01138`
///
/// ========= ===================================================== =================================
/// Test Step Description                                           Expected Result
/// ========= ===================================================== =================================
///     1     Check type of supervision enum underlying type        std::uint32_t
///     2     Check type of supervision values                      3 enum values, integers 0-2
/// ========= ===================================================== =================================
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, ReqBasedTest_SWS_PHM_01138_TypeOfSupervision)
{
    // 1
    constexpr bool hasCorrectUnderlyingType =
        std::is_same<std::underlying_type_t<ara::phm::TypeOfSupervision>, std::uint32_t>();
    ASSERT_TRUE(hasCorrectUnderlyingType);

    // 2
    ASSERT_TRUE(static_cast<std::uint32_t>(ara::phm::TypeOfSupervision::AliveSupervision) == 0);
    ASSERT_TRUE(static_cast<std::uint32_t>(ara::phm::TypeOfSupervision::DeadlineSupervision) == 1);
    ASSERT_TRUE(static_cast<std::uint32_t>(ara::phm::TypeOfSupervision::LogicalSupervision) == 2);
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the copy constructor is not allowed for RecoveryAction class**
///
/// | _`ReqBasedTest_SWS_PHM_01150_VerifyCopyConstructorNotAvailable`
/// | :need:`SWS_PHM_01150`
///
/// ========= ===================================================== =================================
/// Test Step Description                                           Expected Result
///                                                                 of std::is_copy_constructible
/// ========= ===================================================== =================================
///     1     Construct and check RecoveryAction class object       FALSE
///           is copy-constructible
/// ========= ===================================================== =================================
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, ReqBasedTest_SWS_PHM_01150_VerifyCopyConstructorNotAvailable)
{
    // 1
    // check for user defined or default copy constructor availability
    ASSERT_FALSE(std::is_copy_constructible<RecoveryAction>::value);
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the copy assignment for RecoveryAction class is not allowed**
///
/// | _`ReqBasedTest_SWS_PHM_01152_VerifyCopyAssignmentOperatorNotAvailable`
/// | :need:`SWS_PHM_01152`
///
/// ========= ===================================================== =================================
/// Test Step Description                                           Expected Result
///                                                                 of std::is_copy_assignable
/// ========= ===================================================== =================================
///     1     Construct and check RecoveryAction class object       FALSE
///           is copy-assignable
/// ========= ===================================================== =================================
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, ReqBasedTest_SWS_PHM_01152_VerifyCopyAssignmentOperatorNotAvailable)
{
    // 1
    // check for user defined or default copy assignemnt operator availability
    ASSERT_FALSE(std::is_copy_assignable<RecoveryAction>::value);
}

/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the destructor of RecoveryAction class is virtual**
///
/// | _`ReqBasedTest_SWS_PHM_01145_VerifyDestructor`
/// | :need:`SWS_PHM_01145`
///
/// ========= ======================================================= ============================
/// Test Step Description                                             Expected Result
/// ========= ======================================================= ============================
///   SETUP   RecoveryActionTestWrapper is derived from
///           RecoveryAction class
///     1     Create RecoveryActionTestWrapper class instance and
///           assign it to the RecoveryAction class pointer
///     2     Delete the RecoveryAction pointer, which invokes the
///           destructor of base and derived class
///     3     Validate the RecoveryActionTestWrapper destructor is    TRUE
///           called                                                  (RecoveryAction class has
///                                                                   virtual destructor)
/// ========= ======================================================= ============================
///
/// @endverbatim
/// @}
TEST_F(RecoveryAction_UT, ReqBasedTest_SWS_PHM_01145_VerifyDestructor)
{
    // 1
    RecoveryAction* recoveryActionInstance = new RecoveryActionTestWrapper(serviceInstance);

    // 2+3
    // This will invoke the destructor of RecoveryAction class and then deallocate the memory.
    delete recoveryActionInstance;
    EXPECT_TRUE(isRecoveryActionDestructorVirtual);
}

class RecoveryActionSync : public RecoveryAction
{
public:
    using RecoveryAction::RecoveryAction;
    MOCK_METHOD(void, RecoveryHandler, (const ara::exec::ExecutionErrorEvent&, ara::phm::TypeOfSupervision),
                (override));
};

class RecoveryActionAsync : public RecoveryAction
{
public:
    using RecoveryAction::RecoveryAction;
    MOCK_METHOD(void, RecoveryHandler, (const ara::exec::ExecutionErrorEvent&, ara::phm::TypeOfSupervision),
                (override));
    MOCK_METHOD(PmrFuture<bool>, RecoveryHandlerAsync,
                (const ara::exec::ExecutionErrorEvent&, ara::phm::TypeOfSupervision), (override));
};

struct RecoveryHandlerParam
{
    std::uint32_t processExecutionError{0U};
    ara::phm::TypeOfSupervision supervisionType{ara::phm::TypeOfSupervision::AliveSupervision};
};

class RecoveryAction_UT_Params : public RecoveryAction_UT, public ::testing::WithParamInterface<RecoveryHandlerParam>
{
protected:
    RecoveryActionSync recoveryActionSync{serviceInstance};
    RecoveryActionAsync recoveryActionAsync{serviceInstance};
    ara::core::String functionGroupId{"/my/functiongroup"};
    ara::exec::FunctionGroup functionGroup{ara::exec::FunctionGroup::Create(functionGroupId).Value()};
};

// clang-format off
/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke RecoveryHandler() method by inheriting from RecoveryAction class and directly calling it**
///
/// _`InvokeRecoveryHandler_Directly`
///
/// ========= ================================================================================= ======================================
/// Test Step Description                                                                       Expected Result
/// ========= ================================================================================= ======================================
///   Setup   | Create a new class by inheriting from RecoveryAction and
///           | implementing RecoveryHandler() method.
///     1     | Construct an object of the new class and invoke the                             RecoveryHandler() invoked with
///           | RecoveryHandler() method with different values:                                 the provided values
///           |   - processExecutionError = 0,1,UINT32_MAX-1,UINT32_MAX
///           |   - supervisionType = AliveSupervision, DeadlineSupervision, LogicalSupervision
///
/// ========= ================================================================================= ======================================
///
/// @endverbatim
/// @}
// clang-format on
TEST_P(RecoveryAction_UT_Params, InvokeRecoveryHandler_Directly)
{
    const auto params = GetParam();
    const auto errorEvent = ara::exec::ExecutionErrorEvent{params.processExecutionError, std::move(functionGroup)};

    EXPECT_CALL(recoveryActionSync, RecoveryHandler(_, _))
        .WillOnce(::testing::Invoke(
            [&](const ara::exec::ExecutionErrorEvent& executionError, TypeOfSupervision supervision)
            {
                EXPECT_THAT(executionError.functionGroup.GetFunctionGroupNamePath(),
                            Eq(functionGroupId.substr(0, exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME)));
                EXPECT_THAT(executionError.executionError, ::testing::Eq(params.processExecutionError));
                EXPECT_THAT(supervision, ::testing::Eq(params.supervisionType));
            }));

    recoveryActionSync.RecoveryHandler(errorEvent, params.supervisionType);
}

// clang-format off
/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke RecoveryHandler() method via the default implementation of RecoveryHandlerAsync()**
///
/// :need:`SWS_SAF_PHM_RECOVERY_ACTION_00036`
/// _`InvokeRecoveryHandler_ViaDefaultAsyncImpl`
///
/// ========= ================================================================================= ======================================
/// Test Step Description                                                                       Expected Result
/// ========= ================================================================================= ======================================
///   Setup   | Create a new class by inheriting from RecoveryAction and
///           | implementing RecoveryHandler() method.
///     1     | Construct an object of the new class and invoke the                             | RecoveryHandler() invoked with
///           | RecoveryHandlerAsync() method with different values:                            | the provided values.
///           |   - processExecutionError = 0,1,UINT32_MAX-1,UINT32_MAX                         | RecoveryHandlerAsync() returns
///           |   - supervisionType = AliveSupervision, DeadlineSupervision, LogicalSupervision | true.
///
/// ========= ================================================================================= ======================================
///
/// @endverbatim
/// @}
// clang-format on
TEST_P(RecoveryAction_UT_Params, InvokeRecoveryHandler_ViaDefaultAsyncImpl)
{
    const auto params = GetParam();
    const auto errorEvent = ara::exec::ExecutionErrorEvent{params.processExecutionError, std::move(functionGroup)};

    EXPECT_CALL(recoveryActionSync, RecoveryHandler(_, _))
        .WillOnce(::testing::Invoke(
            [&](const ara::exec::ExecutionErrorEvent& executionError, TypeOfSupervision supervision)
            {
                EXPECT_THAT(executionError.functionGroup.GetFunctionGroupNamePath(),
                            Eq(functionGroupId.substr(0, exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME)));
                EXPECT_THAT(executionError.executionError, ::testing::Eq(params.processExecutionError));
                EXPECT_THAT(supervision, ::testing::Eq(params.supervisionType));
            }));

    auto future = recoveryActionSync.RecoveryHandlerAsync(errorEvent, params.supervisionType);
    ASSERT_THAT(future.is_ready(), Eq(true));
    ASSERT_THAT(future.GetResult().Value(), Eq(true));
}

// clang-format off
/// @page RecoveryActionUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Invoke RecoveryHandlerAsync() method directly**
///
/// :need:`SWS_SAF_PHM_RECOVERY_ACTION_00036`
/// _`InvokeRecoveryHandlerAsync_ViaDirectCall`
///
/// ========= ================================================================================= ======================================
/// Test Step Description                                                                       Expected Result
/// ========= ================================================================================= ======================================
///   Setup   | Create a new class by inheriting from RecoveryAction. New class overrides
///           | RecoveryHandlerAsync method.
///     1     | Construct an object of the new class and invoke the                             | RecoveryHandlerAsync() invoked with
///           | RecoveryHandlerAsync() method with different values:                            | the provided values.
///           |   - processExecutionError = 0,1,UINT32_MAX-1,UINT32_MAX                         | RecoveryHandlerAsync() returns
///           |   - supervisionType = AliveSupervision, DeadlineSupervision, LogicalSupervision | false.
///           |                                                                                 |
///           | Return the values `false`.                                                      |
/// ========= ================================================================================= ======================================
///
/// @endverbatim
/// @}
// clang-format on
TEST_P(RecoveryAction_UT_Params, InvokeRecoveryHandlerAsync_ViaDirectCall)
{
    const auto params = GetParam();
    const auto errorEvent = ara::exec::ExecutionErrorEvent{params.processExecutionError, std::move(functionGroup)};

    EXPECT_CALL(recoveryActionAsync, RecoveryHandler(_, _)).Times(0);
    EXPECT_CALL(recoveryActionAsync, RecoveryHandlerAsync(_, _))
        .WillOnce(::testing::Invoke(
            [&](const ara::exec::ExecutionErrorEvent& executionError, TypeOfSupervision supervision)
            {
                EXPECT_THAT(executionError.functionGroup.GetFunctionGroupNamePath(),
                            Eq(functionGroupId.substr(0, exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME)));
                EXPECT_THAT(executionError.executionError, ::testing::Eq(params.processExecutionError));
                EXPECT_THAT(supervision, ::testing::Eq(params.supervisionType));
                PmrPromise<bool> promise;
                promise.set_value(false);
                return promise.get_future();
            }));

    auto future = recoveryActionAsync.RecoveryHandlerAsync(errorEvent, params.supervisionType);
    ASSERT_THAT(future.is_ready(), Eq(true));
    ASSERT_THAT(future.GetResult().Value(), Eq(false));
}

INSTANTIATE_TEST_CASE_P(InvokingRecoveryHandler, RecoveryAction_UT_Params,
                        ::testing::ValuesIn(std::vector<RecoveryHandlerParam>{
                            {0U, ara::phm::TypeOfSupervision::AliveSupervision},
                            {1U, ara::phm::TypeOfSupervision::DeadlineSupervision},
                            {UINT32_MAX - 1, ara::phm::TypeOfSupervision::LogicalSupervision},
                            {UINT32_MAX, ara::phm::TypeOfSupervision::LogicalSupervision}}),
                        [](const ::testing::TestParamInfo<RecoveryAction_UT_Params::ParamType>& info)
                        {
                            const std::string name =
                                "ProcessError_" + std::to_string(info.param.processExecutionError) + "_Supervision_" +
                                std::to_string(static_cast<int>(info.param.supervisionType));
                            return name;
                        });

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
