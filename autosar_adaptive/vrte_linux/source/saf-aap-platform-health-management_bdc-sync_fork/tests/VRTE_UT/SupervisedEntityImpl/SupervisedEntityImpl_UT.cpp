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

#include "MockISafetyLogger.hpp"
#include "MockPhmEcuCfgTranslator.hpp"
#include "MockPhmFlatBuffer.hpp"
#include "MockRingBufferHelper.hpp"
#include "MockSharedMemory.hpp"
#include "MockSupervisedEntityIfAppl.hpp"
#include "ara/core/core_error_domain.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/phm/phmlib/SupervisedEntityImpl.h"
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

/// @brief Unit Test of class SupervisedEntityImpl
///
/// @page SupervisedEntityImplUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SupervisedEntityImpl_UT
///      :id: TS_CLASS_SUPERVISED-ENTITY-IMPL
///      :status: accepted
///      :tests:
///          SC_ARA_PHM_LIB
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities SupervisedEntityImpl class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for dependent classes.
///
///      **Test cases**
///
///      .. doxygenpage:: SupervisedEntityImplUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class SupervisedEntityImpl_UT : public ::testing::Test
{
public:
    SupervisedEntityImpl_UT() :
        instanceSpecifierPath("phm_se0Normal/RootSwComponentPrototype_0/Prototype0"),
        instanceSpecifierObj(ara::core::InstanceSpecifier::Create(instanceSpecifierPath).Value()),
        mockNumOfCheckpoints(5U),
        mockSupervisedEntityId(99548U),
        sharedDataHeader(),
        mockInvalidInstanceSpecifier("phm_se0Normal/RootSwComponentPrototype_0/Prototype1000"),
        // mockDataNode(),
        mockProcessName("phm_se0Normal"),
        mockPrototypeName("Prototype0")
    {
    }

    void SetUp()
    {
        // Do nothing
    }

    void TearDown()
    {
        // Do nothing
    }

    ~SupervisedEntityImpl_UT()
    {
        // Do nothing
    }

    ara::core::StringView instanceSpecifierPath;
    ara::core::InstanceSpecifier instanceSpecifierObj;
    uint16_t mockNumOfCheckpoints;
    uint32_t mockSupervisedEntityId;
    ifappl::SupervisedEntityHeader sharedDataHeader;
    ara::core::String mockInvalidInstanceSpecifier;
    ara::core::String mockProcessName;
    ara::core::String mockPrototypeName;
};

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the successful construction of SupervisedEntityImpl class**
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
/// |3         |Verify if public methods of the class are executed |Construction successful (Method calls are |
/// |          |successfully with the created object               |successful and doesn't return error code) |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstruction)
{
    // Test scenario 1: Construction of SupervisedEntityImpl is successful when:
    // 1. SupervisedEntity interface configuration reading is successful
    // 2. Construction of worker objects for connecting to IPC successful
    (void)PHMFlatBuffer::s_MockPhmAliveSupervision_p;
    (void)PHMFlatBuffer::s_MockPhmLogicalSupervision_p;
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
    bosch::vrte::saf::ipc::MockSharedMemoryInstanceData baseClassData;

    // Set test case specific mocks/globals

    mockFlatCfgPtr = new MockFlatCfg();
    PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = true;
    // Specify return value of function GetPHMEcuCfg(...)
    PHMFlatBuffer::s_mockValidPhmEcuCfg_p = new PHMFlatBuffer::PHMEcuCfg();
    PHMFlatBuffer::s_mockPHMEcuCfg_p = new PHMFlatBuffer::MockPHMEcuCfg();
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = new PHMFlatBuffer::MockPhmSupervisedEntityInterface();
    bosch::vrte::saf::ipc::s_mockSharedMemoryInstanceData_p = &baseClassData;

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

        EXPECT_CALL(*ipc::s_mockSharedMemory_p, connectReadWrite()).Times(1).WillOnce(Return(true));
        EXPECT_CALL(*ipc::s_mockSharedMemory_p, getPointer()).Times(1).WillOnce(Return(&sharedDataHeader));

        //  **** Expectations from ReportCheckpoint() method ****

        EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfAppl_p, reportCheckpoint(800U)).Times(1).WillOnce(Return(true));
    }

    // Call SUT SupervisedEntityImpl()
    SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj);
    EXPECT_EQ(baseClassData.k_sharedMemoryPath, ara::core::String("/") + expect4);
    // Verify that the public interfaces of the SupervisedEntityImpl can be executed successfully, as all
    // internal pointers are properly constructed
    // Call SUT ReportCheckpoint()
    supervisedEntityInstance.ReportCheckpoint(800U);

    // Clean-up test case specific mocks/globals

    bosch::vrte::saf::ipc::s_mockSharedMemoryInstanceData_p = nullptr;
    delete PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p;
    delete PHMFlatBuffer::s_mockPHMEcuCfg_p;
    delete PHMFlatBuffer::s_mockValidPhmEcuCfg_p;
    delete mockFlatCfgPtr;
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when no matching instance specifier is
/// configured**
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
/// |3         |Verify if public methods of the class are executed |Construction successful (Method calls are |
/// |          |successfully with the created object               |successful and doesn't return error code) |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionNoMatchingInstanceSpecifier)
{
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
    PHMFlatBuffer::PhmSupervisedEntityInterface expect2_1[2];
    expect2.push_back(&expect2_1[0]);
    expect2.push_back(&expect2_1[1]);
    ara::core::String expect3("phm_se0Normal/RootSwComponentPrototype_0/not_existing");

    // Set test case specific mocks/globals

    mockFlatCfgPtr = new MockFlatCfg();
    PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = true;
    // Specify return value of function GetPHMEcuCfg(...)
    PHMFlatBuffer::s_mockValidPhmEcuCfg_p = new PHMFlatBuffer::PHMEcuCfg();
    PHMFlatBuffer::s_mockPHMEcuCfg_p = new PHMFlatBuffer::MockPHMEcuCfg();
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = new PHMFlatBuffer::MockPhmSupervisedEntityInterface();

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

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon() method ****

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::warning, _)).Times(1);
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from ReportCheckpoint() method ****

        EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfAppl_p, reportCheckpoint(800U)).Times(0);
    }

    // Call SUT SupervisedEntityImpl()
    SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj);
    // Verify that the public interfaces of the SupervisedEntityImpl can be executed successfully, as all
    // internal pointers are properly constructed
    // Call SUT ReportCheckpoint()
    supervisedEntityInstance.ReportCheckpoint(800U);

    // Clean-up test case specific mocks/globals

    delete PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p;
    delete PHMFlatBuffer::s_mockPHMEcuCfg_p;
    delete PHMFlatBuffer::s_mockValidPhmEcuCfg_p;
    delete mockFlatCfgPtr;
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when Supervised Entity Interface list
/// has no configured elements**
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
/// |3         |Verify if public methods of the class are executed |Construction successful (Method calls are |
/// |          |successfully with the created object               |successful and doesn't return error code) |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionSupervisedEntityInterfaceListEmpty)
{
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

    // Set test case specific mocks/globals

    mockFlatCfgPtr = new MockFlatCfg();
    PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = true;
    // Specify return value of function GetPHMEcuCfg(...)
    PHMFlatBuffer::s_mockValidPhmEcuCfg_p = new PHMFlatBuffer::PHMEcuCfg();
    PHMFlatBuffer::s_mockPHMEcuCfg_p = new PHMFlatBuffer::MockPHMEcuCfg();
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = new PHMFlatBuffer::MockPhmSupervisedEntityInterface();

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

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon() method ****

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::warning, _)).Times(1);
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from ReportCheckpoint() method ****

        EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfAppl_p, reportCheckpoint(800U)).Times(0);
    }

    // Call SUT SupervisedEntityImpl()
    SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj);
    // Verify that the public interfaces of the SupervisedEntityImpl can be executed successfully, as all
    // internal pointers are properly constructed
    // Call SUT ReportCheckpoint()
    supervisedEntityInstance.ReportCheckpoint(800U);

    // Clean-up test case specific mocks/globals

    delete PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p;
    delete PHMFlatBuffer::s_mockPHMEcuCfg_p;
    delete PHMFlatBuffer::s_mockValidPhmEcuCfg_p;
    delete mockFlatCfgPtr;
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when Supervised Entity Interfaces are
/// not configured**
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
/// |3         |Verify if public methods of the class are executed |Construction successful (Method calls are |
/// |          |successfully with the created object               |successful and doesn't return error code) |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionNoSupervisedEntityInterfaceList)
{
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

    // Set test case specific mocks/globals

    mockFlatCfgPtr = new MockFlatCfg();
    PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = true;
    // Specify return value of function GetPHMEcuCfg(...)
    PHMFlatBuffer::s_mockValidPhmEcuCfg_p = new PHMFlatBuffer::PHMEcuCfg();
    PHMFlatBuffer::s_mockPHMEcuCfg_p = new PHMFlatBuffer::MockPHMEcuCfg();
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = new PHMFlatBuffer::MockPhmSupervisedEntityInterface();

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

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon() method ****

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::warning, _)).Times(1);
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from ReportCheckpoint() method ****

        EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfAppl_p, reportCheckpoint(800U)).Times(0);
    }

    // Call SUT SupervisedEntityImpl()
    SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj);
    // Verify that the public interfaces of the SupervisedEntityImpl can be executed successfully, as all
    // internal pointers are properly constructed
    // Call SUT ReportCheckpoint()
    supervisedEntityInstance.ReportCheckpoint(800U);

    // Clean-up test case specific mocks/globals

    delete PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p;
    delete PHMFlatBuffer::s_mockPHMEcuCfg_p;
    delete PHMFlatBuffer::s_mockValidPhmEcuCfg_p;
    delete mockFlatCfgPtr;
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when access to FlatBuffers
/// configuration is not possible**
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
/// |3         |Verify if public methods of the class are executed |Construction successful (Method calls are |
/// |          |successfully with the created object               |successful and doesn't return error code) |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionNoFlatButtersConfigurationAccess)
{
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

    // Set test case specific mocks/globals

    mockFlatCfgPtr = new MockFlatCfg();
    // Specify return value of function GetPHMEcuCfg(...) to be nullptr
    PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = false;
    PHMFlatBuffer::s_mockPHMEcuCfg_p = new PHMFlatBuffer::MockPHMEcuCfg();
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = new PHMFlatBuffer::MockPhmSupervisedEntityInterface();

    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****

        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));
        EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("swc_x"))).Times(1).WillOnce(Return(expect1));
        // Expect call of function GetPHMEcuCfg(...) here.
        // NOTE: It is not possible to do that with GMock because GetPHMEcuCfg is not a class method.
        //       So no EXPECT_CALL statement here!
        // Failure injection: GetPHMEcuCfg(...) return nullptr.

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath() method ****

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon() method ****

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::warning, _)).Times(1);
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from ReportCheckpoint() method ****

        EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfAppl_p, reportCheckpoint(800U)).Times(0);
    }

    // Call SUT SupervisedEntityImpl()
    SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj);
    // Verify that the public interfaces of the SupervisedEntityImpl can be executed successfully, as all
    // internal pointers are properly constructed
    // Call SUT ReportCheckpoint()
    supervisedEntityInstance.ReportCheckpoint(800U);

    // Clean-up test case specific mocks/globals

    delete PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p;
    delete PHMFlatBuffer::s_mockPHMEcuCfg_p;
    delete mockFlatCfgPtr;
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when SW cluster configuration loading
/// is not possible**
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
/// |3         |Verify if public methods of the class are executed |Construction successful (Method calls are |
/// |          |successfully with the created object               |successful and doesn't return error code) |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionSwClusterLoadingFail)
{
    // Test scenario 1: Construction of SupervisedEntityImpl is successful when:
    // 1. SupervisedEntity interface configuration reading is successful
    // 2. Construction of worker objects for connecting to IPC successful

    ara::core::Vector<ara::core::String> swClusters;
    swClusters.push_back("swc_x");
    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swClusters);
    ara::core::Result<std::shared_ptr<void>> expect1 =
        ara::core::Result<std::shared_ptr<void>>::FromError(ara::core::CoreErrc::kInvalidArgument);

    // Set test case specific mocks/globals

    mockFlatCfgPtr = new MockFlatCfg();
    PHMFlatBuffer::s_mockPHMEcuCfg_p = new PHMFlatBuffer::MockPHMEcuCfg();
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = new PHMFlatBuffer::MockPhmSupervisedEntityInterface();

    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****

        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));
        // Failure injection: Loading of SW cluster configuration fail
        EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("swc_x"))).Times(1).WillOnce(Return(expect1));

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath() method ****

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon() method ****

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::warning, _)).Times(1);
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from ReportCheckpoint() method ****

        EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfAppl_p, reportCheckpoint(800U)).Times(0);
    }

    // Call SUT SupervisedEntityImpl()
    SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj);
    // Verify that the public interfaces of the SupervisedEntityImpl can be executed successfully, as all
    // internal pointers are properly constructed
    // Call SUT ReportCheckpoint()
    supervisedEntityInstance.ReportCheckpoint(800U);

    // Clean-up test case specific mocks/globals

    delete PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p;
    delete PHMFlatBuffer::s_mockPHMEcuCfg_p;
    delete mockFlatCfgPtr;
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when multiple SW cluster configuration
/// are available**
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
/// |3         |Verify if public methods of the class are executed |Construction successful (Method calls are |
/// |          |successfully with the created object               |successful and doesn't return error code) |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionMultipleSwClusters)
{
    // Test scenario 1: Construction of SupervisedEntityImpl is successful when:
    // 1. SupervisedEntity interface configuration reading is successful
    // 2. Construction of worker objects for connecting to IPC successful

    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromError(ara::core::CoreErrc::kInvalidArgument);

    // Set test case specific mocks/globals

    mockFlatCfgPtr = new MockFlatCfg();
    PHMFlatBuffer::s_mockPHMEcuCfg_p = new PHMFlatBuffer::MockPHMEcuCfg();
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = new PHMFlatBuffer::MockPhmSupervisedEntityInterface();

    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****

        // Failure injection: Multiple SW cluster configurations available
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath() method ****

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon() method ****

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::warning, _)).Times(1);
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from ReportCheckpoint() method ****

        EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfAppl_p, reportCheckpoint(800U)).Times(0);
    }

    // Call SUT SupervisedEntityImpl()
    SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj);
    // Verify that the public interfaces of the SupervisedEntityImpl can be executed successfully, as all
    // internal pointers are properly constructed
    // Call SUT ReportCheckpoint()
    supervisedEntityInstance.ReportCheckpoint(800U);

    // Clean-up test case specific mocks/globals

    delete PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p;
    delete PHMFlatBuffer::s_mockPHMEcuCfg_p;
    delete mockFlatCfgPtr;
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when no SW cluster configuration
/// is available**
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
/// |3         |Verify if public methods of the class are executed |Construction successful (Method calls are |
/// |          |successfully with the created object               |successful and doesn't return error code) |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionNoSwCluster)
{
    // Test scenario 1: Construction of SupervisedEntityImpl is successful when:
    // 1. SupervisedEntity interface configuration reading is successful
    // 2. Construction of worker objects for connecting to IPC successful

    ara::core::Vector<ara::core::String> swClusters;
    ara::core::Result<ara::core::Vector<ara::core::String>> expect0 =
        ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(swClusters);

    // Set test case specific mocks/globals

    mockFlatCfgPtr = new MockFlatCfg();
    PHMFlatBuffer::s_mockPHMEcuCfg_p = new PHMFlatBuffer::MockPHMEcuCfg();
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = new PHMFlatBuffer::MockPhmSupervisedEntityInterface();

    {
        ::testing::InSequence seq;

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath()->readConfig() method ****

        // Failure injection: No SW cluster configuration available
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).Times(1).WillOnce(Return(expect0));

        // **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon()->getIpcPath() method ****

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from SupervisedEntityImpl()->connectToPhmDaemon() method ****

        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::warning, _)).Times(1);
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from ReportCheckpoint() method ****

        EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfAppl_p, reportCheckpoint(800U)).Times(0);
    }

    // Call SUT SupervisedEntityImpl()
    SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj);
    // Verify that the public interfaces of the SupervisedEntityImpl can be executed successfully, as all
    // internal pointers are properly constructed
    // Call SUT ReportCheckpoint()
    supervisedEntityInstance.ReportCheckpoint(800U);

    // Clean-up test case specific mocks/globals

    delete PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p;
    delete PHMFlatBuffer::s_mockPHMEcuCfg_p;
    delete mockFlatCfgPtr;
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when the pointer to the
/// shared memory held in SharedMemory class is null pointer**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the scenario that the pointer to the shared   |None                                      |
/// |          |memory is nullptr, even after constructing the     |                                          |
/// |          |object of SharedMemory class successfully          |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |None                                      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |3         |Verify if public methods of the class are not      |Construction failed (Method calls are not |
/// |          |executed successfully with the created object      |successful and return error codes)        |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionInvalidSharedMemoryPointer)
{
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

    // Set test case specific mocks/globals

    mockFlatCfgPtr = new MockFlatCfg();
    PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = true;
    // Specify return value of function GetPHMEcuCfg(...)
    PHMFlatBuffer::s_mockValidPhmEcuCfg_p = new PHMFlatBuffer::PHMEcuCfg();
    PHMFlatBuffer::s_mockPHMEcuCfg_p = new PHMFlatBuffer::MockPHMEcuCfg();
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = new PHMFlatBuffer::MockPhmSupervisedEntityInterface();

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

        EXPECT_CALL(*ipc::s_mockSharedMemory_p, connectReadWrite()).Times(1).WillOnce(Return(true));
        // Failure injection: No shared memory
        EXPECT_CALL(*ipc::s_mockSharedMemory_p, getPointer()).Times(1).WillOnce(Return(nullptr));
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::warning, _)).Times(1);
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from ReportCheckpoint() method ****

        EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfAppl_p, reportCheckpoint(800U)).Times(0);
    }

    // Call SUT SupervisedEntityImpl()
    SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj);
    // Verify that the public interfaces of the SupervisedEntityImpl can be executed successfully, as all
    // internal pointers are properly constructed
    // Call SUT ReportCheckpoint()
    supervisedEntityInstance.ReportCheckpoint(800U);

    // Clean-up test case specific mocks/globals

    delete PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p;
    delete PHMFlatBuffer::s_mockPHMEcuCfg_p;
    delete PHMFlatBuffer::s_mockValidPhmEcuCfg_p;
    delete mockFlatCfgPtr;
}

/// @page SupervisedEntityImplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure in construction of SupervisedEntityImpl instance when the connection to the
/// shared memory fails**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |Description                                        |Expected Result                           |
/// +==========+===================================================+==========================================+
/// |1         |Mock the scenario that the connection to the shared|None                                      |
/// |          |memory fails                                       |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |2         |Construct an object of SupervisedEntityImpl class  |None                                      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |3         |Verify if public methods of the class are not      |Construction failed (Method calls are not |
/// |          |executed successfully with the created object      |successful and return error codes)        |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityImpl_UT, VerifyConstructionSharedMemoryConnectionFailure)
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

    // Set test case specific mocks/globals

    mockFlatCfgPtr = new MockFlatCfg();
    PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = true;
    // Specify return value of function GetPHMEcuCfg(...)
    PHMFlatBuffer::s_mockValidPhmEcuCfg_p = new PHMFlatBuffer::PHMEcuCfg();
    PHMFlatBuffer::s_mockPHMEcuCfg_p = new PHMFlatBuffer::MockPHMEcuCfg();
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = new PHMFlatBuffer::MockPhmSupervisedEntityInterface();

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
        EXPECT_CALL(*ipc::s_mockSharedMemory_p, connectReadWrite()).Times(1).WillOnce(Return(false));
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::warning, _)).Times(1);
        EXPECT_CALL(*logging::s_mockISafetyLogger_p, logMessage(logging::ELogType::debug, _)).Times(1);

        //  **** Expectations from ReportCheckpoint() method ****

        EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfAppl_p, reportCheckpoint(800U)).Times(0);
    }

    // Call SUT SupervisedEntityImpl()
    SupervisedEntityImpl supervisedEntityInstance(instanceSpecifierObj);
    // Verify that the public interfaces of the SupervisedEntityImpl can be executed successfully, as all
    // internal pointers are properly constructed
    // Call SUT ReportCheckpoint()
    supervisedEntityInstance.ReportCheckpoint(800U);

    // Clean-up test case specific mocks/globals

    delete PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p;
    delete PHMFlatBuffer::s_mockPHMEcuCfg_p;
    delete PHMFlatBuffer::s_mockValidPhmEcuCfg_p;
    delete mockFlatCfgPtr;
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

    delete ipc::s_mockSharedMemory_p;
    delete logging::s_mockISafetyLogger_p;
    delete ifappl::s_mockSupervisedEntityIfAppl_p;

    // delete factory::mockEcuCfgLoader_p;
    // delete factory::s_mockCheckpointEcuCfg_p;
    // delete exm::s_mockExecutionClientExt_p;

    return retval;
}
