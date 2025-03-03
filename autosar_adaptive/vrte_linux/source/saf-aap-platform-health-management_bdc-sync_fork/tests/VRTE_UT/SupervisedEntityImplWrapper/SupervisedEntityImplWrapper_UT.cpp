//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "MockRingBufferHelper.hpp"
#include "MockSupervisedEntityImpl.hpp"
#include "ara/phm/SupervisedEntityImplWrapper.h"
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

/// Helper function to test the functionality of SupervisedEntityImplWrapper class during move construction and move
/// assignment operations. This function is introduced to avoid repetitive lines of code in different test fixtures
void verifyFunctionalityInMoveOperations(ara::phm::SupervisedEntityImplWrapper& f_sourceSupEntityInstance_r,
                                         ara::phm::SupervisedEntityImplWrapper& f_movedSupEntityInstance_r,
                                         ara::phm::Checkpoint f_checkpointId)
{

    // *********** Report of checkpoint successful using the move constructed/assigned object ***********
    EXPECT_CALL(*s_mockSupervisedEntityImpl_p, ReportCheckpoint(f_checkpointId)).Times(Exactly(1));
    f_movedSupEntityInstance_r.ReportCheckpoint(f_checkpointId);

    // *********** Method calls from the original object are not possible anymore ***********
    // *********** if source and moved objects are different (no self reference cases) ***********
    if (&f_sourceSupEntityInstance_r != &f_movedSupEntityInstance_r)
    {
        EXPECT_CALL(*s_mockSupervisedEntityImpl_p, ReportCheckpoint(f_checkpointId)).Times(Exactly(0));
        f_sourceSupEntityInstance_r.ReportCheckpoint(f_checkpointId);
    }
}

/// @brief Unit Test of class SupervisedEntityImplWrapper
///
/// @page SupervisedEntityImplWrapperUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SupervisedEntityImplWrapper_UT
///      :id: TS_CLASS_SUPERVISED-ENTITY-IMPL-WRAPPER
///      :status: accepted
///      :tests:
///          SC_ARA_PHM_LIB
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities SupervisedEntityImplWrapper class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for dependent classes.
///
///      **Test cases**
///
///      .. doxygenpage:: SupervisedEntityImplWrapperUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class SupervisedEntityImplWrapper_UT : public ::testing::Test
{
protected:
    SupervisedEntityImplWrapper_UT()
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
    ~SupervisedEntityImplWrapper_UT()
    {
        // Do nothing
    }
};

/// @page SupervisedEntityImplWrapperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the successful construction of SupervisedEntityImplWrapper and verify member initialization**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Create an object of the                            |SupervisedEntityImplWrapper Object        |
/// |          |SupervisedEntityImplWrapper class                  |is created                                |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Verify the reporting of checkpoints and if the     |ReportCheckpoint() is called once         |
/// |          |unique pointer to the implementation class was     |                                          |
/// |          |initialized                                        |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImplWrapper_UT, VerifyValidConstructionAndDestruction)
{
    ara::phm::Checkpoint checkpointId{99U};

    ara::core::StringView instanceSpecifierPath("phm_se0Normal/RootSwComponentPrototype_0/Prototype0");
    ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    // *********** Successful construction ***********
    SupervisedEntityImplWrapper supervisedEntityImplWrapperObj(instanceSpecifierObj);

    EXPECT_CALL(*s_mockSupervisedEntityImpl_p, ReportCheckpoint(checkpointId)).Times(Exactly(1));

    supervisedEntityImplWrapperObj.ReportCheckpoint(checkpointId);
}

/// @page SupervisedEntityImplWrapperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify SupervisedEntityImplWrapper can ReportCheckpoint to PHM**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Create an object of the                            |SupervisedEntityImplWrapper Object        |
/// |          |SupervisedEntityImplWrapper class                  |is created                                |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Report of checkpoint min range value               |ReportCheckpoint() is called once         |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |3         |Report of checkpoint mid range value               |ReportCheckpoint() is called once         |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |4         |Report of checkpoint max range value               |ReportCheckpoint() is called once         |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |5         |Report of checkpoint Failed                        |ReportCheckpoint() is NOT called          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImplWrapper_UT, VerifyReportCheckpoint)
{
    ara::phm::Checkpoint checkpointId_MinValue{0U};
    ara::phm::Checkpoint checkpointId_MidValue_1{69420U};
    ara::phm::Checkpoint checkpointId_MidValue_2{0xDEADU};
    ara::phm::Checkpoint checkpointId_MaxValue{UINT32_MAX};

    ara::core::StringView instanceSpecifierPath("phm_se0Normal/RootSwComponentPrototype_0/Prototype0");
    ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    SupervisedEntityImplWrapper supervisedEntity(instanceSpecifierObj);

    // *********** Report of checkpoint min value ***********
    EXPECT_CALL(*s_mockSupervisedEntityImpl_p, ReportCheckpoint(checkpointId_MinValue)).Times(Exactly(1));
    supervisedEntity.ReportCheckpoint(checkpointId_MinValue);

    // *********** Report of checkpoint mid value ***********
    EXPECT_CALL(*s_mockSupervisedEntityImpl_p, ReportCheckpoint(checkpointId_MidValue_1)).Times(Exactly(1));
    supervisedEntity.ReportCheckpoint(checkpointId_MidValue_1);

    // *********** Report of checkpoint max value ***********

    EXPECT_CALL(*s_mockSupervisedEntityImpl_p, ReportCheckpoint(checkpointId_MaxValue)).Times(Exactly(1));
    supervisedEntity.ReportCheckpoint(checkpointId_MaxValue);

    // *********** Report of checkpoint failed ***********

    EXPECT_CALL(*s_mockSupervisedEntityImpl_p, ReportCheckpoint(checkpointId_MidValue_2)).Times(Exactly(1));

    supervisedEntity.ReportCheckpoint(checkpointId_MidValue_2);
}

/// @page SupervisedEntityImplWrapperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the default move construction of SupervisedEntityImplWrapper class**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Create an object of the                            |SupervisedEntityImplWrapper Object        |
/// |          |SupervisedEntityImplWrapper class                  |is created                                |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Verify the reporting of checkpoints when the       |ReportCheckpoint() is called once         |
/// |          |unique pointer to the implementation class was     |                                          |
/// |          |initialized                                        |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |3         |Move construct another SupervisedEntityImplWrapper |                                          |
/// |          |object using first instance                        |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |4         |Verify the reporting of checkpoints using the      |ReportCheckpoint() is called once         |
/// |          |move constructed object                            |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |5         |Verify the reporting of checkpoints is not         |ReportCheckpoint() is NOT called          |
/// |          |possible using the original object                 |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImplWrapper_UT, VerifyMoveConstruction)
{
    ara::phm::Checkpoint checkpointId{99U};

    ara::core::StringView instanceSpecifierPath("phm_se0Normal/RootSwComponentPrototype_0/Prototype0");
    ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    // *********** Construction using the regular constructor ***********
    SupervisedEntityImplWrapper supervisedEntityInstance_1(instanceSpecifierObj);

    EXPECT_CALL(*s_mockSupervisedEntityImpl_p, ReportCheckpoint(checkpointId)).Times(Exactly(1));
    supervisedEntityInstance_1.ReportCheckpoint(checkpointId);

    // *********** Move construction of another SupervisedEntityImplWrapper object ***********
    SupervisedEntityImplWrapper supervisedEntityInstance_2 = std::move(supervisedEntityInstance_1);

    // Verify all the functionalities of SupervisedEntityImplWrapper class using the source and move constructed objects
    verifyFunctionalityInMoveOperations(supervisedEntityInstance_1, supervisedEntityInstance_2, checkpointId);
}

/// @page SupervisedEntityImplWrapperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the default move assignment of SupervisedEntityImplWrapper class**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Create an object of the                            |SupervisedEntityImplWrapper Object        |
/// |          |SupervisedEntityImplWrapper class                  |is created                                |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Verify the reporting of checkpoints when the       |ReportCheckpoint() is called once         |
/// |          |unique pointer to the implementation class was     |                                          |
/// |          |initialized                                        |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |3         |Move assign another SupervisedEntityImplWrapper    |                                          |
/// |          |object using first instance                        |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |4         |Verify the reporting of checkpoints using the      |ReportCheckpoint() is called once         |
/// |          |move assigned object                               |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |5         |Verify the reporting of checkpoints is not         |ReportCheckpoint() is NOT called          |
/// |          |possible using the original object                 |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |6         |Move assign an SupervisedEntityImplWrapper         |                                          |
/// |          |object using the same object (self reference)      |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |7         |Verify the reporting of checkpoints using the      |ReportCheckpoint() is called once         |
/// |          |move assigned object                               |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImplWrapper_UT, VerifyMoveAssignment)
{
    ara::phm::Checkpoint checkpointId{99U};

    ara::core::StringView instanceSpecifierPath("phm_se0Normal/RootSwComponentPrototype_0/Prototype0");
    ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    // *********** Construction using the regular constructor ***********
    SupervisedEntityImplWrapper supervisedEntityInstance_1(instanceSpecifierObj);
    EXPECT_CALL(*s_mockSupervisedEntityImpl_p, ReportCheckpoint(checkpointId)).Times(Exactly(1));
    supervisedEntityInstance_1.ReportCheckpoint(checkpointId);

    // *********** Move assignment of another SupervisedEntityImplWrapper object ***********
    SupervisedEntityImplWrapper supervisedEntityInstance_2(instanceSpecifierObj);
    supervisedEntityInstance_2 = std::move(supervisedEntityInstance_1);

    // Verify all the functionalities of SupervisedEntityImplWrapper class using the source and move assigned objects
    verifyFunctionalityInMoveOperations(supervisedEntityInstance_1, supervisedEntityInstance_2, checkpointId);

    // *********** Move assignment in case of self references ***********
    SupervisedEntityImplWrapper supervisedEntityInstance_4(instanceSpecifierObj);

    // Do the move construction using self reference (same object being moved to same object!)
    supervisedEntityInstance_4 = std::move(supervisedEntityInstance_4);

    // Verify all the functionalities of SupervisedEntityImplWrapper class using the source and move assigned objects
    verifyFunctionalityInMoveOperations(supervisedEntityInstance_4, supervisedEntityInstance_4, checkpointId);
}

// main function of test script
int main(int argc, char** argv)
{
    int retval;

    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    retval = RUN_ALL_TESTS();

    delete s_mockSupervisedEntityImpl_p;

    return retval;
}
