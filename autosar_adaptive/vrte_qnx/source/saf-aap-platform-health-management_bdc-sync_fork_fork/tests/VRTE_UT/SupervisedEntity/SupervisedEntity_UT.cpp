//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// \copyright (c) 2020-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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

// clang-format off
/// @brief Unit Test of SupervisedEntity class
///
/// @page SupervisedEntityUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SupervisedEntity_UT
///      :id: TS_UT_PHMLIB-SUPERVISEDENTITY
///      :status: accepted
///      :tests:
///         SC_ARA_PHM_LIB,
///         SWS_PHM_01211,
///         SWS_PHM_01212,
///         SWS_PHM_01213
///      :tags:
///         test_boundary,
///         test_equi_class,
///         test_fault_inj,
///         test_interface,
///         test_req_based,
///         test_SWS_PHM_01123,
///         test_SWS_PHM_01127,
///         test_SWS_PHM_01214,
///         test_SWS_PHM_01215
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of SupervisedEntity class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for dependent classes.
///
///      **Test Method Rationales**
///
///        +---------------------+------------------+------------------------------------------------------------------+---------------------------------------------------+
///        | Method              | Test Method      | Details                                                          | Test case reference                               |
///        +=====================+==================+==================================================================+===================================================+
///        | Constructor         | Fault Injection, | | - Successful creation                                          | | `VerifySupervisedEntityConstruction`_           |
///        |                     | Interface,       | | - Creation failed (exception thrown)                           | |                                                 |
///        |                     | Equivalence,     | |   - Memory allocation fail                                     | | `VerifySupervisedEntityConstruction`_           |
///        |                     | Requirement      | |   - Exception thrown by dependent class                        | | `VerifySupervisedEntityConstruction`_           |
///        +---------------------+------------------+------------------------------------------------------------------+---------------------------------------------------+
///        | Move Constructor    | Interface,       | | / (Default move constructor)                                   | | `VerifySupervisedEntityMoveConstruction`_       |
///        |                     | Requirement      | |                                                                | |                                                 |
///        +---------------------+------------------+------------------------------------------------------------------+---------------------------------------------------+
///        | Move Assignment     | Interface,       | | / (Default move assignment)                                    | | `VerifySupervisedEntityMoveAssignment`_         |
///        |                     | Requirement      | |                                                                | |                                                 |
///        +---------------------+------------------+------------------------------------------------------------------+---------------------------------------------------+
///        | Destructor          | Interface,       | | / (Virtual Destructor)                                         | | `ReqBasedTest_SWS_PHM_01211_VerifyDestructor`_  |
///        |                     | Requirement      | |                                                                | |                                                 |
///        +---------------------+------------------+------------------------------------------------------------------+---------------------------------------------------+
///        | ReportCheckpoint()  | Interface,       | | - Successful reporting, checkpoint id [0, UINT32_MAX]          | | `VerifySupervisedEntityReportCheckpoint`_       |
///        |                     | Equivalence,     | |   (No failure case possible, no invalid range possible)        | |                                                 |
///        |                     | Boundary,        | |                                                                | |                                                 |
///        |                     | Requirement      | |                                                                | |                                                 |
///        +---------------------+------------------+------------------------------------------------------------------+---------------------------------------------------+
///
///         Additional requirement based tests are:
///
///             - `ReqBasedTest_SWS_PHM_01212_VerifyCopyConstructorNotAvailable`_
///             - `ReqBasedTest_SWS_PHM_01213_VerifyCopyAssignmentOperatorNotAvailable`_
///
///      **Test cases**
///
///      .. doxygenpage:: SupervisedEntityUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

// extern bool MockSupervisedEntityImplWrapper::s_throwExceptionDuringConstruction;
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
    void SetUp() override
    {
        s_mockSupervisedEntityPtr = mockSupervisedEntityPtr;
    }
    void TearDown() override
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
/// | _`VerifySupervisedEntityConstruction`
/// | :need:`SWS_PHM_01123`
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
/// |      1  |Create an object of SupervisedEntity class with failing       | SupervisedEntity Instantiation |
/// |         |heap allocation                                               | fails with std:bad_alloc       |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      2  |Create an object of SupervisedEntity class with failing       | SupervisedEntity Instantiation |
/// |         |SupervisedEntityImplWrapper construction                      | fails with std::runtime_error  |
/// +---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntity_UT, VerifyConstruction)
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
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0;
    EXPECT_THROW(SupervisedEntity<TestCheckpoints> faultySupervisedEntityInstance(instanceSpecifierObj),
                 std::bad_alloc);
    s_mockNewfailNewOperation = false;

    MockSupervisedEntityImplWrapper::s_throwExceptionDuringConstruction = true;
    EXPECT_THROW(SupervisedEntity<TestCheckpoints> faultySupervisedEntityInstance(instanceSpecifierObj),
                 std::runtime_error);
    MockSupervisedEntityImplWrapper::s_throwExceptionDuringConstruction = false;
}

/// @page SupervisedEntityUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// | _`VerifySupervisedEntityReportCheckpoint`
/// | :need:`SWS_PHM_01127`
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
}

/// @page SupervisedEntityUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// | _`VerifySupervisedEntityMoveConstruction`
/// | :need:`SWS_PHM_01214`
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
/// | _`VerifySupervisedEntityMoveAssignment`
/// | :need:`SWS_PHM_01215`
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
/// |*Test Scenario 3: Move assignment in case of self references*                                            |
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

    // *********** Test Scenario 3: Move assignment in case of self references ***********
    SupervisedEntity<TestCheckpoints> supervisedEntityInstance_4(instanceSpecifierObj);

    // Do the move construction using self reference (same object being moved to same object!)
    supervisedEntityInstance_4 = std::move(supervisedEntityInstance_4);

    // Verify all the functionalities of SupervisedEntity class using the source and move assigned objects
    verifyFunctionalityInMoveOperations(supervisedEntityInstance_4, supervisedEntityInstance_4,
                                        TestCheckpoints::Checkpoint_0);
}

/// @page SupervisedEntityUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// | _`ReqBasedTest_SWS_PHM_01212_VerifyCopyConstructorNotAvailable`
/// | :need:`SWS_PHM_01212`
///
/// ========= ===================================================== =================================
/// Test Step Description                                           Expected Result
///                                                                 of std::is_copy_constructible
/// ========= ===================================================== =================================
///     1     Construct and check SupervisedEntity class object     FALSE
///           is copy-constructible
/// ========= ===================================================== =================================
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntity_UT, ReqBasedTest_SWS_PHM_01212_VerifyCopyConstructorNotAvailable)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 0U,
        Checkpoint_1 = 1U
    };

    // check for user defined or default copy constructor availability
    ASSERT_FALSE(std::is_copy_constructible<SupervisedEntity<TestCheckpoints>>::value);
}

/// @page SupervisedEntityUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// | _`ReqBasedTest_SWS_PHM_01213_VerifyCopyAssignmentOperatorNotAvailable`
/// | :need:`SWS_PHM_01213`
///
/// ========= ===================================================== =================================
/// Test Step Description                                           Expected Result
///                                                                 of std::is_copy_assignable
/// ========= ===================================================== =================================
///     1     Construct and check SupervisedEntity class object     FALSE
///           is copy-assignable
/// ========= ===================================================== =================================
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntity_UT, ReqBasedTest_SWS_PHM_01213_VerifyCopyAssignmentOperatorNotAvailable)
{
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 0U,
        Checkpoint_1 = 1U
    };

    // check for user defined or default copy assignemnt operator availability
    ASSERT_FALSE(std::is_copy_assignable<SupervisedEntity<TestCheckpoints>>::value);
}

/// @brief Flag to set in case SupervisedEntity class destructor is called
bool isSupervisedEntityDestructorVirtual{false};
template <typename EnumT>
class SupervisedEntityTestWrapper : public SupervisedEntity<EnumT>
{
public:
    explicit SupervisedEntityTestWrapper(const ara::core::InstanceSpecifier& instance) noexcept(false) :
        SupervisedEntity<EnumT>(instance)
    {
        isSupervisedEntityDestructorVirtual = false;
    }

    SupervisedEntityTestWrapper(const SupervisedEntityTestWrapper& se) = delete;
    SupervisedEntityTestWrapper(SupervisedEntityTestWrapper&& se) noexcept = default;
    SupervisedEntityTestWrapper& operator=(const SupervisedEntityTestWrapper& se) = delete;
    SupervisedEntityTestWrapper& operator=(SupervisedEntityTestWrapper&& se) noexcept = default;

    ~SupervisedEntityTestWrapper() noexcept
    {
        isSupervisedEntityDestructorVirtual = true;
    }
};

/// @page SupervisedEntityUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// | _`ReqBasedTest_SWS_PHM_01211_VerifyDestructor`
/// | :need:`SWS_PHM_01211`
///
/// ========= ======================================================= ============================
/// Test Step Description                                             Expected Result
/// ========= ======================================================= ============================
///   SETUP   SupervisedEntityTestWrapper is derived from
///           SupervisedEntity class
///     1     Create SupervisedEntityTestWrapper class instance and
///           assign it to the SupervisedEntity class pointer
///     2     Delete the SupervisedEntity pointer, which invokes the
///           destructor of base and derived class
///     3     Validate the SupervisedEntityTestWrapper destructor is  TRUE
///           called                                                  (SupervisedEntity class has
///                                                                   virtual destructor)
/// ========= ======================================================= ============================
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntity_UT, ReqBasedTest_SWS_PHM_01211_VerifyDestructor)
{
    // 1
    enum class TestCheckpoints : uint32_t
    {
        Checkpoint_0 = 0U,
        Checkpoint_1 = 1U
    };

    ara::core::StringView instanceSpecifierPath("phm_se0Normal/RootSwComponentPrototype_0/Prototype0");
    ara::core::InstanceSpecifier instanceSpecifierObj =
        ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value();

    SupervisedEntity<TestCheckpoints>* supervisedEntityInstance =
        new SupervisedEntityTestWrapper<TestCheckpoints>(instanceSpecifierObj);

    EXPECT_CALL(*s_mockSupervisedEntityPtr.lock(),
                ReportCheckpoint(static_cast<ara::phm::Checkpoint>(TestCheckpoints::Checkpoint_0)))
        .Times(Exactly(1));
    supervisedEntityInstance->ReportCheckpoint(TestCheckpoints::Checkpoint_0);

    // 2
    // This will invoke the destructor of SupervisedEntity class and then deallocate the memory.
    delete supervisedEntityInstance;
    EXPECT_TRUE(isSupervisedEntityDestructorVirtual);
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
