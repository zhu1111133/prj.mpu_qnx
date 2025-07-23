//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/configmanager_UT/configmanager_UT.cpp
/// @brief     Unit test of configmanagerproject.hpp
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>
#define private public
#define protected public
#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#undef protected
#undef private
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "mocks/bosch/vrte/stm/ecucfg/mock_flatcfg.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"
#include "mocks/bosch/vrte/stm/nm/mock_cconfigstorage.h"
#include "stm_flatcfg_generated.h"
#include <array>
#include <gtest/gtest.h>
#include <memory>

using ::testing::_;
using ::testing::DoDefault;
using ::testing::Mock;
using ::testing::Return;

using namespace ara::core;
using namespace flatcfg;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

class CConfigManagerProjectTest : public ::testing::Test
{
public:
    std::shared_ptr<ecucfg::CConfigManagerProject> m_ecucfg_ptr;
    flatbuffers::FlatBufferBuilder                 m_flatBufBuilder;
    std::shared_ptr<std::array<uint8_t, 2048>>     m_flatBuf;
    std::shared_ptr<ecucfg::CNMConfig>             m_configStorage;

    static void SetUpTestCase()
    {
        mockFlatCfgPtr                = new MockFlatCfg();
        stm::ecucfg::mockCNMConfigPtr = new stm::ecucfg::MockCNMConfig();
    }
    static void TearDownTestCase()
    {
        delete mockFlatCfgPtr;
        delete stm::ecucfg::mockCNMConfigPtr;
    }

    void SetUp() override
    {
        EXPECT_CALL(*stm::ecucfg::mockCNMConfigPtr, addNetworkHandleToFunctionGroupStateMapping(_, _))
            .WillRepeatedly(DoDefault());
        EXPECT_CALL(*stm::ecucfg::mockCNMConfigPtr, addNetworkHandleToInstanceIdMapping(_, _))
            .WillRepeatedly(DoDefault());
        m_ecucfg_ptr    = std::make_shared<ecucfg::CConfigManagerProject>();
        m_configStorage = std::make_shared<ecucfg::CNMConfig>();

        // std::shared_ptr<testing::AdminDataStorageTest> adminData =
        // std::make_shared<testing::AdminDataStorageTest>(m_flatBufBuilder, 0, "NetworkConfiguration",
        // "InstanceIdMapping", "NMHandle1", 1);

        // Create simulate STM flatbuffer data
        createFilledFlatBuffer();
    }

    void TearDown() override
    {
        Mock::VerifyAndClearExpectations(mockFlatCfgPtr);
    }

    /**
     * @brief Create simulate Flat Buffer Data instead of reading from Flatcfg binary file
     *
     */
    void createFilledFlatBuffer()
    {
        flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;

        // Create SWCLs
        flatbuffers::Offset<STMFlatBuffer::SubSoftwareCluster> swcl = STMFlatBuffer::CreateSubSoftwareClusterDirect(
            m_flatBufBuilder, "SWCL1", "SWCL1", "", "1.0.0.0", "", "", "", "");

        flatbuffers::Offset<STMFlatBuffer::SubSoftwareCluster> swcl2 = STMFlatBuffer::CreateSubSoftwareClusterDirect(
            m_flatBufBuilder, "SWCL2", "SWCL2", "", "1.0.0.0", "", "", "", "");
        const std::vector<flatbuffers::Offset<STMFlatBuffer::SubSoftwareCluster>> swcls = {swcl, swcl2};

        // Create function group states
        flatbuffers::Offset<STMFlatBuffer::FunctionGroupState> fgState1 =
            STMFlatBuffer::CreateFunctionGroupStateDirect(m_flatBufBuilder, "Off", 0);
        flatbuffers::Offset<STMFlatBuffer::FunctionGroupState> fgState2 =
            STMFlatBuffer::CreateFunctionGroupStateDirect(m_flatBufBuilder, "On", 0);
        flatbuffers::Offset<STMFlatBuffer::FunctionGroupState> fgState3 =
            STMFlatBuffer::CreateFunctionGroupStateDirect(m_flatBufBuilder, nullptr, 0);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroupState>> fgStates = {fgState1, fgState2,
                                                                                              fgState3};

        // Create function group state transactions
        flatbuffers::Offset<STMFlatBuffer::FunctionGroupStateTransition> fgStateTran =
            STMFlatBuffer::CreateFunctionGroupStateTransitionDirect(m_flatBufBuilder, "", "", "");
        const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroupStateTransition>> fgStateTrans = {
            fgStateTran};

        // Create function groups
        flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg1 =
            CreateFunctionGroupDirect(m_flatBufBuilder, "", "MachineFG", "", "", "", "", 1, 0, 0.0, 0, "", "",
                                      "0,Off;1,On", &fgStates, &fgStateTrans);
        flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg2 = CreateFunctionGroupDirect(
            m_flatBufBuilder, "", "DefaulFG", "", "", "", "", 0, 0, 0.0, 0, "", "", "", &fgStates, &fgStateTrans);

        flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg5 = CreateFunctionGroupDirect(
            m_flatBufBuilder, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0, "", "", nullptr, &fgStates, &fgStateTrans);
        flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg3 = CreateFunctionGroupDirect(
            m_flatBufBuilder, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0, "", "", "", nullptr, &fgStateTrans);
        flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg4 = CreateFunctionGroupDirect(
            m_flatBufBuilder, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0, "", "", "", &fgStates, &fgStateTrans);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroup>> fgs = {fg1, fg2, fg3, fg4, fg5};

        // Create diagnostic addresses
        flatbuffers::Offset<STMFlatBuffer::DiagnosticAddressSWCL> diagAddessSWCL =
            STMFlatBuffer::CreateDiagnosticAddressSWCLDirect(m_flatBufBuilder, "", "", "", "");
        const std::vector<flatbuffers::Offset<STMFlatBuffer::DiagnosticAddressSWCL>> diagAddessSWCLs = {diagAddessSWCL};
        const flatbuffers::Offset<STMFlatBuffer::DiagnosticAddress>                  diagAddr =
            STMFlatBuffer::CreateDiagnosticAddressDirect(m_flatBufBuilder, 0, "", &diagAddessSWCLs);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::DiagnosticAddress>> diagAddrs = {diagAddr};

        // Create Admin Data
        flatbuffers::Offset<STMFlatBuffer::AdminDataStorage> adminData1 = STMFlatBuffer::CreateAdminDataStorageDirect(
            m_flatBufBuilder, 0, "NetworkConfiguration", "InstanceIdMapping",
            "Machines/Machine1_EcuA/NM_Inst_EcuA/NM_NetworkHandle_PN1", 1);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::AdminDataStorage>> adminData = {adminData1};

        // Create NMHandle
        flatbuffers::Offset<STMFlatBuffer::NmHandle> nmHandle1 =
            STMFlatBuffer::CreateNmHandleDirect(m_flatBufBuilder, nullptr, "NM_NetworkHandle_PN1", nullptr);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::NmHandle>> nmHandle = {nmHandle1};

        // Create NmInstantiation
        flatbuffers::Offset<STMFlatBuffer::NmInstantiation> nmInstantiation1 =
            STMFlatBuffer::CreateNmInstantiationDirect(m_flatBufBuilder, nullptr, "NM_Instantiation_PN1", &nmHandle,
                                                       &adminData);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::NmInstantiation>> nmInstantiation = {nmInstantiation1};

        // Create Machine
        flatbuffers::Offset<STMFlatBuffer::Machine> machine1 =
            STMFlatBuffer::CreateMachineDirect(m_flatBufBuilder, nullptr, "Machine1", &nmInstantiation);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::Machine>> machines = {machine1};

        // Create FunctionGroupSTateIn
        flatbuffers::Offset<STMFlatBuffer::FunctionGroupSTateIn> fgStateIn1 =
            STMFlatBuffer::CreateFunctionGroupSTateInDirect(m_flatBufBuilder, nullptr, "/FunctionGroups/DefaultFG/On");
        const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroupSTateIn>> fgStateIns = {fgStateIn1};

        // Create NmHandleToFunctionGroupStateMapping
        flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping> nmH_to_fg1 =
            STMFlatBuffer::CreateNmHandleToFunctionGroupStateMappingDirect(m_flatBufBuilder, nullptr, "nmH1_to_fg1",
                                                                           "NM_NetworkHandle_PN1", &fgStateIns);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping>> nmH_to_fgs = {
            nmH_to_fg1};

        // Create AliveSupervision
        flatbuffers::Offset<STMFlatBuffer::AliveSupervision> aliveSupervision1 =
            STMFlatBuffer::CreateAliveSupervisionDirect(m_flatBufBuilder, nullptr, 1234, 5678);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::AliveSupervision>> aliveSupervision = {aliveSupervision1};

        // Create STM Ecucfg
        m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder, "STM", 0, 0, &machines, &nmH_to_fgs,
                                                           nullptr, &fgs, &swcls, &diagAddrs, &aliveSupervision);

        m_flatBufBuilder.Finish(m_stmEcucfg);

        // Copy flatbuffer data to an array
        m_flatBuf = std::make_shared<std::array<uint8_t, 2048>>();
        for (flatbuffers::uoffset_t i = 0; i < m_flatBufBuilder.GetSize(); i++)
        {
            m_flatBuf->at(i) = m_flatBufBuilder.GetBufferPointer()[i];
        }
    }

    /**
     * @brief Create an empty Flat Buffer instead of reading from Flatcfg binary file
     *
     */
    void createEmptyFlatBuffer()
    {
        flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;

        // Create empty STM Ecucfg
        m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder, "STM", 0, 0);

        m_flatBufBuilder.Finish(m_stmEcucfg);

        // Copy flatbuffer data to an array
        m_flatBuf = std::make_shared<std::array<uint8_t, 2048>>();
        for (flatbuffers::uoffset_t i = 0; i < m_flatBufBuilder.GetSize(); i++)
        {
            m_flatBuf->at(i) = m_flatBufBuilder.GetBufferPointer()[i];
        }
    }
};

/// <dt>Description</dt><dd>Check getting the information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Cannot get list of SWCL</dd>
TEST_F(CConfigManagerProjectTest, loadDataFromEcuCfg_CanNotGetListSWCLs)
{
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromError(FlatCfgErrorCode::kInvalidConfigPath)));

    EXPECT_EQ(m_ecucfg_ptr->loadDataFromEcuCfg(), false);
}

/// <dt>Description</dt><dd>Check getting the information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>List of SWCL is empty</dd>
TEST_F(CConfigManagerProjectTest, loadDataFromEcuCfg_ListSWCLIsEmpty)
{
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>())));  // Empty vector

    EXPECT_EQ(m_ecucfg_ptr->loadDataFromEcuCfg(), false);
}

/// <dt>Description</dt><dd>Check getting the information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Load SWClusters from configuration failed</dd>
TEST_F(CConfigManagerProjectTest, loadDataFromEcuCfg_LoadSWCLFailed)
{
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"anotherSWCL"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(_))
        .WillOnce(Return(Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kInvalidSWCLName)));

    EXPECT_EQ(m_ecucfg_ptr->loadDataFromEcuCfg(), false);
}

/// <dt>Description</dt><dd>Check getting the information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Get empty function groups list since not data is loaded</dd>
TEST_F(CConfigManagerProjectTest, getFGDataInfoList)
{
    auto fgInfoList = m_ecucfg_ptr->getFGDataInfoList();
    EXPECT_EQ(fgInfoList.size(), 0U);
}

/// <dt>Description</dt><dd>Check getting the information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Failed in finding function group since not data is loaded</dd>
TEST_F(CConfigManagerProjectTest, getFGDataInfo_not_found)
{
    ecucfg::FunctionGroupInfo fgInfo;
    auto                      found = m_ecucfg_ptr->getFGDataInfo(fgInfo, "fgFGName");
    EXPECT_FALSE(found);
}

/// <dt>Description</dt><dd>Check getting the information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Success in finding function groups since data is loaded</dd>
TEST_F(CConfigManagerProjectTest, getFGDataInfo_found)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));
    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), true);

    ecucfg::FunctionGroupInfo fgInfo;
    auto                      found = m_ecucfg_ptr->getFGDataInfo(fgInfo, "MachineFG");
    EXPECT_TRUE(found);
    EXPECT_TRUE(fgInfo.m_fgName == "MachineFG");
}

/// <dt>Description</dt><dd>Check getting the information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Reload configuration failed due to invalid path to configuration</dd>
TEST_F(CConfigManagerProjectTest, reloadEcuCfg_return_failed)
{
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromError(FlatCfgErrorCode::kInvalidConfigPath)));

    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), false);
}

/// <dt>Description</dt><dd>Check getting the information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Reload configuration return true</dd>
TEST_F(CConfigManagerProjectTest, reloadEcuCfg_return_true)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), true);
}

/// <dt>Description</dt><dd>check getting no info from getFGRecoveryAction because no info loaded</dd>
/// <dt>Expected result</dt><dd>false</dd>
TEST_F(CConfigManagerProjectTest, getFGRecoveryAction_empty_content)
{
    std::string dummy;
    EXPECT_EQ(false, m_ecucfg_ptr->getFGRecoveryAction(dummy, 0U, ""));
}

/// <dt>Description</dt><dd>check getting info from getFGRecoveryAction because info is loaded</dd>
/// <dt>Expected result</dt><dd>false</dd>
TEST_F(CConfigManagerProjectTest, getFGRecoveryAction_content_returned)
{
    // content looks like this
    // std::vector of length N = {{
    //    m_fgName = "MachineFG",
    //    ...
    //    m_fgRecoveryActions = std::map with 2 elements = {
    //    [0] = "Off",
    //    [1] = "On"
    //}, ...

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), true);

    std::string dummy;
    // get "MachineFG" recoveryaction "0"
    EXPECT_EQ(true, m_ecucfg_ptr->getFGRecoveryAction(dummy, 0U, "MachineFG"));
    EXPECT_EQ("Off", dummy);
    // get "MachineFG" recoveryaction "1"
    EXPECT_EQ(true, m_ecucfg_ptr->getFGRecoveryAction(dummy, 1U, "MachineFG"));
    EXPECT_EQ("On", dummy);
    // get "MachineFG" recoveryaction "2" (does not exists)
    EXPECT_EQ(false, m_ecucfg_ptr->getFGRecoveryAction(dummy, 2U, "MachineFG"));
    // get wrong function group name
    EXPECT_EQ(false, m_ecucfg_ptr->getFGRecoveryAction(dummy, 2U, "WrongFG"));
}

/// <dt>Description</dt><dd>Check getting empty information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>CConfigManagerProject constructor without reloadEcuCfg </dd>
TEST_F(CConfigManagerProjectTest, Constructor_no_LoadDataFromEcuCfg)
{
    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();

    auto fgInfoList = configmanagerPtr->getFGDataInfoList();
    EXPECT_EQ(fgInfoList.size(), 0U);
}

/// <dt>Description</dt><dd>Check getting the information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>CConfigManagerProject constructor in case loadDataFromEcuCfg() return true </dd>
TEST_F(CConfigManagerProjectTest, Constructor_loadDataFromEcuCfg_return_true)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));
    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    configmanagerPtr->reloadEcuCfg();

    auto fgInfoList = configmanagerPtr->getFGDataInfoList();
    EXPECT_EQ(fgInfoList.size(), 4U);
}

/// <dt>Description</dt><dd>Check getting the information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>CConfigManagerProject constructor in case loadDataFromEcuCfg() return true </dd>
TEST_F(CConfigManagerProjectTest, Constructor_loadDataFromEcuCfg_return_true_check_config_storage)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));
    EXPECT_CALL(*stm::ecucfg::mockCNMConfigPtr,
                addNetworkHandleToFunctionGroupStateMapping("NM_NetworkHandle_PN1", "DefaultFG;On"))
        .Times(1);
    EXPECT_CALL(*stm::ecucfg::mockCNMConfigPtr, addNetworkHandleToInstanceIdMapping("NM_NetworkHandle_PN1", 1))
        .Times(1);
    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));
    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());
    m_configStorage = m_ecucfg_ptr->getNmConfig();
}
/// <dt>Description</dt><dd>read FlatCfg without function group state transactions</dd>
/// <dt>Expected result</dt><dd>"loadFunctionGroupInfo" does not crash </dd>
TEST_F(CConfigManagerProjectTest, loadFunctionGroupInfo_without_transactions)
{
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg_without_transactions;
    flatbuffers::FlatBufferBuilder                m_flatBufBuilder_without_transitions;

    // Create SWCLs
    flatbuffers::Offset<STMFlatBuffer::SubSoftwareCluster> swcl = STMFlatBuffer::CreateSubSoftwareClusterDirect(
        m_flatBufBuilder_without_transitions, "SWCL1", "SWCL1", "", "1.0.0.0", "", "", "", "");
    const std::vector<flatbuffers::Offset<STMFlatBuffer::SubSoftwareCluster>> swcls = {swcl};

    // Create empty function group states
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroupState>> fgStates = {};

    // Create function group state transactions
    flatbuffers::Offset<STMFlatBuffer::FunctionGroupStateTransition> fgStateTran =
        STMFlatBuffer::CreateFunctionGroupStateTransitionDirect(m_flatBufBuilder_without_transitions, "", "", "");
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroupStateTransition>> fgStateTrans = {fgStateTran};

    // Create function groups
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg1 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, "", nullptr, "", "", "", "", 1, 0, 0.0, 0, "",
                                  "", "", &fgStates, &fgStateTrans);
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg2 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0,
                                  "", "", nullptr, &fgStates, &fgStateTrans);
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg3 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0,
                                  "", "", "", nullptr, &fgStateTrans);
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg4 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, nullptr, "DefaultFG", "", "", "", "", 0, 0, 0.0,
                                  0, "", "", "", &fgStates, &fgStateTrans);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroup>> fgs = {fg1, fg2, fg3, fg4};

    // Create diagnostic addresses
    flatbuffers::Offset<STMFlatBuffer::DiagnosticAddressSWCL> diagAddessSWCL =
        STMFlatBuffer::CreateDiagnosticAddressSWCLDirect(m_flatBufBuilder_without_transitions, "", "", "", "");
    const std::vector<flatbuffers::Offset<STMFlatBuffer::DiagnosticAddressSWCL>> diagAddessSWCLs = {diagAddessSWCL};
    const flatbuffers::Offset<STMFlatBuffer::DiagnosticAddress>                  diagAddr =
        STMFlatBuffer::CreateDiagnosticAddressDirect(m_flatBufBuilder_without_transitions, 0, "", &diagAddessSWCLs);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::DiagnosticAddress>> diagAddrs = {diagAddr};

    // Create Admin Data
    const std::vector<flatbuffers::Offset<STMFlatBuffer::AdminDataStorage>> adminData = {};

    // Create NMHandle
    flatbuffers::Offset<STMFlatBuffer::NmHandle> nmHandle1 = STMFlatBuffer::CreateNmHandleDirect(
        m_flatBufBuilder_without_transitions, nullptr, "NM_NetworkHandle_PN1", nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmHandle>> nmHandle = {nmHandle1};

    // Create NmInstantiation
    flatbuffers::Offset<STMFlatBuffer::NmInstantiation> nmInstantiation1 = STMFlatBuffer::CreateNmInstantiationDirect(
        m_flatBufBuilder_without_transitions, nullptr, "NM_Instantiation_PN1", &nmHandle, &adminData);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmInstantiation>> nmInstantiation = {nmInstantiation1};

    // Create GenericModuleInstantiation
    flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation> stmConfigManagement1 =
        STMFlatBuffer::CreateGenericModuleInstantiationDirect(
            m_flatBufBuilder_without_transitions, nullptr, "STM_Configuration_1", "100", "600", "60", "130", "60", "60",
            "20", "30", "MachineFG;PlatformFG;TestFG", nullptr, nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation>> stmConfigManagement = {
        stmConfigManagement1};

    // Create Machine
    flatbuffers::Offset<STMFlatBuffer::Machine> machine1 = STMFlatBuffer::CreateMachineDirect(
        m_flatBufBuilder_without_transitions, nullptr, "Machine1", &nmInstantiation, &stmConfigManagement);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::Machine>> machines = {machine1};

    // Create FunctionGroupSTateIn
    flatbuffers::Offset<STMFlatBuffer::FunctionGroupSTateIn> fgStateIn1 =
        STMFlatBuffer::CreateFunctionGroupSTateInDirect(m_flatBufBuilder_without_transitions, nullptr, "");
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroupSTateIn>> fgStateIns = {fgStateIn1};

    flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping> nmH_to_fg1 =
        STMFlatBuffer::CreateNmHandleToFunctionGroupStateMappingDirect(m_flatBufBuilder_without_transitions, nullptr,
                                                                       "nmH1_to_fg1", nullptr, &fgStateIns);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping>> nmH_to_fgs = {
        nmH_to_fg1};

    // Create STM Ecucfg
    m_stmEcucfg_without_transactions = STMFlatBuffer::CreateSTMEcuCfgDirect(
        m_flatBufBuilder_without_transitions, "STM", 0, 0, &machines, &nmH_to_fgs, nullptr, &fgs, &swcls, &diagAddrs);

    m_flatBufBuilder_without_transitions.Finish(m_stmEcucfg_without_transactions);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions;
    // Copy flatbuffer data to an array
    m_flatBuf_without_transitions = std::make_shared<std::array<uint8_t, 2048>>();
    for (flatbuffers::uoffset_t i = 0; i < m_flatBufBuilder_without_transitions.GetSize(); i++)
    {
        m_flatBuf_without_transitions->at(i) = m_flatBufBuilder_without_transitions.GetBufferPointer()[i];
    }
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());

    configmanagerPtr->loadFunctionGroupInfo(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));
    configmanagerPtr->loadStmConfiguration(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));

    std::string shutdownPreventionTimeout_1 = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(shutdownPreventionTimeout_1,
                                                            ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME,
                                                            "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(shutdownPreventionTimeout_1, "100");

    std::string afterRunTimer_1 = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(afterRunTimer_1, ecucfg::AFTERRUN_TIMER_PARAMETER_NAME,
                                                            "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(afterRunTimer_1, "600");

    // fgmResponseTimeoutDuration
    std::string fgmResponseTimeoutDuration = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(fgmResponseTimeoutDuration,
                                                            ecucfg::FGM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME,
                                                            "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(fgmResponseTimeoutDuration, "60");

    // cmResponseTimeoutDuration
    std::string cmResponseTimeoutDuration = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(cmResponseTimeoutDuration,
                                                            ecucfg::CM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME,
                                                            "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(cmResponseTimeoutDuration, "130");

    //  ecuresetResponseTimeoutDuration
    std::string ecuresetResponseTimeoutDuration = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(ecuresetResponseTimeoutDuration,
                                                            ecucfg::ECURESET_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME,
                                                            "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(ecuresetResponseTimeoutDuration, "60");

    // prepareshutdownToShutdownTimeoutDuration
    std::string prepareshutdownToShutdownTimeoutDuration = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(
                        prepareshutdownToShutdownTimeoutDuration,
                        ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME, "Machine1",
                        "STM_Configuration_1"));
    EXPECT_EQ(prepareshutdownToShutdownTimeoutDuration, "60");

    //  eventLoopTimeout
    std::string eventLoopTimeout = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(eventLoopTimeout, ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME,
                                                            "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(eventLoopTimeout, "20");

    //  updateRequestBaseResponseTimeout
    std::string updateRequestBaseResponseTimeout = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(updateRequestBaseResponseTimeout,
                                                            ecucfg::UPDATE_REQUEST_BASE_RESPONSE_TIMEOUT_PARAMETER_NAME,
                                                            "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(updateRequestBaseResponseTimeout, "30");

    //  rejectUpdateFGList
    std::string rejectUpdateFGList = "";
    EXPECT_EQ(true,
              configmanagerPtr->getStmConfigParameter(rejectUpdateFGList, ecucfg::REJECT_UPDATE_FG_LIST_PARAMETER_NAME,
                                                      "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(rejectUpdateFGList, "MachineFG;PlatformFG;TestFG");

    // not find shutdownPreventionTimeout_2
    std::string shutdownPreventionTimeout_2 = "";
    EXPECT_EQ(false, configmanagerPtr->getStmConfigParameter(shutdownPreventionTimeout_2, "parameter_not_exist",
                                                             "Machine1", "STM_Configuration_1"));

    EXPECT_EQ(shutdownPreventionTimeout_2, "");

    // Timeout won't be find because different short machine name: FlexibleSafety vs Machine1
    auto timeout = configmanagerPtr->getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME,
                                                 ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE);
    EXPECT_EQ(timeout, std::chrono::seconds(10));
}

TEST_F(CConfigManagerProjectTest, getDuration_valueAvailableAndCorrect_returnValCorrect)
{
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;
    flatbuffers::FlatBufferBuilder                m_flatBufBuilder_without_transitions;
    // Create GenericModuleInstantiation
    flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation> stmConfigManagement1 =
        STMFlatBuffer::CreateGenericModuleInstantiationDirect(
            m_flatBufBuilder_without_transitions, nullptr, ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION.c_str(), "100",
            "600", "60", "130", "60", "60", "20", "30", "MachineFG;PlatformFG", nullptr, nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation>> stmConfigManagement = {
        stmConfigManagement1};

    // Create Machine
    flatbuffers::Offset<STMFlatBuffer::Machine> machine1 =
        STMFlatBuffer::CreateMachineDirect(m_flatBufBuilder_without_transitions, nullptr,
                                           ecucfg::SHORTNAME_MACHINE.c_str(), nullptr, &stmConfigManagement);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::Machine>> machines = {machine1};

    // Create STM Ecucfg
    m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder_without_transitions, "STM", 0, 0, &machines,
                                                       nullptr, nullptr, nullptr, nullptr, nullptr);

    m_flatBufBuilder_without_transitions.Finish(m_stmEcucfg);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions;
    // Copy flatbuffer data to an array
    m_flatBuf_without_transitions = std::make_shared<std::array<uint8_t, 2048>>();
    for (flatbuffers::uoffset_t i = 0; i < m_flatBufBuilder_without_transitions.GetSize(); i++)
    {
        m_flatBuf_without_transitions->at(i) = m_flatBufBuilder_without_transitions.GetBufferPointer()[i];
    }
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());

    configmanagerPtr->loadStmConfiguration(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));
    // Timeout won't be find because different short machine name: FlexibleSafety vs Machine1
    auto timeout = configmanagerPtr->getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME,
                                                 ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE);
    EXPECT_EQ(timeout, std::chrono::seconds(20));
}

// load shall not crash, trying to cover all branches for NmHandleToFunctionGroupStateMapping
TEST_F(CConfigManagerProjectTest, loadFunctionGroupInfo_without_NmHandleToFunctionGroupStateMapping)
{
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg_without_transactions;
    flatbuffers::FlatBufferBuilder                m_flatBufBuilder_without_transitions;

    // Create SWCLs
    flatbuffers::Offset<STMFlatBuffer::SubSoftwareCluster> swcl = STMFlatBuffer::CreateSubSoftwareClusterDirect(
        m_flatBufBuilder_without_transitions, "SWCL1", "SWCL1", "", "1.0.0.0", "", "", "", "");
    const std::vector<flatbuffers::Offset<STMFlatBuffer::SubSoftwareCluster>> swcls = {swcl};

    // Create empty function group states
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroupState>> fgStates = {};

    // Create function group state transactions
    flatbuffers::Offset<STMFlatBuffer::FunctionGroupStateTransition> fgStateTran =
        STMFlatBuffer::CreateFunctionGroupStateTransitionDirect(m_flatBufBuilder_without_transitions, "", "", "");
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroupStateTransition>> fgStateTrans = {fgStateTran};

    // Create function groups
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg1 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, "", "MachineFG", "", "", "", "", 1, 0, 0.0, 0,
                                  "", "", "", &fgStates, &fgStateTrans);
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg2 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0,
                                  "", "", "", &fgStates, &fgStateTrans);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroup>> fgs = {fg1, fg2};

    // Create diagnostic addresses
    flatbuffers::Offset<STMFlatBuffer::DiagnosticAddressSWCL> diagAddessSWCL =
        STMFlatBuffer::CreateDiagnosticAddressSWCLDirect(m_flatBufBuilder_without_transitions, "", "", "", "");
    const std::vector<flatbuffers::Offset<STMFlatBuffer::DiagnosticAddressSWCL>> diagAddessSWCLs = {diagAddessSWCL};
    const flatbuffers::Offset<STMFlatBuffer::DiagnosticAddress>                  diagAddr =
        STMFlatBuffer::CreateDiagnosticAddressDirect(m_flatBufBuilder_without_transitions, 0, "", &diagAddessSWCLs);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::DiagnosticAddress>> diagAddrs = {diagAddr};

    // Create Admin Data
    const std::vector<flatbuffers::Offset<STMFlatBuffer::AdminDataStorage>> adminData = {};

    // Create NMHandle
    flatbuffers::Offset<STMFlatBuffer::NmHandle> nmHandle1 = STMFlatBuffer::CreateNmHandleDirect(
        m_flatBufBuilder_without_transitions, nullptr, "NM_NetworkHandle_PN1", nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmHandle>> nmHandle = {nmHandle1};

    // Create NmInstantiation
    flatbuffers::Offset<STMFlatBuffer::NmInstantiation> nmInstantiation1 = STMFlatBuffer::CreateNmInstantiationDirect(
        m_flatBufBuilder_without_transitions, nullptr, "NM_Instantiation_PN1", &nmHandle, &adminData);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmInstantiation>> nmInstantiation = {nmInstantiation1};

    // Create GenericModuleInstantiation
    flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation> stmConfigManagement1 =
        STMFlatBuffer::CreateGenericModuleInstantiationDirect(m_flatBufBuilder_without_transitions, nullptr,
                                                              "STM_Configuration_1", "100", "600", "60", "130", "60",
                                                              "60", "10", "20", "MachineFG;TestFG");
    flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation> stmConfigManagement2 =
        STMFlatBuffer::CreateGenericModuleInstantiationDirect(m_flatBufBuilder_without_transitions, nullptr, nullptr,
                                                              "100", "600", "60", "130", "60", "60", "10", "20",
                                                              "MachineFG;TestFG");
    const std::vector<flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation>> stmConfigManagement = {
        stmConfigManagement1, stmConfigManagement2};

    // Create Machine
    flatbuffers::Offset<STMFlatBuffer::Machine> machine1 = STMFlatBuffer::CreateMachineDirect(
        m_flatBufBuilder_without_transitions, nullptr, "Machine1", &nmInstantiation, &stmConfigManagement);
    flatbuffers::Offset<STMFlatBuffer::Machine> machine2 = STMFlatBuffer::CreateMachineDirect(
        m_flatBufBuilder_without_transitions, nullptr, nullptr, &nmInstantiation, &stmConfigManagement);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::Machine>> machines = {machine1, machine2};

    // Create FunctionGroupSTateIn without Function group
    flatbuffers::Offset<STMFlatBuffer::FunctionGroupSTateIn> fgStateIn1 =
        STMFlatBuffer::CreateFunctionGroupSTateInDirect(m_flatBufBuilder_without_transitions, nullptr, "");
    // Create FunctionGroupSTateIn without target mode declaration
    flatbuffers::Offset<STMFlatBuffer::FunctionGroupSTateIn> fgStateIn2 =
        STMFlatBuffer::CreateFunctionGroupSTateInDirect(m_flatBufBuilder_without_transitions, nullptr, nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroupSTateIn>> fgStateIns = {fgStateIn1, fgStateIn2};

    // Create NmHandleToFunctionGroupStateMapping without NMHandle
    flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping> nmH_to_fg1 =
        STMFlatBuffer::CreateNmHandleToFunctionGroupStateMappingDirect(m_flatBufBuilder_without_transitions, nullptr,
                                                                       "nmH1_to_fg1", nullptr, &fgStateIns);
    flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping> nmH_to_fg2 =
        STMFlatBuffer::CreateNmHandleToFunctionGroupStateMappingDirect(
            m_flatBufBuilder_without_transitions, nullptr, "nmH1_to_fg2", "NM_NetworkHandle_PN1", &fgStateIns);
    // Create NmHandleToFunctionGroupStateMapping
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping>> nmH_to_fgs = {
        nmH_to_fg1, nmH_to_fg2};

    // Create STM Ecucfg
    m_stmEcucfg_without_transactions = STMFlatBuffer::CreateSTMEcuCfgDirect(
        m_flatBufBuilder_without_transitions, "STM", 0, 0, &machines, &nmH_to_fgs, nullptr, &fgs, &swcls, &diagAddrs);

    m_flatBufBuilder_without_transitions.Finish(m_stmEcucfg_without_transactions);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions;

    // Copy flatbuffer data to an array
    m_flatBuf_without_transitions = std::make_shared<std::array<uint8_t, 2048>>();
    for (flatbuffers::uoffset_t i = 0; i < m_flatBufBuilder_without_transitions.GetSize(); i++)
    {
        m_flatBuf_without_transitions->at(i) = m_flatBufBuilder_without_transitions.GetBufferPointer()[i];
    }
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());

    configmanagerPtr->loadFunctionGroupInfo(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));
}

// load shall not crash, try to cover all branches for AdminData
TEST_F(CConfigManagerProjectTest, loadFunctionGroupInfo_without_AdminData)
{

    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg_without_transactions;
    flatbuffers::FlatBufferBuilder                m_flatBufBuilder_without_transitions;

    // Create SWCLs
    flatbuffers::Offset<STMFlatBuffer::SubSoftwareCluster> swcl = STMFlatBuffer::CreateSubSoftwareClusterDirect(
        m_flatBufBuilder_without_transitions, "SWCL1", "SWCL1", "", "1.0.0.0", "", "", "", "");
    const std::vector<flatbuffers::Offset<STMFlatBuffer::SubSoftwareCluster>> swcls = {swcl};

    // Create empty function group states
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroupState>> fgStates = {};

    // Create function group state transactions
    flatbuffers::Offset<STMFlatBuffer::FunctionGroupStateTransition> fgStateTran =
        STMFlatBuffer::CreateFunctionGroupStateTransitionDirect(m_flatBufBuilder_without_transitions, "", "", "");
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroupStateTransition>> fgStateTrans = {fgStateTran};

    // Create function groups
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg1 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, "", "MachineFG", "", "", "", "", 1, 0, 0.0, 0,
                                  "", "", "", &fgStates, &fgStateTrans);
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg2 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0,
                                  "", "", "", &fgStates, &fgStateTrans);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroup>> fgs = {fg1, fg2};

    // Create diagnostic addresses
    flatbuffers::Offset<STMFlatBuffer::DiagnosticAddressSWCL> diagAddessSWCL =
        STMFlatBuffer::CreateDiagnosticAddressSWCLDirect(m_flatBufBuilder_without_transitions, "", "", "", "");
    const std::vector<flatbuffers::Offset<STMFlatBuffer::DiagnosticAddressSWCL>> diagAddessSWCLs = {diagAddessSWCL};
    const flatbuffers::Offset<STMFlatBuffer::DiagnosticAddress>                  diagAddr =
        STMFlatBuffer::CreateDiagnosticAddressDirect(m_flatBufBuilder_without_transitions, 0, "", &diagAddessSWCLs);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::DiagnosticAddress>> diagAddrs = {diagAddr};

    // Create Admin Data
    flatbuffers::Offset<STMFlatBuffer::AdminDataStorage> adminData1 = STMFlatBuffer::CreateAdminDataStorageDirect(
        m_flatBufBuilder_without_transitions, 0, "NetworkConfiguration", "InstanceIdMapping", nullptr, 1);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::AdminDataStorage>> adminData       = {adminData1};
    const std::vector<flatbuffers::Offset<STMFlatBuffer::AdminDataStorage>> adminData_empty = {};
    // Create NMHandle
    flatbuffers::Offset<STMFlatBuffer::NmHandle> nmHandle1 = STMFlatBuffer::CreateNmHandleDirect(
        m_flatBufBuilder_without_transitions, nullptr, "NM_NetworkHandle_PN1", nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmHandle>> nmHandle = {nmHandle1};

    // Create NmInstantiation
    flatbuffers::Offset<STMFlatBuffer::NmInstantiation> nmInstantiation1 = STMFlatBuffer::CreateNmInstantiationDirect(
        m_flatBufBuilder_without_transitions, nullptr, "NM_Instantiation_PN1", &nmHandle, &adminData);
    flatbuffers::Offset<STMFlatBuffer::NmInstantiation> nmInstantiation2 = STMFlatBuffer::CreateNmInstantiationDirect(
        m_flatBufBuilder_without_transitions, nullptr, "NM_Instantiation_PN1", &nmHandle, nullptr);
    flatbuffers::Offset<STMFlatBuffer::NmInstantiation> nmInstantiation3 = STMFlatBuffer::CreateNmInstantiationDirect(
        m_flatBufBuilder_without_transitions, nullptr, "NM_Instantiation_PN1", &nmHandle, &adminData_empty);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmInstantiation>> nmInstantiation = {
        nmInstantiation1, nmInstantiation2, nmInstantiation3};

    // Create Machine
    flatbuffers::Offset<STMFlatBuffer::Machine> machine1 =
        STMFlatBuffer::CreateMachineDirect(m_flatBufBuilder_without_transitions, nullptr, "Machine1", &nmInstantiation);
    flatbuffers::Offset<STMFlatBuffer::Machine> machine2 =
        STMFlatBuffer::CreateMachineDirect(m_flatBufBuilder_without_transitions, nullptr, "Machine1", nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::Machine>> machines = {machine1, machine2};

    // Create FunctionGroupSTateIn without Function group
    flatbuffers::Offset<STMFlatBuffer::FunctionGroupSTateIn> fgStateIn1 =
        STMFlatBuffer::CreateFunctionGroupSTateInDirect(m_flatBufBuilder_without_transitions, nullptr, "");
    // Create FunctionGroupSTateIn without target mode declaration
    flatbuffers::Offset<STMFlatBuffer::FunctionGroupSTateIn> fgStateIn2 =
        STMFlatBuffer::CreateFunctionGroupSTateInDirect(m_flatBufBuilder_without_transitions, nullptr, nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroupSTateIn>> fgStateIns = {fgStateIn1, fgStateIn2};

    // Create NmHandleToFunctionGroupStateMapping without NMHandle
    flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping> nmH_to_fg1 =
        STMFlatBuffer::CreateNmHandleToFunctionGroupStateMappingDirect(m_flatBufBuilder_without_transitions, nullptr,
                                                                       "nmH1_to_fg1", nullptr, &fgStateIns);
    flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping> nmH_to_fg2 =
        STMFlatBuffer::CreateNmHandleToFunctionGroupStateMappingDirect(
            m_flatBufBuilder_without_transitions, nullptr, "nmH1_to_fg2", "NM_NetworkHandle_PN1", &fgStateIns);
    // Create NmHandleToFunctionGroupStateMapping
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping>> nmH_to_fgs = {
        nmH_to_fg1, nmH_to_fg2};

    // Create STM Ecucfg
    m_stmEcucfg_without_transactions = STMFlatBuffer::CreateSTMEcuCfgDirect(
        m_flatBufBuilder_without_transitions, "STM", 0, 0, &machines, &nmH_to_fgs, nullptr, &fgs, &swcls, &diagAddrs);

    m_flatBufBuilder_without_transitions.Finish(m_stmEcucfg_without_transactions);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions;

    // Copy flatbuffer data to an array
    m_flatBuf_without_transitions = std::make_shared<std::array<uint8_t, 2048>>();
    for (flatbuffers::uoffset_t i = 0; i < m_flatBufBuilder_without_transitions.GetSize(); i++)
    {
        m_flatBuf_without_transitions->at(i) = m_flatBufBuilder_without_transitions.GetBufferPointer()[i];
    }
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());

    configmanagerPtr->loadFunctionGroupInfo(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));
}

// load shall not crash, trying to cover load function group info with all configuration is null
TEST_F(CConfigManagerProjectTest, loadFunctionGroupInfo_with_all_null_config)
{
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;
    flatbuffers::FlatBufferBuilder                m_flatBufBuilder;

    // Create STM Ecucfg
    m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder, "STM", 0, 0, nullptr, nullptr, nullptr,
                                                       nullptr, nullptr, nullptr);

    m_flatBufBuilder.Finish(m_stmEcucfg);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf;

    // Copy flatbuffer data to an array
    m_flatBuf = std::make_shared<std::array<uint8_t, 2048>>();
    for (flatbuffers::uoffset_t i = 0; i < m_flatBufBuilder.GetSize(); i++)
    {
        m_flatBuf->at(i) = m_flatBufBuilder.GetBufferPointer()[i];
    }
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());

    configmanagerPtr->loadFunctionGroupInfo(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));
}

// load shall not crash, trying to cover load configuration with null
TEST_F(CConfigManagerProjectTest, loadConfig_with_null_config)
{
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;
    flatbuffers::FlatBufferBuilder                m_flatBufBuilder;

    // Create STM Ecucfg
    m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder, "STM", 0, 0, nullptr, nullptr, nullptr,
                                                       nullptr, nullptr, nullptr);

    m_flatBufBuilder.Finish(m_stmEcucfg);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf;

    // Copy flatbuffer data to an array
    m_flatBuf = std::make_shared<std::array<uint8_t, 2048>>();
    for (flatbuffers::uoffset_t i = 0; i < m_flatBufBuilder.GetSize(); i++)
    {
        m_flatBuf->at(i) = m_flatBufBuilder.GetBufferPointer()[i];
    }
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());

    configmanagerPtr->loadFunctionGroupInfo(nullptr);
    configmanagerPtr->loadStmConfiguration(nullptr);
}

TEST_F(CConfigManagerProjectTest, reloadEcuCfg__AliveReferencCylceConfigFound_useConfigValue1234__return_true)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), true);

    EXPECT_EQ(m_ecucfg_ptr->getAliveReferenceCycle(), std::chrono::milliseconds(1234));
}

TEST_F(CConfigManagerProjectTest, reloadEcuCfg__noAliveReferencCylceConfigFound_useDefaultValue500__return_true)
{
    createEmptyFlatBuffer();

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), true);

    EXPECT_EQ(m_ecucfg_ptr->getAliveReferenceCycle(), std::chrono::milliseconds(500));
}

TEST_F(CConfigManagerProjectTest, loadStmConfiguration_with_stmConfigManagement)
{
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg_without_transactions;
    flatbuffers::FlatBufferBuilder                m_flatBufBuilder_without_transitions;

    // Create GenericModuleInstantiation
    flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation> stmConfigManagement1 =
        STMFlatBuffer::CreateGenericModuleInstantiationDirect(m_flatBufBuilder_without_transitions, nullptr, nullptr,
                                                              nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);

    flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation> stmConfigManagement2 =
        STMFlatBuffer::CreateGenericModuleInstantiationDirect(m_flatBufBuilder_without_transitions, nullptr,
                                                              "STM_Configuration_2", nullptr, nullptr, nullptr, nullptr,
                                                              nullptr, nullptr);

    const std::vector<flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation>> stmConfigManagement = {
        stmConfigManagement1, stmConfigManagement2};

    // Create Machine
    flatbuffers::Offset<STMFlatBuffer::Machine> machine1 = STMFlatBuffer::CreateMachineDirect(
        m_flatBufBuilder_without_transitions, nullptr, "Machine1", nullptr, &stmConfigManagement);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::Machine>> machines = {machine1};

    // Create STM Ecucfg
    m_stmEcucfg_without_transactions = STMFlatBuffer::CreateSTMEcuCfgDirect(
        m_flatBufBuilder_without_transitions, "STM", 0, 0, &machines, nullptr, nullptr, nullptr, nullptr, nullptr);

    m_flatBufBuilder_without_transitions.Finish(m_stmEcucfg_without_transactions);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions;
    // ok
    // Copy flatbuffer data to an array
    m_flatBuf_without_transitions = std::make_shared<std::array<uint8_t, 2048>>();
    for (flatbuffers::uoffset_t i = 0; i < m_flatBufBuilder_without_transitions.GetSize(); i++)
    {
        m_flatBuf_without_transitions->at(i) = m_flatBufBuilder_without_transitions.GetBufferPointer()[i];
    }
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());
    configmanagerPtr->loadStmConfiguration(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));

    std::string shutdownPreventionTimeout_1 = "";
    EXPECT_EQ(false, configmanagerPtr->getStmConfigParameter(shutdownPreventionTimeout_1,
                                                             ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME,
                                                             "Machine1", "STM_Configuration_2"));
}

TEST_F(CConfigManagerProjectTest, loadInfo_with_null)
{
    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions =
        std::make_shared<std::array<uint8_t, 2048>>();
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);
    bosch::vrte::stm::testing::CCaptureTraces traces;

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());
    configmanagerPtr->loadFGListInfo(nullptr);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Config is null."));

    configmanagerPtr->loadNmHanlderToFGInfo(nullptr);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Config is null."));

    configmanagerPtr->loadMachineInfo(nullptr);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Config is null."));
}

TEST_F(CConfigManagerProjectTest, loadNmHanlderToFGInfo_with_networkHandlePath_fgSet_null)
{
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;
    bosch::vrte::stm::testing::CCaptureTraces     traces;

    // Create NmHandleToFunctionGroupStateMapping
    flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping> nmH_to_fg1 =
        STMFlatBuffer::CreateNmHandleToFunctionGroupStateMappingDirect(m_flatBufBuilder, nullptr, "nmH1_to_fg1",
                                                                       "NM_NetworkHandle_PN1", nullptr);
    flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping> nmH_to_fg2 =
        STMFlatBuffer::CreateNmHandleToFunctionGroupStateMappingDirect(m_flatBufBuilder, nullptr, "nmH1_to_fg2",
                                                                       nullptr, nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmHandleToFunctionGroupStateMapping>> nmH_to_fgs = {
        nmH_to_fg1, nmH_to_fg2};

    // Create STM Ecucfg
    m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder, "STM", 0, 0, nullptr, &nmH_to_fgs, nullptr,
                                                       nullptr, nullptr, nullptr, nullptr);

    m_flatBufBuilder.Finish(m_stmEcucfg);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf;

    // Copy flatbuffer data to an array
    m_flatBuf = std::make_shared<std::array<uint8_t, 2048>>();
    for (flatbuffers::uoffset_t i = 0; i < m_flatBufBuilder.GetSize(); i++)
    {
        m_flatBuf->at(i) = m_flatBufBuilder.GetBufferPointer()[i];
    }
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());
    configmanagerPtr->loadNmHanlderToFGInfo(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "networkHandlePath of function group mapping is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "fgSet of function group mapping is null."));
}

TEST_F(CConfigManagerProjectTest, reloadEcuCfg__expectedAliveIndicationsConfigFound_useConfigValue5678__return_true)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), true);

    EXPECT_EQ(m_ecucfg_ptr->getExpectedAliveIndications(), 5678);
}

TEST_F(CConfigManagerProjectTest, reloadEcuCfg__noExpectedAliveIndicationsConfigFound_useDefaultValue2__return_true)
{
    createEmptyFlatBuffer();

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), true);

    EXPECT_EQ(m_ecucfg_ptr->getExpectedAliveIndications(), 2);
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
