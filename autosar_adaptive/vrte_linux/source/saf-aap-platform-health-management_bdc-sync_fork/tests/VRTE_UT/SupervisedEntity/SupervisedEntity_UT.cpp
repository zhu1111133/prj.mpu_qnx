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

#include "MockRingBufferHelper.hpp"
#include "MockSupervisedEntityImplWrapper.hpp"
#include "ara/phm/supervised_entity.h"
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

/// @brief Unit Test of SupervisedEntity class
///
/// @page SupervisedEntityUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SupervisedEntity_UT
///      :id: TS_CLASS_SUPERVISED-ENTITY
///      :status: accepted
///      :tests: SC_ARA_PHM_LIB
///
///      **Test Scope**
///
///          This unit test case is to the functionalities of SupervisedEntity class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for dependent classes.
///
///      **Test cases**
///
///      .. doxygenpage:: SupervisedEntityUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class SupervisedEntity_UT : public ::testing::Test
{
protected:
    SupervisedEntity_UT()
    {
        ara::core::StringView instanceSpecifierPath("MockProcess/MockRootSwComponent/MockPrototype");
        ara::core::InstanceSpecifier instanceSpecifier{
            ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value()};
        mockSupervisedEntityPtr = std::make_shared<MockSupervisedEntityImplWrapper>(instanceSpecifier);
    }
    void SetUp()
    {
        s_mockSupervisedEntityPtr = mockSupervisedEntityPtr;
    }
    void TearDown()
    {
        // Do nothing
    }
    ~SupervisedEntity_UT()
    {
        // Do nothing
    }

    std::shared_ptr<MockSupervisedEntityImplWrapper> mockSupervisedEntityPtr;
};

/// @brief Helper function to test the functionality of SupervisedEntity class during move construction and move
/// assignment operations.
template <typename EnumT>
void verifyFunctionalityInMoveOperations(ara::phm::SupervisedEntity<EnumT>& f_sourceSupEntityInstance_r,
                                         ara::phm::SupervisedEntity<EnumT>& f_movedSupEntityInstance_r,
                                         EnumT f_checkpointId)
{

    ara::core::Result<ara::phm::LocalSupervisionStatus> localSupStatusResultOk(ara::phm::LocalSupervisionStatus::kOK);
    ara::core::Result<ara::phm::LocalSupervisionStatus> localSupStatusResultFailed(
        ara::phm::LocalSupervisionStatus::kFailed);
    ara::core::Result<ara::phm::LocalSupervisionStatus> localSupStatusResultExpired(
        ara::phm::LocalSupervisionStatus::kExpired);

    ara::core::Result<ara::phm::GlobalSupervisionStatus> globalSupStatusResultOk(
        ara::phm::GlobalSupervisionStatus::kOK);
    ara::core::Result<ara::phm::GlobalSupervisionStatus> globalSupStatusResultFailed(
        ara::phm::GlobalSupervisionStatus::kFailed);
    ara::core::Result<ara::phm::GlobalSupervisionStatus> globalSupStatusResultExpired(
        ara::phm::GlobalSupervisionStatus::kExpired);
    ara::core::Result<ara::phm::GlobalSupervisionStatus> globalSupStatusResultStopped(
        ara::phm::GlobalSupervisionStatus::kStopped);

    // *********** Report of checkpoint successful using the move constructed/assigned object ***********
    EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(), ReportCheckpoint(static_cast<ara::phm::Checkpoint>(f_checkpointId)))
        .Times(Exactly(1));
    f_movedSupEntityInstance_r.ReportCheckpoint(f_checkpointId);

    // *********** Method calls from the original object are not possible anymore ***********
    // *********** if source and moved objects are different (no self reference cases) ***********
    if (&f_sourceSupEntityInstance_r != &f_movedSupEntityInstance_r)
    {
        EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(),
                    ReportCheckpoint(static_cast<ara::phm::Checkpoint>(f_checkpointId)))
            .Times(Exactly(0));

        f_sourceSupEntityInstance_r.ReportCheckpoint(f_checkpointId);
    }
}

/// @page SupervisedEntityUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of SupervisedEntity class**
///
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |Test Step|        Description                                           |    Expected Result             |
/// +=========+==============================================================+================================+
/// |*Test Scenario 1: Construction of SupervisedEntity is successful*                                        |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      1  |Create an object of SupervisedEntity class                    | None                           |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      2  |Check if the object is initialised properly and is able       | TRUE(SupervisedEntity APIs are |
/// |         |to execute the required APIs of the class successfully        | executed successfully using    |
/// |         |                                                              | the object)                    |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |*Test Scenario 2 : Construction of SupervisedEntity is NOT successful*                                   |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      1  |Create an object of SupervisedEntity class with failure       | None                           |
/// |         |mocking                                                       |                                |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      2  |Check if the object is not initialised properly and is unable | TRUE(SupervisedEntity APIs are |
/// |         |to execute the required APIs of the class successfully        | not executed successfully using|
/// |         |                                                              | the object)                    |
/// +---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntity_UT, VerifyConstructionAndDestruction)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 0U,
        Checkpoint_1 = 1U
    };

    ara::core::StringView instanceSpecifierPath("phm_se0Normal/RootSwComponentPrototype_0/Prototype0");
    ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    // *********** Test Scenario 1: Construction of SupervisedEntity is successful ***********
    SupervisedEntity<TestCheckpoints> supervisedEntityInstance(instanceSpecifierObj);

    EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(),
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(TestCheckpoints::Checkpoint_0)))
        .Times(Exactly(1));
    supervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_0);

    // *********** Test Scenario 2 : Construction of SupervisedEntity is NOT successful ***********
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(SupervisedEntityImplWrapper);
    s_mockNewfailNewNothrowOperation = true;
    /// @todo Expect a error log message
    //      In the current state we don't have a logging class that works withouth the new operator.
    SupervisedEntity<TestCheckpoints> faultySupervisedEntityInstance(instanceSpecifierObj);

    s_mockNewfailNewNothrowOperation = false;

    EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(),
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(TestCheckpoints::Checkpoint_0)))
        .Times(Exactly(0));

    faultySupervisedEntityInstance.ReportCheckpoint(TestCheckpoints::Checkpoint_0);
}

/// @page SupervisedEntityUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify if the Supervised Entity can ReportCheckpoint to PHM**
///
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |Test Step|        Description                                           |    Expected Result               |
/// +=========+==============================================================+==================================+
/// |*Test Scenario 1: Verification of report checkpoint to PHM for various values of checkpoint ID*            |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      1  |Create an object of the SupervisedEntity class                | None                             |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      2  |Report of checkpoint ID min range value                       | Value(0),                        |
/// |         |                                                              | AR-20-11: result.HasValue(TRUE)  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      3  |Report of checkpoint ID mid range value                       | Value(69420U),                   |
/// |         |                                                              | AR-20-11: result.HasValue(TRUE)  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      4  |Report of checkpoint ID max range value                       | Value(UINT32_MAX),               |
/// |         |                                                              | AR-20-11: result.HasValue(TRUE)  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      5  |Failed to report checkpoint for the checkpoint ID             | Value(0xDEADU),                  |
/// |         |                                                              | AR-20-11: result.HasValue(FALSE) |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |*Test Scenario 2: Reporting checkpoint to PHM not possible as the construction of HealthChannel failed*    |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      1  |Create an object of SupervisedEntity class with failure       | None                             |
/// |         |mocking                                                       |                                  |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      2  |Report a checkpoint                                           | None                             |
/// +---------+--------------------------------------------------------------+----------------------------------+
/// |      3  |Check if the reporting of the checkpoint failed               | TRUE(Reporting of checkpoint     |
/// |         |                                                              | using the object unsuccessful)   |
/// +---------+--------------------------------------------------------------+----------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntity_UT, VerifyReportCheckpoint)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_MinValue = 0U,
        Checkpoint_MidValue_0 = 42U,
        Checkpoint_MidValue_1 = 69420U,
        Checkpoint_MidValue_2 = 0xDEADU,
        Checkpoint_MaxValue = UINT32_MAX
    };

    ara::core::StringView instanceSpecifierPath("phm_se0Normal/RootSwComponentPrototype_0/Prototype0");
    ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    // *****Test Scenario - 1: Verification of report checkpoint to PHM for various values of checkpoint ID*****
    SupervisedEntity<TestCheckpoints> supervisedEntity(instanceSpecifierObj);

    // *********** Report of checkpoint min value ***********
    EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(),
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(TestCheckpoints::Checkpoint_MinValue)))
        .Times(Exactly(1));

    supervisedEntity.ReportCheckpoint(TestCheckpoints::Checkpoint_MinValue);

    // *********** Report of checkpoint mid value ***********
    EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(),
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(TestCheckpoints::Checkpoint_MidValue_1)))
        .Times(Exactly(1));

    supervisedEntity.ReportCheckpoint(TestCheckpoints::Checkpoint_MidValue_1);

    // *********** Report of checkpoint max value ***********
    EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(),
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(TestCheckpoints::Checkpoint_MaxValue)))
        .Times(Exactly(1));

    supervisedEntity.ReportCheckpoint(TestCheckpoints::Checkpoint_MaxValue);

    // *********** Report of checkpoint failed ***********
    EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(),
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(TestCheckpoints::Checkpoint_MidValue_2)))
        .Times(Exactly(1));

    supervisedEntity.ReportCheckpoint(TestCheckpoints::Checkpoint_MidValue_2);

    // *** Test Scenario - 2: Reporting checkpoint to PHM not possible as the construction of HealthChannel failed ***
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(SupervisedEntityImplWrapper);
    s_mockNewfailNewNothrowOperation = true;
    /// @todo Expect a error log message
    //      In the current state we don't have a logging class that works withouth the new operator.
    SupervisedEntity<TestCheckpoints> faultySupervisedEntity(instanceSpecifierObj);
    s_mockNewfailNewNothrowOperation = false;

    EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(),
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(TestCheckpoints::Checkpoint_MidValue_0)))
        .Times(Exactly(0));

    faultySupervisedEntity.ReportCheckpoint(TestCheckpoints::Checkpoint_MidValue_0);
}

/// @page SupervisedEntityUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the move construction of SupervisedEntity class**
///
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |Test Step|        Description                                           |    Expected Result             |
/// +=========+==============================================================+================================+
/// |*Test Scenario 1: Verification of behavior of SupervisedEntity class instance default constructed*       |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      1  |Construct an object of ara::phm::SupervisedEntity class       |  None                          |
/// |         |by providing the mocked instance specifier                    |                                |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      2  |Check if the object is initialised properly and is able       | TRUE(Execution of APIs         |
/// |         |to execute the required APIs of the class successfully        | using the object successful)   |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |*Test Scenario 2: Verification of behavior of SupervisedEntity class instances with the source object    |
/// |and the move constructed object*                                                                         |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      1  |Move construct an object of ara::phm::SupervisedEntity class  |  None                          |
/// |         |from the previously constructed source object                 |                                |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      2  |Check if the functionalities of SupervisedEntity class        |  TRUE(Execution of APIs        |
/// |         |is executed successfully by the move constructed object       |  are successful only with      |
/// |         |but not anymore with the source object                        |  the move constructed object   |
/// |         |                                                              |  and not with the source       |
/// |         |                                                              |  object)                       |
/// +---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntity_UT, VerifyMoveConstruction)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 0U,
        Checkpoint_1 = 1U
    };

    ara::core::StringView instanceSpecifierPath("phm_se0Normal/RootSwComponentPrototype_0/Prototype0");
    ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    // ** Test Scenario 1: Verification of behavior of SupervisedEntity class instance which is default constructed **
    SupervisedEntity<TestCheckpoints> supervisedEntityInstance_1(instanceSpecifierObj);

    EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(),
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(TestCheckpoints::Checkpoint_0)))
        .Times(Exactly(1));

    supervisedEntityInstance_1.ReportCheckpoint(TestCheckpoints::Checkpoint_0);

    // *********** Test Scenario 2: Verification of Move constructor on SupervisedEntity class instances ***********
    SupervisedEntity<TestCheckpoints> supervisedEntityInstance_2 = std::move(supervisedEntityInstance_1);

    // Verify all the functionalities of SupervisedEntity class using the source and move constructed objects
    verifyFunctionalityInMoveOperations(supervisedEntityInstance_1, supervisedEntityInstance_2,
                                        TestCheckpoints::Checkpoint_0);
}

/// @page SupervisedEntityUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the move assignment of SupervisedEntity class**
///
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |Test Step|        Description                                           |    Expected Result             |
/// +=========+==============================================================+================================+
/// |*Test Scenario 1: Verification of behavior of SupervisedEntity class instance default constructed*       |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      1  |Construct an object of ara::phm::SupervisedEntity class       |  None                          |
/// |         |by providing the mocked instance specifier                    |                                |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      2  |Check if the object is initialised properly and is able       | TRUE(Execution of APIs         |
/// |         |to execute the required APIs of the class successfully        | using the object successful)   |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |*Test Scenario 2: Verification of behavior of SupervisedEntity class instances with the source object    |
/// |and the move assigned object*                                                                            |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      1  |Move assign an object of ara::phm::SupervisedEntity class     |  None                          |
/// |         |from the previously constructed source object                 |                                |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      2  |Check if the functionalities of SupervisedEntity class        |  TRUE(Execution of APIs        |
/// |         |is executed successfully by the move assigned object          |  are successful only with      |
/// |         |but not anymore with the source object                        |  the move assigned object      |
/// |         |                                                              |  and not with the source       |
/// |         |                                                              |  object)                       |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |*Test Scenario 3: Move assignment of SupervisedEntity object whose construction had failed*              |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      1  |Create an object of ara::phm::SupervisedEntity class          |  None                          |
/// |         |ensuring that the construction of the object failed           |                                |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      2  |Check that no APIs are successfully executed when called      |  TRUE(Execution of APIs        |
/// |         |using the failed constructed object                           |  are not successful            |
/// |         |                                                              |  when called on the object)    |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      3  |Move assign the failed constructed object of                  |  None                          |
/// |         |ara::phm::SupervisedEntity class from a previously constructed|                                |
/// |         |valid source object                                           |                                |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      4  |Check if the functionalities of SupervisedEntity class        |  TRUE(Execution of APIs        |
/// |         |is executed successfully by the move assigned object          |  are successful only with      |
/// |         |but not anymore with the source object                        |  the move assigned object      |
/// |         |                                                              |  and not with the source       |
/// |         |                                                              |  object)                       |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |*Test Scenario 4: Move assignment in case of self references*                                            |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      1  |Construct an object of ara::phm::SupervisedEntity class       |  None                          |
/// |         |by providing the mocked instance specifier                    |                                |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      2  |Move assign the object with itself (self reference)           |  None                          |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      3  |Check if the functionalities of SupervisedEntity class        |  TRUE(Execution of APIs        |
/// |         |is executed successfully by the move assigned object          |  are successful only with      |
/// |         |                                                              |  the move assigned object)     |
/// +---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntity_UT, VerifyMoveAssignment)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 0U,
        Checkpoint_1 = 1U
    };

    ara::core::StringView instanceSpecifierPath("phm_se0Normal/RootSwComponentPrototype_0/Prototype0");
    ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    // ****** Test Scenario 1: Verification of behavior of SupervisedEntity class instance default constructed *********
    SupervisedEntity<TestCheckpoints> supervisedEntityInstance_1(instanceSpecifierObj);

    EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(),
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(TestCheckpoints::Checkpoint_0)))
        .Times(Exactly(1));

    supervisedEntityInstance_1.ReportCheckpoint(TestCheckpoints::Checkpoint_0);

    // *********** Test Scenario 2: Verification of move construction on SupervisedEntity class instances ***********
    SupervisedEntity<TestCheckpoints> supervisedEntityInstance_2(instanceSpecifierObj);

    supervisedEntityInstance_2 = std::move(supervisedEntityInstance_1);

    // Verify all the functionalities of SupervisedEntity class using the source and move assigned objects
    verifyFunctionalityInMoveOperations(supervisedEntityInstance_1, supervisedEntityInstance_2,
                                        TestCheckpoints::Checkpoint_0);

    // *********** Test Scenario 3: Move assignment of SupervisedEntity object whose construction had failed ***********
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(SupervisedEntityImplWrapper);
    s_mockNewfailNewNothrowOperation = true;
    /// @todo Expect a error log message
    //      In the current state we don't have a logging class that works withouth the new operator.
    SupervisedEntity<TestCheckpoints> supervisedEntityInstance_3(instanceSpecifierObj);
    s_mockNewfailNewNothrowOperation = false;

    EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(),
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(TestCheckpoints::Checkpoint_0)))
        .Times(Exactly(0));

    // *********** Method calls are not possible as the construction failed ***********
    supervisedEntityInstance_3.ReportCheckpoint(TestCheckpoints::Checkpoint_0);

    // Move assign the faulty instance of SupervisedEntity object
    supervisedEntityInstance_3 = std::move(supervisedEntityInstance_2);

    // Verify all the functionalities of SupervisedEntity class using the source and move assigned objects
    verifyFunctionalityInMoveOperations(supervisedEntityInstance_2, supervisedEntityInstance_3,
                                        TestCheckpoints::Checkpoint_0);

    // *********** Test Scenario 4: Move assignment in case of self references ***********
    SupervisedEntity<TestCheckpoints> supervisedEntityInstance_4(instanceSpecifierObj);

    // Do the move construction using self reference (same object being moved to same object!)
    supervisedEntityInstance_4 = std::move(supervisedEntityInstance_4);

    // Verify all the functionalities of SupervisedEntity class using the source and move assigned objects
    verifyFunctionalityInMoveOperations(supervisedEntityInstance_4, supervisedEntityInstance_4,
                                        TestCheckpoints::Checkpoint_0);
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

    return retval;
}
