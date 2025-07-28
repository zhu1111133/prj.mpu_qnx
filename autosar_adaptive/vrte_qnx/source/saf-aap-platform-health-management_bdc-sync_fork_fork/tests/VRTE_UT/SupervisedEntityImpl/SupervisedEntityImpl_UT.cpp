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

#include "MockOsClock.hpp"
#include "MockPhmFlatBuffer.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "ara/core/core_error_domain.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/phm/phmlib/SupervisedEntityImpl.h"
#include "bosch/vrte/saf/ipc/IpcClient.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "libcpp/MockNewDeleteOperators.hpp"
#include "mock_flatcfg.h"

using ::testing::_;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArgReferee;

using namespace ara::phm;
using namespace bosch::vrte;
using namespace bosch::vrte::saf;

bool PHMFlatBuffer::s_mockFlagValidPhmEcuCfg;
PHMFlatBuffer::PHMEcuCfg* PHMFlatBuffer::s_mockValidPhmEcuCfg_p;

namespace tests
{
namespace unittests
{

// clang-format off
/// @brief Unit Test of class SupervisedEntityImpl
///
/// @page SupervisedEntityImplUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SupervisedEntityImpl_UT
///      :id: TS_UT_PHMLIB-SUPERVISEDENTITYIMPL
///      :status: accepted
///      :tests:
///          SC_ARA_PHM_LIB
///      :tags:
///         test_boundary,
///         test_equi_class,
///         test_fault_inj,
///         test_interface,
///         test_req_based,
///         test_SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_00034
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities SupervisedEntityImpl class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for dependent classes.
///
///      **Test Method rationales**
///
///        +-------------------------------------+------------------+-----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
///        | Method                              | Test Method      | Details                                                   | Test case reference                                                                                          |
///        +=====================================+==================+===========================================================+==============================================================================================================+
///        | SupervisedEntityImpl                | Fault Injection, | | - Successful creation with connection to phmd           | | - `VerifySupervisedEntityImplConstruction`_                                                                |
///        | (InstanceSpecifier,                 | Interface,       | | - Successful creation, no connection to phmd            | | - `VerifyConstructionIpcConnectionFailure`_                                                                |
///        | CheckpointIpcClient*)               | Equivalence      | | - Creation Failed (exception thrown)                    | |                                                                                                            |
///        |                                     |                  | |   - Memory allocation fails                             | | - `MemoryAllocationFails`_                                                                                 |
///        |                                     |                  | |   - Error during reading of configuration file          | |                                                                                                            |
///        |                                     |                  | |     - Error returned from getSoftwareClusterList() API  | | - `VerifyConstruction_getSwClusterListReturnsError`_                                                       |
///        |                                     |                  | |     - No software cluster found                         | | - `VerifyConstructionNoSwCluster`_                                                                         |
///        |                                     |                  | |     - Found more than 1 software cluster                | | - `VerifyConstructionMultipleSwClusters`_                                                                  |
///        |                                     |                  | |     - Loading software cluster file failed              | | - `VerifyConstructionSwClusterLoadingFail`_                                                                |
///        |                                     |                  | |     - Failed to allocate flatcfg buffer                 | | - `VerifyConstructionNoFlatButtersConfigurationAccess`_                                                    |
///        |                                     |                  | |     - InstanceSpecifier not found in cfg file           | | - `VerifyConstructionNoMatchingInstanceSpecifier`_, `VerifyConstructionNoSupervisedEntityInterfaceList`_   |
///        |                                     |                  |                                                           |     `VerifyConstructionSupervisedEntityInterfaceListEmpty`_,                                                 |
///        +-------------------------------------+------------------+-----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
///        | ~SupervisedEntityImpl               | Interface        | | / (default destructor)                                  | All tests exercise the destructor                                                                            |
///        +-------------------------------------+------------------+-----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
///        | ReportCheckpoint                    | Boundary,        | | - Successful checkpoint reporting                       | |                                                                                                            |
///        | (ara::phm::Checkpoint)              | Equivalence,     | |   - minimum Checkpoint 0, 1                             | | - `VerifySupervisedEntityImplConstruction`_                                                                |
///        |                                     | Interface        | |   - mid Checkpoint 800                                  | | - `VerifySupervisedEntityImplConstruction`_                                                                |
///        |                                     |                  | |   - maximum Checkpoint UINT32_MAX-1, UINT32_MAX         | | - `VerifySupervisedEntityImplConstruction`_                                                                |
///        +-------------------------------------+------------------+-----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------+
///
///      **Test cases**
///
///      .. doxygenpage:: SupervisedEntityImplUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class SupervisedEntityImpl_UT : public ::testing::Test
{
public:
    SupervisedEntityImpl_UT() :
        instanceSpecifierPath("phm_se0Normal/RootSwComponentPrototype_0/Prototype0"),
        instanceSpecifierObj(ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value())
    {
    }

    void SetUp() override
    {
        mockFlatCfgPtr = new MockFlatCfg();
        PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = true;
        PHMFlatBuffer::s_mockPHMEcuCfg_p = new PHMFlatBuffer::MockPHMEcuCfg();
        PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = new PHMFlatBuffer::MockPhmSupervisedEntityInterface();
        PHMFlatBuffer::s_mockValidPhmEcuCfg_p = new PHMFlatBuffer::PHMEcuCfg();
    }

    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_mockPHMEcuCfg_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_mockValidPhmEcuCfg_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(mockFlatCfgPtr));

        delete PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p;
        delete PHMFlatBuffer::s_mockPHMEcuCfg_p;
        delete PHMFlatBuffer::s_mockValidPhmEcuCfg_p;
        delete mockFlatCfgPtr;
    }

    ~SupervisedEntityImpl_UT()
    {
        // Do nothing
    }

    ara::core::StringView instanceSpecifierPath;
    ara::core::InstanceSpecifier instanceSpecifierObj;
    std::unique_ptr<SupervisedEntityImpl::CheckpointIpcClient> ipcClient{
        std::make_unique<SupervisedEntityImpl::CheckpointIpcClient>()};
    test::LogCheck logCheck;
};

class ParameterizedSupervisedEntityImpl_UT : public SupervisedEntityImpl_UT,
                                             public ::testing::WithParamInterface<std::uint32_t>
{
};

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the successful construction of SupervisedEntityImpl class**
///
/// The test is executed multiple times to cover the boundaries of the following equivalence class
/// SupervisedEntityImpl.ReportCheckpoint(CheckpointId=[0, UINT32_MAX])
///
/// _`VerifySupervisedEntityImplConstruction`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the behavior of the dependent classes such    |None                                      |
/// |          |that reading of interface configurations           |                                          |
/// |          |and connection to the shared memory work fine      |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |None                                      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |3         |Verify if public methods of the class are executed |Construction successful, ipc client is    |
/// |          |successfully with the created object.              |invoked for sending the checkpoint id     |
/// |          |ReportCheckpoint(CheckpointId) is invoked with     |                                          |
/// |          |different values:                                  |                                          |
/// |          +---------------------------------------------------+                                          |
/// |          |Test Run 1: CheckpointId=0                         |                                          |
/// |          +---------------------------------------------------+                                          |
/// |          |Test Run 2: CheckpointId=1                         |                                          |
/// |          +---------------------------------------------------+                                          |
/// |          |Test Run 3: CheckpointId=800                       |                                          |
/// |          +---------------------------------------------------+                                          |
/// |          |Test Run 4: CheckpointId=UINT32_MAX-1              |                                          |
/// |          +---------------------------------------------------+                                          |
/// |          |Test Run 5: CheckpointId=UINT32_MAX                |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}

TEST_P(ParameterizedSupervisedEntityImpl_UT, VerifyConstruction)
{
    const std::uint32_t checkpointId = GetParam();

    // Test scenario 1: Construction of SupervisedEntityImpl is successful when:
    // 1. SupervisedEntity interface configuration reading is successful
    // 2. Construction of worker objects for connecting to IPC successful
    ara::core::Vector<ara::core::String> swClusters;
    swClusters.push_back("swc_x");
    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swClusters);
    int* dummy_p = new int();
    ara::core::Result<std::shared_ptr<void>> expect1 =
        ara::core::Result<std::shared_ptr<void>>::FromValue(std::shared_ptr<void>(dummy_p));
    PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*> expect2;
    PHMFlatBuffer::PhmSupervisedEntityInterface expect2_1[3];
    expect2.push_back(&expect2_1[0]);
    expect2.push_back(&expect2_1[1]);
    expect2.push_back(&expect2_1[2]);
    ara::core::String expect3("phm_se0Normal/RootSwComponentPrototype_0/foobar");
    ara::core::String expect3a("phm_se0Normal/RootSwComponentPrototype_0/Prototype0");
    ara::core::String expect4("phm_proc_0815");

    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));
        EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("swc_x"))).Times(1).WillOnce(Return(expect1));
        // Expect call of function GetPHMEcuCfg(...) here.
        // NOTE: It is not possible to do that with GMock because GetPHMEcuCfg is not a class method.
        //       So no EXPECT_CALL statement here!
        EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface())
            .Times(2)
            .WillRepeatedly(Return(&expect2));
        // Second element in Supervised Entity Interface list is matching
        EXPECT_CALL(*PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p, instanceSpecifier())
            .WillOnce(Return(&expect3))
            .WillOnce(Return(&expect3a));
        EXPECT_CALL(*PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p, interfacePath())
            .Times(1)
            .WillOnce(Return(&expect4));

        //  **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon() method ****
        EXPECT_CALL(*ipcClient, init).WillOnce(Return(true));

        //  **** Expectations from ReportCheckpoint() method ****
        EXPECT_CALL(*ipcClient, sendEmplace(_, checkpointId)).WillOnce(Return(true));
    }

    SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj, std::move(ipcClient));

    // Verify that the public interfaces of the SupervisedEntityImpl can be executed successfully, as all
    // internal pointers are properly constructed
    supervisedEntityInstance.ReportCheckpoint(checkpointId);
}

INSTANTIATE_TEST_CASE_P(SupervisedEntityCheckpointReportingTests, ParameterizedSupervisedEntityImpl_UT,
                        ::testing::Values(std::numeric_limits<std::uint32_t>::min(),
                                          std::numeric_limits<std::uint32_t>::min() + 1, 800,
                                          std::numeric_limits<std::uint32_t>::max() - 1,
                                          std::numeric_limits<std::uint32_t>::max()),
                        [](const ::testing::TestParamInfo<ParameterizedSupervisedEntityImpl_UT::ParamType>& info)
                        {
                            const std::string name = "CheckpointId_" + std::to_string(info.param);
                            return name;
                        });

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when no matching instance specifier is
/// configured**
///
/// _`VerifyConstructionNoMatchingInstanceSpecifier`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the behavior of the dependent classes such    |None                                      |
/// |          |that reading of interface configurations           |                                          |
/// |          |and connection to the shared memory work fine.     |                                          |
/// |          |Configuration does not contain the requested       |                                          |
/// |          |InstanceSpecifier                                  |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |Construction fails with std::runtime_error|
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionNoMatchingInstanceSpecifier)
{
    ara::core::Vector<ara::core::String> swClusters;
    swClusters.push_back("swc_x");
    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swClusters);
    int* dummy_p = new int();
    ara::core::Result<std::shared_ptr<void>> expect1 =
        ara::core::Result<std::shared_ptr<void>>::FromValue(std::shared_ptr<void>(dummy_p));
    PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*> expect2;
    PHMFlatBuffer::PhmSupervisedEntityInterface expect2_1[2];
    expect2.push_back(&expect2_1[0]);
    expect2.push_back(&expect2_1[1]);
    ara::core::String expect3("phm_se0Normal/RootSwComponentPrototype_0/not_existing");

    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));
        EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("swc_x"))).Times(1).WillOnce(Return(expect1));
        // Expect call of function GetPHMEcuCfg(...) here.
        // NOTE: It is not possible to do that with GMock because GetPHMEcuCfg is not a class method.
        //       So no EXPECT_CALL statement here!
        EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface())
            .Times(2)
            .WillRepeatedly(Return(&expect2));
        // Failure injection: No matching Instance Specifier is configured
        EXPECT_CALL(*PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p, instanceSpecifier())
            .Times(2)
            .WillRepeatedly(Return(&expect3));

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath() method ****
        EXPECT_CALL(*ipcClient, init).Times(0);
    }

    logCheck.capture();
    EXPECT_THROW(SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj, std::move(ipcClient)),
                 std::runtime_error);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Could not find Supervised Entity instance specifier"}},
                        true /*permissive*/);
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when Supervised Entity Interface list
/// has no configured elements**
///
/// _`VerifyConstructionSupervisedEntityInterfaceListEmpty`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the behavior of the dependent classes such    |None                                      |
/// |          |that reading of interface configurations           |                                          |
/// |          |returns no PhmSupervisedEntityInterface            |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |Construction fails with std::runtime_error|
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionSupervisedEntityInterfaceListEmpty)
{
    ara::core::Vector<ara::core::String> swClusters;
    swClusters.push_back("swc_x");
    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swClusters);
    int* dummy_p = new int();
    ara::core::Result<std::shared_ptr<void>> expect1 =
        ara::core::Result<std::shared_ptr<void>>::FromValue(std::shared_ptr<void>(dummy_p));
    PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*> expect2;

    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));
        EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("swc_x"))).Times(1).WillOnce(Return(expect1));
        // Expect call of function GetPHMEcuCfg(...) here.
        // NOTE: It is not possible to do that with GMock because GetPHMEcuCfg is not a class method.
        //       So no EXPECT_CALL statement here!
        // Failure injection: Empty list of Supervised Entity Interfaces is configured
        EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface())
            .Times(2)
            .WillRepeatedly(Return(&expect2));

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath() method ****
        EXPECT_CALL(*ipcClient, init).Times(0);
    }

    logCheck.capture();
    EXPECT_THROW(SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj, std::move(ipcClient)),
                 std::runtime_error);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Could not find Supervised Entity instance specifier"}},
                        true /*permissive*/);
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when Supervised Entity Interfaces are
/// not configured**
///
/// _`VerifyConstructionNoSupervisedEntityInterfaceList`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the behavior of the dependent classes such    |None                                      |
/// |          |that PhmSupervisedEntityInterface()                |                                          |
/// |          |returns nullptr                                    |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |Construction fails with std::runtime_error|
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionNoSupervisedEntityInterfaceList)
{
    ara::core::Vector<ara::core::String> swClusters;
    swClusters.push_back("swc_x");
    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swClusters);
    int* dummy_p = new int();
    ara::core::Result<std::shared_ptr<void>> expect1 =
        ara::core::Result<std::shared_ptr<void>>::FromValue(std::shared_ptr<void>(dummy_p));

    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****

        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));
        EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("swc_x"))).Times(1).WillOnce(Return(expect1));
        // Expect call of function GetPHMEcuCfg(...) here.
        // NOTE: It is not possible to do that with GMock because GetPHMEcuCfg is not a class method.
        //       So no EXPECT_CALL statement here!
        // Failure injection: No Supervised Entity Interfaces are configured -> no list is returned
        EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface())
            .Times(1)
            .WillRepeatedly(Return(nullptr));

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath() method ****
        EXPECT_CALL(*ipcClient, init).Times(0);
    }

    logCheck.capture();
    EXPECT_THROW(SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj, std::move(ipcClient)),
                 std::runtime_error);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Could not find Supervised Entity instance specifier"}},
                        true /*permissive*/);
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when access to FlatBuffers
/// configuration is not possible**
///
/// _`VerifyConstructionNoFlatButtersConfigurationAccess`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the behavior of the dependent classes such    |None                                      |
/// |          |that GetPHMEcuCfg() returns nullptr                |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |Construction fails with std::runtime_error|
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionNoFlatButtersConfigurationAccess)
{
    ara::core::Vector<ara::core::String> swClusters;
    swClusters.push_back("swc_x");
    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swClusters);
    int* dummy_p = new int();
    ara::core::Result<std::shared_ptr<void>> expect1 =
        ara::core::Result<std::shared_ptr<void>>::FromValue(std::shared_ptr<void>(dummy_p));
    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****

        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));
        EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("swc_x"))).Times(1).WillOnce(Return(expect1));
        // Expect call of function GetPHMEcuCfg(...) here.
        // NOTE: It is not possible to do that with GMock because GetPHMEcuCfg is not a class method.
        //       So no EXPECT_CALL statement here!
        PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = false;

        // Failure injection: GetPHMEcuCfg(...) return nullptr.

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath() method ****
        EXPECT_CALL(*ipcClient, init).Times(0);
    }

    // Call SUT SupervisedEntityImpl()
    logCheck.capture();
    EXPECT_THROW(SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj, std::move(ipcClient)),
                 std::runtime_error);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Failed to allocate flatcfg buffer"}}, true /*permissive*/);
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when SW cluster configuration loading
/// fails (e.g. due to version incompatibility)**
///
/// :need:`SWS_SAF_PHM_LIB_PROCESS_FLATBUFFER_COMPATIBILITY_CHECK_00034`
/// _`VerifyConstructionSwClusterLoadingFail`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the behavior of the dependent classes such    |None                                      |
/// |          |load(swcluster) returns an error                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |Construction fails with std::runtime_error|
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionSwClusterLoadingFail)
{
    ara::core::Vector<ara::core::String> swClusters;
    swClusters.push_back("swc_x");
    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swClusters);
    ara::core::Result<std::shared_ptr<void>> expect1 =
        ara::core::Result<std::shared_ptr<void>>::FromError(ara::core::CoreErrc::kInvalidArgument);
    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****

        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));
        // Failure injection: Loading of SW cluster configuration fail
        EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("swc_x"))).Times(1).WillOnce(Return(expect1));

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath() method ****
        EXPECT_CALL(*ipcClient, init).Times(0);
    }

    // Call SUT SupervisedEntityImpl()
    logCheck.capture();
    EXPECT_THROW(SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj, std::move(ipcClient)),
                 std::runtime_error);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Failed to load configuration data", "Invalid argument"}},
                        true /*permissive*/);
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when GetSwClusterList() returns
/// multiple software clusters**
///
/// _`VerifyConstructionMultipleSwClusters`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the behavior of the dependent classes such    |None                                      |
/// |          |that getSwClusterList() returns multiple names     |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |Construction fails with std::runtime_error|
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionMultipleSwClusters)
{
    ara::core::Vector<ara::core::String> swClusters{"swc_x", "swc_y"};
    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swClusters);
    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****
        // Failure injection: Multiple SW cluster configurations available
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath() method ****
        EXPECT_CALL(*ipcClient, init).Times(0);
    }

    // Call SUT SupervisedEntityImpl()
    logCheck.capture();
    EXPECT_THROW(SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj, std::move(ipcClient)),
                 std::runtime_error);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Found more software cluster configurations than expected"}},
                        true /*permissive*/);
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when GetSwClusterList() returns
/// an error**
///
/// _`VerifyConstruction_getSwClusterListReturnsError`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the behavior of the dependent classes such    |None                                      |
/// |          |that getSwClusterList() returns an error           |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |Construction fails with std::runtime_error|
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstruction_getSwClusterListReturnsError)
{
    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromError(ara::core::CoreErrc::kInvalidArgument);
    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****
        // Failure injection: Multiple SW cluster configurations available
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath() method ****
        EXPECT_CALL(*ipcClient, init).Times(0);
    }

    logCheck.capture();
    EXPECT_THROW(SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj, std::move(ipcClient)),
                 std::runtime_error);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Failed to load configuration data", "Invalid argument"}},
                        true /*permissive*/);
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when no SW cluster configuration
/// is available**
///
/// _`VerifyConstructionNoSwCluster`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the behavior of the dependent classes such    |None                                      |
/// |          |that getSwClusterList() returns no swclusters      |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |Construction fails with std::runtime_error|
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionNoSwCluster)
{
    ara::core::Vector<ara::core::String> swClusters;
    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swClusters);
    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****
        // Failure injection: No SW cluster configuration available
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath() method ****
        EXPECT_CALL(*ipcClient, init).Times(0);
    }

    logCheck.capture();
    EXPECT_THROW(SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj, std::move(ipcClient)),
                 std::runtime_error);
    logCheck.expectLogs(__LINE__, {{"ERROR", "No software cluster found"}}, true /*permissive*/);
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when the connection to the
/// shared memory fails**
///
/// _`VerifyConstructionIpcConnectionFailure`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the scenario that the connection to the shared|None                                      |
/// |          |memory fails                                       |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |Error logged, stating connection failure  |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |3         |Report a checkpoint                                |No error observed, as the API does not    |
/// |          |                                                   |allow to return an error.                 |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionIpcConnectionFailure)
{
    // Test scenario 11: Construction of SupervisedEntityImpl failed when:
    // Connection to the shared memory fails

    ara::core::Vector<ara::core::String> swClusters;
    swClusters.push_back("swc_x");
    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swClusters);
    int* dummy_p = new int();
    ara::core::Result<std::shared_ptr<void>> expect1 =
        ara::core::Result<std::shared_ptr<void>>::FromValue(std::shared_ptr<void>(dummy_p));
    PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*> expect2;
    PHMFlatBuffer::PhmSupervisedEntityInterface expect2_1[1];
    expect2.push_back(&expect2_1[0]);
    ara::core::String expect3a("phm_se0Normal/RootSwComponentPrototype_0/Prototype0");
    ara::core::String expect4("phm_proc_0815");
    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));
        EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("swc_x"))).Times(1).WillOnce(Return(expect1));
        // Expect call of function GetPHMEcuCfg(...) here.
        // NOTE: It is not possible to do that with GMock because GetPHMEcuCfg is not a class method.
        //       So no EXPECT_CALL statement here!
        EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface())
            .Times(2)
            .WillRepeatedly(Return(&expect2));
        // Second element in Supervised Entity Interface list is matching
        EXPECT_CALL(*PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p, instanceSpecifier())
            .WillOnce(Return(&expect3a));
        EXPECT_CALL(*PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p, interfacePath())
            .Times(1)
            .WillOnce(Return(&expect4));

        //  **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon() method ****
        // Failure injection: Connection to shared memory fails
        EXPECT_CALL(*ipcClient, init).WillOnce(Return(false));

        //  **** Expectations from ReportCheckpoint() method ****
        EXPECT_CALL(*ipcClient, sendEmplace(_, _)).WillRepeatedly(Return(false));
    }

    // Call SUT SupervisedEntityImpl()
    logCheck.capture();
    SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj, std::move(ipcClient));
    logCheck.expectLogs(__LINE__, {{"ERROR", "Connection to PHM daemon failed"}}, true /*permissive*/);

    // Verify that the public interfaces of the SupervisedEntityImpl can be executed successfully, as all
    // internal pointers are properly constructed
    supervisedEntityInstance.ReportCheckpoint(800U);
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when no heap memory
/// can be allocated**
///
/// _`MemoryAllocationFails`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the new operator to make memory allocation    |None                                      |
/// |          |fail                                               |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |Throws std::bad alloc exception           |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, MemoryAllocationFails)
{
    s_mockNewfailNewOperation = true;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(SupervisedEntityImpl::CheckpointIpcClient);
    EXPECT_THROW(SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj), std::bad_alloc);
    s_mockNewfailNewOperation = false;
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
