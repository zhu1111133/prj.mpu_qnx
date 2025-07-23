//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/configmanagerprj_UT/configmanagerprj_UT.cpp
/// @brief     Unit test of configmanagerproject.hpp
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>
#define private public
#define protected public
#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#undef protected
#undef private
#include "ara/core/mock_abort.hpp"
#include "bosch/vrte/stm/ecucfg/mock_flatcfg.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/ecucfg/mock_nmconfig.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_tracing.hpp"
#include "stm_flatcfg_generated.h"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#include <array>
#include <gtest/gtest.h>
#include <memory>
#include <setjmp.h>

bosch::vrte::stm::ecucfg::CConfigManager::CConfigManager() {}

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

class CConfigManagerProjectTest : public StateManagementTest
{
public:
    std::shared_ptr<ecucfg::CConfigManagerProject> m_ecucfg_ptr;
    flatbuffers::FlatBufferBuilder                 m_flatBufBuilder;
    std::shared_ptr<std::array<uint8_t, 2100>>     m_flatBuf;

    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(::testing::AnyNumber());
        EXPECT_CALL(*g_mockCLogger, Init(_, _)).Times(::testing::AnyNumber());

        m_ecucfg_ptr = std::make_shared<ecucfg::CConfigManagerProject>();
        createFilledFlatBuffer();
    }

    void TearDown() override
    {
        Mock::VerifyAndClearExpectations(mockFlatCfgPtr);
        StateManagementTest::TearDown();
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
        flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg1 = CreateFunctionGroupDirect(
            m_flatBufBuilder, "", "MachineFG", "", "", "", "", 1, 0, 0.0, 0, "", "", &fgStates, &fgStateTrans);
        flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg2 = CreateFunctionGroupDirect(
            m_flatBufBuilder, "", "DefaulFG", "", "", "", "", 0, 0, 0.0, 0, "", "", &fgStates, &fgStateTrans);

        flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg5 = CreateFunctionGroupDirect(
            m_flatBufBuilder, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0, "", "", &fgStates, &fgStateTrans);
        flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg3 = CreateFunctionGroupDirect(
            m_flatBufBuilder, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0, "", "", nullptr, &fgStateTrans);
        flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg4 = CreateFunctionGroupDirect(
            m_flatBufBuilder, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0, "", "", &fgStates, &fgStateTrans);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroup>> fgs = {fg1, fg2, fg3, fg4, fg5};

        // Create diagnostic addresses
        flatbuffers::Offset<STMFlatBuffer::DiagnosticAddressSWCL> diagAddessSWCL =
            STMFlatBuffer::CreateDiagnosticAddressSWCLDirect(m_flatBufBuilder, "", "", "", "");
        const std::vector<flatbuffers::Offset<STMFlatBuffer::DiagnosticAddressSWCL>> diagAddessSWCLs = {diagAddessSWCL};
        const flatbuffers::Offset<STMFlatBuffer::DiagnosticAddress>                  diagAddr =
            STMFlatBuffer::CreateDiagnosticAddressDirect(m_flatBufBuilder, 0, "", &diagAddessSWCLs);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::DiagnosticAddress>> diagAddrs = {diagAddr};

        // Create Admin Data
        flatbuffers::Offset<STMFlatBuffer::NmInstantiationMapping> nmMappingElement =
            STMFlatBuffer::CreateNmInstantiationMapping(m_flatBufBuilder, 0, 0, 0, 0, 0);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::NmInstantiationMapping>> nmMappingElements = {
            nmMappingElement};
        flatbuffers::Offset<STMFlatBuffer::AdminDataStorage> adminData1 = STMFlatBuffer::CreateAdminDataStorageDirect(
            m_flatBufBuilder, 0, "NetworkConfiguration", &nmMappingElements);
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

        // Create AliveSupervision
        flatbuffers::Offset<STMFlatBuffer::AliveSupervision> aliveSupervision1 =
            STMFlatBuffer::CreateAliveSupervisionDirect(m_flatBufBuilder, nullptr, 1234, 5678);
        const std::vector<flatbuffers::Offset<STMFlatBuffer::AliveSupervision>> aliveSupervision = {aliveSupervision1};

        // Create ProvidedSomeipServiceInstance
        flatbuffers::Offset<STMFlatBuffer::ProvidedSomeipServiceInstance> prrovidedSSI1 =
            STMFlatBuffer::CreateProvidedSomeipServiceInstanceDirect(
                m_flatBufBuilder, nullptr, "SMS_PSSI1", 10001,
                "/RB/VRTE/StateMachineServiceProvidedPort/STM_StateMachineService/PP_StateMachineService");
        const std::vector<flatbuffers::Offset<STMFlatBuffer::ProvidedSomeipServiceInstance>> providedSSI = {
            prrovidedSSI1};

        // Create DltLogSink
        flatbuffers::Offset<STMFlatBuffer::DltLogSink> dltLogSink = STMFlatBuffer::CreateDltLogSinkDirect(
            m_flatBufBuilder, nullptr, "rb-stm-dltLogSinkTest", static_cast<int>(CLogger::LogLevel::Info));
        const std::vector<flatbuffers::Offset<STMFlatBuffer::DltLogSink>> dltLogSinkVector = {dltLogSink};

        // Create STM Ecucfg
        m_stmEcucfg =
            STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder, "STM", 0, 0, &machines, nullptr, &fgs, &swcls,
                                                 &diagAddrs, &aliveSupervision, &providedSSI, &dltLogSinkVector);

        m_flatBufBuilder.Finish(m_stmEcucfg);

        // Copy flatbuffer data to an array
        m_flatBuf = std::make_shared<std::array<uint8_t, 2100>>();
        for (flatbuffers::uoffset_t i = 0; i < std::min(m_flatBufBuilder.GetSize(), 2100U); i++)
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
        m_flatBuf = std::make_shared<std::array<uint8_t, 2100>>();
        for (flatbuffers::uoffset_t i = 0; i < m_flatBufBuilder.GetSize(); i++)
        {
            m_flatBuf->at(i) = m_flatBufBuilder.GetBufferPointer()[i];
        }
    }
};

/// <dt>Description</dt><dd>Check getting the FlatBuffer from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Cannot get list of SWCL due to invalid config path</dd>
TEST_F(CConfigManagerProjectTest, loadStmFlatBuffer_CanNotGetListSWCLs)
{
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromError(FlatCfgErrorCode::kInvalidConfigPath)));

    std::vector<std::shared_ptr<void>> swClBufferList;
    EXPECT_FALSE(m_ecucfg_ptr->loadStmFlatBuffer(swClBufferList));
}

/// <dt>Description</dt><dd>Check getting the FlatBuffer from FlatCfg</dd>
/// <dt>Expected result</dt><dd>List of SWCL is empty</dd>
TEST_F(CConfigManagerProjectTest, loadStmFlatBuffer_ListSWCLIsEmpty)
{
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(
            Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>())));  // Empty vector

    std::vector<std::shared_ptr<void>> swClBufferList;
    EXPECT_FALSE(m_ecucfg_ptr->loadStmFlatBuffer(swClBufferList));
}

/// <dt>Description</dt><dd>Check getting the FlatBuffer from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Load SWClusters from configuration failed because of wrong name of SWCL</dd>
TEST_F(CConfigManagerProjectTest, loadStmFlatBuffer_LoadSWCLFailed)
{
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"anotherSWCL"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(_))
        .WillOnce(Return(Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kInvalidSWCLName)));

    std::vector<std::shared_ptr<void>> swClBufferList;
    EXPECT_FALSE(m_ecucfg_ptr->loadStmFlatBuffer(swClBufferList));
}

/// <dt>Description</dt><dd>Check getting the FlatBuffer from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Load SWClusters from configuration successfully</dd>
TEST_F(CConfigManagerProjectTest, loadStmFlatBuffer_Successfully)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    std::vector<std::shared_ptr<void>> swClBufferList;
    EXPECT_TRUE(m_ecucfg_ptr->loadStmFlatBuffer(swClBufferList));
}

/// <dt>Description</dt><dd>Check getting the information of Log Level from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Get LogLevel successfully</dd>
TEST_F(CConfigManagerProjectTest, getStmLogLevel_GetSuccessfully)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    CLogger::LogLevel logLevel;
    EXPECT_TRUE(m_ecucfg_ptr->getStmLogLevel(logLevel));
    EXPECT_EQ(logLevel, CLogger::LogLevel::Info);
}

TEST_F(CConfigManagerProjectTest, getStmLogLevel_loadStmFlatBufferFailed)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{})));

    CLogger::LogLevel logLevel;
    EXPECT_FALSE(m_ecucfg_ptr->getStmLogLevel(logLevel));
}

/// <dt>Description</dt><dd>Check getting the information of Log Level from FlatCfg</dd>
/// <dt>Expected result</dt><dd>DltLogSink empty</dd>
TEST_F(CConfigManagerProjectTest, getStmLogLevel_DltLogSinkEmpty)
{
    createEmptyFlatBuffer();
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>({"SWCL1"}))));
    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    CLogger::LogLevel logLevel;
    EXPECT_FALSE(m_ecucfg_ptr->getStmLogLevel(logLevel));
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

TEST_F(CConfigManagerProjectTest, getFGDataInfo_wrongelementFound)
{
    ecucfg::FunctionGroupInfo fgInfo;
    m_ecucfg_ptr->m_fgDataInfoList.push_back(fgInfo);
    auto found = m_ecucfg_ptr->getFGDataInfo(fgInfo, "fgFGName");
    EXPECT_FALSE(found);
}

/// <dt>Description</dt><dd>Check getting the information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Success in finding function groups since data is loaded</dd>
TEST_F(CConfigManagerProjectTest, getFGDataInfo_found)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));
    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), true);

    ecucfg::FunctionGroupInfo fgInfo;
    auto                      found = m_ecucfg_ptr->getFGDataInfo(fgInfo, "MachineFG");
    EXPECT_TRUE(found);
    EXPECT_TRUE(fgInfo.m_fgName == "MachineFG");
}

TEST_F(CConfigManagerProjectTest, getFGDataInfo_found_malformed_NetworkHandle)
{
    // create malformed NetworkHandle
    createFilledFlatBuffer();
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));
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
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromError(FlatCfgErrorCode::kInvalidConfigPath)));

    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), false);
}

/// <dt>Description</dt><dd>Check getting the information of Function Groups from FlatCfg</dd>
/// <dt>Expected result</dt><dd>Reload configuration return true</dd>
TEST_F(CConfigManagerProjectTest, reloadEcuCfg_return_true)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), true);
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
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));
    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    configmanagerPtr->reloadEcuCfg();

    auto fgInfoList = configmanagerPtr->getFGDataInfoList();
    EXPECT_EQ(fgInfoList.size(), 5U);
}

/// this test is disabled, but it is a proof that a malformed config crashes at
/// different locations.
/// this test also does not work on QNX
TEST_F(CConfigManagerProjectTest, DISABLED_Constructor_loadDataFromEcuCfg_malformed)
{
    static sigjmp_buf env;
    static bool       flagSigSegFaultOccurred = false;

    struct sigaction sa;
    sa.sa_sigaction = [](int, siginfo_t* si, void*)
    {
        printf("Got SIGSEGV at address: 0x%lx\n", (long)si->si_addr);
        flagSigSegFaultOccurred = true;
        siglongjmp(env, 1);
    };
    sigemptyset(&(sa.sa_mask));
    sigaddset(&(sa.sa_mask), SIGSEGV);
    static uint32_t* raw_ptr = reinterpret_cast<uint32_t*>(m_flatBuf.get());
    for (auto i = 64U; i < 2048U / sizeof(uint32_t); ++i)
    {
        uint32_t old_value = raw_ptr[i];
        sigaction(SIGSEGV, &sa, NULL);
        if (!sigsetjmp(env, 1))
        {
            raw_ptr[i] = 0xffffffffU;
            ara::core::Result<std::shared_ptr<void>> result_ptr =
                ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);
            EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
                .WillOnce(
                    Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

            EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));
            auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
            configmanagerPtr->reloadEcuCfg();
        }
        raw_ptr[i] = old_value;
    }
    signal(SIGSEGV, SIG_DFL);
    EXPECT_TRUE(flagSigSegFaultOccurred);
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
                                  "", &fgStates, &fgStateTrans);
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg2 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0,
                                  "", "", &fgStates, &fgStateTrans);
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg3 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0,
                                  "", "", nullptr, &fgStateTrans);
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg4 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0,
                                  nullptr, "", &fgStates, &fgStateTrans);
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg5 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, nullptr, "DefaultFG", "", "", "", "", 0, 0, 0.0,
                                  0, "", "", &fgStates, &fgStateTrans);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroup>> fgs = {fg1, fg2, fg3, fg4, fg5};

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
            "20", "MachineFG;PlatformFG;TestFG", "30", "30", "100", nullptr, nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation>> stmConfigManagement = {
        stmConfigManagement1};

    // Create Machine
    flatbuffers::Offset<STMFlatBuffer::Machine> machine1 = STMFlatBuffer::CreateMachineDirect(
        m_flatBufBuilder_without_transitions, nullptr, "Machine1", &nmInstantiation, &stmConfigManagement);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::Machine>> machines = {machine1};

    // Create STM Ecucfg
    m_stmEcucfg_without_transactions = STMFlatBuffer::CreateSTMEcuCfgDirect(
        m_flatBufBuilder_without_transitions, "STM", 0, 0, &machines, nullptr, &fgs, &swcls, &diagAddrs);

    m_flatBufBuilder_without_transitions.Finish(m_stmEcucfg_without_transactions);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions =
        std::make_shared<std::array<uint8_t, 2048>>();
    std::copy(m_flatBufBuilder_without_transitions.GetBufferPointer(),
              m_flatBufBuilder_without_transitions.GetBufferPointer() + m_flatBufBuilder_without_transitions.GetSize(),
              m_flatBuf_without_transitions->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());

    configmanagerPtr->loadFunctionGroupInfo(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));
    configmanagerPtr->loadStmConfiguration(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));

    bosch::vrte::stm::String shutdownPreventionTimeout_1 = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(
                        shutdownPreventionTimeout_1,
                        bosch::vrte::stm::String(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME), "Machine1",
                        "STM_Configuration_1"));
    EXPECT_EQ(shutdownPreventionTimeout_1, "100");

    bosch::vrte::stm::String afterRunTimer_1 = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(
                        afterRunTimer_1, bosch::vrte::stm::String(ecucfg::AFTERRUN_TIMER_PARAMETER_NAME), "Machine1",
                        "STM_Configuration_1"));
    EXPECT_EQ(afterRunTimer_1, "600");

    // fgmResponseTimeoutDuration
    bosch::vrte::stm::String fgmResponseTimeoutDuration = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(
                        fgmResponseTimeoutDuration,
                        bosch::vrte::stm::String(ecucfg::FGM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME), "Machine1",
                        "STM_Configuration_1"));
    EXPECT_EQ(fgmResponseTimeoutDuration, "60");

#ifdef CM_ACTIVATED
    // cmResponseTimeoutDuration
    bosch::vrte::stm::String cmResponseTimeoutDuration = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(
                        cmResponseTimeoutDuration,
                        bosch::vrte::stm::String(ecucfg::CM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME), "Machine1",
                        "STM_Configuration_1"));
    EXPECT_EQ(cmResponseTimeoutDuration, "130");
#endif
    //  ecuresetResponseTimeoutDuration
    bosch::vrte::stm::String ecuresetResponseTimeoutDuration = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(
                        ecuresetResponseTimeoutDuration,
                        bosch::vrte::stm::String(ecucfg::ECURESET_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME), "Machine1",
                        "STM_Configuration_1"));
    EXPECT_EQ(ecuresetResponseTimeoutDuration, "60");

    // prepareshutdownToShutdownTimeoutDuration
    bosch::vrte::stm::String prepareshutdownToShutdownTimeoutDuration = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(
                        prepareshutdownToShutdownTimeoutDuration,
                        bosch::vrte::stm::String(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME),
                        "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(prepareshutdownToShutdownTimeoutDuration, "60");

    //  eventLoopTimeout
    bosch::vrte::stm::String eventLoopTimeout = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(
                        eventLoopTimeout, bosch::vrte::stm::String(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME),
                        "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(eventLoopTimeout, "20");

    //  rejectUpdateFGList
    bosch::vrte::stm::String rejectUpdateFGList = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(
                        rejectUpdateFGList, bosch::vrte::stm::String(ecucfg::REJECT_UPDATE_FG_LIST_PARAMETER_NAME),
                        "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(rejectUpdateFGList, "MachineFG;PlatformFG;TestFG");

    //  safe memory in MB
    bosch::vrte::stm::String safeMemoryInMB = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(safeMemoryInMB,
                                                            bosch::vrte::stm::String(ecucfg::SAFE_MEMORY_IN_MB),
                                                            "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(safeMemoryInMB, "100");

    //  startupTimeout
    bosch::vrte::stm::String startupTimeout = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(
                        startupTimeout, bosch::vrte::stm::String(ecucfg::STARTUP_TIMEOUT_PARAMETER_NAME), "Machine1",
                        "STM_Configuration_1"));
    EXPECT_EQ(startupTimeout, "30");

    //  actionListTimeout
    bosch::vrte::stm::String actionListTimeout = "";
    EXPECT_EQ(true, configmanagerPtr->getStmConfigParameter(
                        actionListTimeout, bosch::vrte::stm::String(ecucfg::ACTION_LIST_TIMEOUT_PARAMETER_NAME),
                        "Machine1", "STM_Configuration_1"));
    EXPECT_EQ(startupTimeout, "30");

    // not find shutdownPreventionTimeout_2
    bosch::vrte::stm::String shutdownPreventionTimeout_2 = "";
    EXPECT_EQ(false, configmanagerPtr->getStmConfigParameter(shutdownPreventionTimeout_2, "parameter_not_exist",
                                                             "Machine1", "STM_Configuration_1"));

    EXPECT_EQ(shutdownPreventionTimeout_2, "");

    // Timeout won't be find because different short machine name: FlexibleSafety vs Machine1
    auto timeout = configmanagerPtr->getDuration(bosch::vrte::stm::String(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME),
                                                 ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE);
    EXPECT_EQ(timeout, std::chrono::seconds(10));
}

TEST_F(CConfigManagerProjectTest, getDurationAndGetSize_valueAvailableAndCorrect_returnValCorrect)
{
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;
    flatbuffers::FlatBufferBuilder                m_flatBufBuilder_without_transitions;
    // Create GenericModuleInstantiation
    flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation> stmConfigManagement1 =
        STMFlatBuffer::CreateGenericModuleInstantiationDirect(
            m_flatBufBuilder_without_transitions, nullptr, ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION, "100", "600",
            "60", "130", "60", "60", "20", "MachineFG;PlatformFG", "10", "10", "100", nullptr, nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation>> stmConfigManagement = {
        stmConfigManagement1};

    // Create Machine
    flatbuffers::Offset<STMFlatBuffer::Machine> machine1 = STMFlatBuffer::CreateMachineDirect(
        m_flatBufBuilder_without_transitions, nullptr, ecucfg::SHORTNAME_MACHINE, nullptr, &stmConfigManagement);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::Machine>> machines = {machine1};

    // Create STM Ecucfg
    m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder_without_transitions, "STM", 0, 0, &machines,
                                                       nullptr, nullptr, nullptr, nullptr, nullptr);

    m_flatBufBuilder_without_transitions.Finish(m_stmEcucfg);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions =
        std::make_shared<std::array<uint8_t, 2048>>();
    std::copy(m_flatBufBuilder_without_transitions.GetBufferPointer(),
              m_flatBufBuilder_without_transitions.GetBufferPointer() + m_flatBufBuilder_without_transitions.GetSize(),
              m_flatBuf_without_transitions->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());

    configmanagerPtr->loadStmConfiguration(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));
    // Timeout won't be find because different short machine name: FlexibleSafety vs Machine1
    auto timeout = configmanagerPtr->getDuration(bosch::vrte::stm::String(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME),
                                                 ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE);
    EXPECT_EQ(timeout, std::chrono::seconds(20));
    // malform the integer data of timeout
    auto it = configmanagerPtr->m_stmConfiguration.m_parameter.find(
        bosch::vrte::stm::String(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME));
    it->second[0] = 'a';
    timeout       = configmanagerPtr->getDuration(bosch::vrte::stm::String(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME),
                                                  ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE);
    EXPECT_EQ(timeout, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE);
}

TEST_F(CConfigManagerProjectTest, getSize_valueAvailableAndInvalid_returnValDefault)
{
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;
    flatbuffers::FlatBufferBuilder                m_flatBufBuilder_without_transitions;
    // Create GenericModuleInstantiation
    flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation> stmConfigManagement1 =
        STMFlatBuffer::CreateGenericModuleInstantiationDirect(
            m_flatBufBuilder_without_transitions, nullptr, ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION, "100", "600",
            "60", "130", "60", "60", "20", "MachineFG;PlatformFG", "10", "", "100", nullptr, nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation>> stmConfigManagement = {
        stmConfigManagement1};

    // Create Machine
    flatbuffers::Offset<STMFlatBuffer::Machine> machine1 = STMFlatBuffer::CreateMachineDirect(
        m_flatBufBuilder_without_transitions, nullptr, ecucfg::SHORTNAME_MACHINE, nullptr, &stmConfigManagement);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::Machine>> machines = {machine1};

    // Create STM Ecucfg
    m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder_without_transitions, "STM", 0, 0, &machines,
                                                       nullptr, nullptr, nullptr, nullptr, nullptr);

    m_flatBufBuilder_without_transitions.Finish(m_stmEcucfg);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions =
        std::make_shared<std::array<uint8_t, 2048>>();
    std::copy(m_flatBufBuilder_without_transitions.GetBufferPointer(),
              m_flatBufBuilder_without_transitions.GetBufferPointer() + m_flatBufBuilder_without_transitions.GetSize(),
              m_flatBuf_without_transitions->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());

    configmanagerPtr->loadStmConfiguration(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));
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
                                  "", "", &fgStates, &fgStateTrans);
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg2 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0,
                                  "", "", &fgStates, &fgStateTrans);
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
        STMFlatBuffer::CreateGenericModuleInstantiationDirect(
            m_flatBufBuilder_without_transitions, nullptr, "STM_Configuration_1", "100", "600", "60", "130", "60", "60",
            "10", "MachineFG;TestFG", "10", "600", "100", nullptr, nullptr);
    flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation> stmConfigManagement2 =
        STMFlatBuffer::CreateGenericModuleInstantiationDirect(m_flatBufBuilder_without_transitions, nullptr, nullptr,
                                                              "100", "600", "60", "130", "60", "60", "10",
                                                              "MachineFG;TestFG", "10", "600", "100", nullptr, nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation>> stmConfigManagement = {
        stmConfigManagement1, stmConfigManagement2};

    // Create Machine
    flatbuffers::Offset<STMFlatBuffer::Machine> machine1 = STMFlatBuffer::CreateMachineDirect(
        m_flatBufBuilder_without_transitions, nullptr, "Machine1", &nmInstantiation, &stmConfigManagement);
    flatbuffers::Offset<STMFlatBuffer::Machine> machine2 = STMFlatBuffer::CreateMachineDirect(
        m_flatBufBuilder_without_transitions, nullptr, nullptr, &nmInstantiation, &stmConfigManagement);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::Machine>> machines = {machine1, machine2};

    // Create STM Ecucfg
    m_stmEcucfg_without_transactions = STMFlatBuffer::CreateSTMEcuCfgDirect(
        m_flatBufBuilder_without_transitions, "STM", 0, 0, &machines, nullptr, &fgs, &swcls, &diagAddrs);

    m_flatBufBuilder_without_transitions.Finish(m_stmEcucfg_without_transactions);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions =
        std::make_shared<std::array<uint8_t, 2048>>();
    std::copy(m_flatBufBuilder_without_transitions.GetBufferPointer(),
              m_flatBufBuilder_without_transitions.GetBufferPointer() + m_flatBufBuilder_without_transitions.GetSize(),
              m_flatBuf_without_transitions->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillRepeatedly(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());

    configmanagerPtr->loadFunctionGroupInfo(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));
    auto memoryPoolSize = configmanagerPtr->getStmSafeMemoryPoolSize();
    EXPECT_EQ(memoryPoolSize, 100);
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
                                  "", "", &fgStates, &fgStateTrans);
    flatbuffers::Offset<STMFlatBuffer::FunctionGroup> fg2 =
        CreateFunctionGroupDirect(m_flatBufBuilder_without_transitions, "", "DefaultFG", "", "", "", "", 0, 0, 0.0, 0,
                                  "", "", &fgStates, &fgStateTrans);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::FunctionGroup>> fgs = {fg1, fg2};

    // Create diagnostic addresses
    flatbuffers::Offset<STMFlatBuffer::DiagnosticAddressSWCL> diagAddessSWCL =
        STMFlatBuffer::CreateDiagnosticAddressSWCLDirect(m_flatBufBuilder_without_transitions, "", "", "", "");
    const std::vector<flatbuffers::Offset<STMFlatBuffer::DiagnosticAddressSWCL>> diagAddessSWCLs = {diagAddessSWCL};
    const flatbuffers::Offset<STMFlatBuffer::DiagnosticAddress>                  diagAddr =
        STMFlatBuffer::CreateDiagnosticAddressDirect(m_flatBufBuilder_without_transitions, 0, "", &diagAddessSWCLs);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::DiagnosticAddress>> diagAddrs = {diagAddr};

    // Create Admin Data
    flatbuffers::Offset<STMFlatBuffer::NmInstantiationMapping> nmMappingElement =
        STMFlatBuffer::CreateNmInstantiationMapping(m_flatBufBuilder_without_transitions, 0, 0, 0, 0, 0);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmInstantiationMapping>> nmMappingElements = {
        nmMappingElement};
    flatbuffers::Offset<STMFlatBuffer::AdminDataStorage> adminData1 = STMFlatBuffer::CreateAdminDataStorageDirect(
        m_flatBufBuilder_without_transitions, 0, "NetworkConfiguration", &nmMappingElements);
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

    // Create STM Ecucfg
    m_stmEcucfg_without_transactions = STMFlatBuffer::CreateSTMEcuCfgDirect(
        m_flatBufBuilder_without_transitions, "STM", 0, 0, &machines, nullptr, &fgs, &swcls, &diagAddrs);

    m_flatBufBuilder_without_transitions.Finish(m_stmEcucfg_without_transactions);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions =
        std::make_shared<std::array<uint8_t, 2048>>();
    std::copy(m_flatBufBuilder_without_transitions.GetBufferPointer(),
              m_flatBufBuilder_without_transitions.GetBufferPointer() + m_flatBufBuilder_without_transitions.GetSize(),
              m_flatBuf_without_transitions->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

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

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions =
        std::make_shared<std::array<uint8_t, 2048>>();
    std::copy(m_flatBufBuilder.GetBufferPointer(), m_flatBufBuilder.GetBufferPointer() + m_flatBufBuilder.GetSize(),
              m_flatBuf->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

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

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions =
        std::make_shared<std::array<uint8_t, 2048>>();
    std::copy(m_flatBufBuilder.GetBufferPointer(), m_flatBufBuilder.GetBufferPointer() + m_flatBufBuilder.GetSize(),
              m_flatBuf->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillRepeatedly(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());

    configmanagerPtr->loadFunctionGroupInfo(nullptr);
    configmanagerPtr->loadStmConfiguration(nullptr);
    auto memoryPoolSize = configmanagerPtr->getStmSafeMemoryPoolSize();
    EXPECT_EQ(memoryPoolSize, stm::ecucfg::SAFE_MEMORY_IN_MB_DEFAULT_VALUE);
}

TEST_F(CConfigManagerProjectTest, getStmSafeMemoryPoolSize_InvalidInput)
{
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;
    flatbuffers::FlatBufferBuilder                m_flatBufBuilder;

    // Create GenericModuleInstantiation
    flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation> stmConfigManagement1 =
        STMFlatBuffer::CreateGenericModuleInstantiationDirect(
            m_flatBufBuilder, nullptr, "STM_Configuration_1", "100", "600", "60", "130", "60", "60", "20",
            "MachineFG;PlatformFG;TestFG", "30", "30", "invalid", nullptr, nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation>> stmConfigManagement = {
        stmConfigManagement1};

    // Create Machine
    flatbuffers::Offset<STMFlatBuffer::Machine> machine1 =
        STMFlatBuffer::CreateMachineDirect(m_flatBufBuilder, nullptr, "Machine1", nullptr, &stmConfigManagement);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::Machine>> machines = {machine1};

    // Create STM Ecucfg with invalid safeMemoryInMB value
    m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder, "STM", 0, 0, &machines);

    m_flatBufBuilder.Finish(m_stmEcucfg);

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions =
        std::make_shared<std::array<uint8_t, 2048>>();
    std::copy(m_flatBufBuilder.GetBufferPointer(), m_flatBufBuilder.GetBufferPointer() + m_flatBufBuilder.GetSize(),
              m_flatBuf->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillRepeatedly(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());

    auto memoryPoolSize = configmanagerPtr->getStmSafeMemoryPoolSize();
    EXPECT_EQ(memoryPoolSize, stm::ecucfg::SAFE_MEMORY_IN_MB_DEFAULT_VALUE);
}

TEST_F(CConfigManagerProjectTest, reloadEcuCfg__AliveReferencCylceConfigFound_useConfigValue1234__return_true)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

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
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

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
                                                              nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
                                                              nullptr);

    flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation> stmConfigManagement2 =
        STMFlatBuffer::CreateGenericModuleInstantiationDirect(m_flatBufBuilder_without_transitions, nullptr,
                                                              "STM_Configuration_2", nullptr, nullptr, nullptr, nullptr,
                                                              nullptr, nullptr, nullptr, nullptr, nullptr);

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

    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions =
        std::make_shared<std::array<uint8_t, 2048>>();
    std::copy(m_flatBufBuilder_without_transitions.GetBufferPointer(),
              m_flatBufBuilder_without_transitions.GetBufferPointer() + m_flatBufBuilder_without_transitions.GetSize(),
              m_flatBuf_without_transitions->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillRepeatedly(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());
    configmanagerPtr->loadStmConfiguration(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));

    bosch::vrte::stm::String shutdownPreventionTimeout_1 = "";
    EXPECT_EQ(false, configmanagerPtr->getStmConfigParameter(
                         shutdownPreventionTimeout_1,
                         bosch::vrte::stm::String(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME), "Machine1",
                         "STM_Configuration_2"));
    auto memoryPoolSize = configmanagerPtr->getStmSafeMemoryPoolSize();
    EXPECT_EQ(memoryPoolSize, stm::ecucfg::SAFE_MEMORY_IN_MB_DEFAULT_VALUE);
}

TEST_F(CConfigManagerProjectTest, loadInfo_with_null)
{
    bosch::vrte::stm::testing::CCaptureTraces  traces;
    std::shared_ptr<std::array<uint8_t, 2048>> m_flatBuf_without_transitions =
        std::make_shared<std::array<uint8_t, 2048>>();
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf_without_transitions);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();
    EXPECT_TRUE(configmanagerPtr->reloadEcuCfg());
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("Config is null."))).Times(1);
    configmanagerPtr->loadFGListInfo(nullptr);

    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("Config is null."))).Times(1);
    configmanagerPtr->loadMachineInfo(nullptr);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Config is null."));

    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("Config is null."))).Times(1);
    configmanagerPtr->loadServiceInstanceSpecifiers(nullptr);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Config is null."));
}

TEST_F(CConfigManagerProjectTest, reloadEcuCfg__expectedAliveIndicationsConfigFound_useConfigValue5678__return_true)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillRepeatedly(
            Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillRepeatedly(Return(result_ptr));

    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), true);

    EXPECT_EQ(m_ecucfg_ptr->getExpectedAliveIndications(), 5678U);
    EXPECT_EQ(m_ecucfg_ptr->getStmSafeMemoryPoolSize(), stm::ecucfg::SAFE_MEMORY_IN_MB_DEFAULT_VALUE);
}

TEST_F(CConfigManagerProjectTest, reloadEcuCfg__noExpectedAliveIndicationsConfigFound_useDefaultValue2__return_true)
{
    createEmptyFlatBuffer();

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    EXPECT_EQ(m_ecucfg_ptr->reloadEcuCfg(), true);

    EXPECT_EQ(m_ecucfg_ptr->getExpectedAliveIndications(), 2U);
}

TEST_F(CConfigManagerProjectTest, loadAliveSupervision_nullptr)
{
    EXPECT_NO_THROW(m_ecucfg_ptr->loadAliveSupervision(nullptr));
}

/// <dt>Description</dt><dd>Loading and getting InstanceSpecifier with null parameters</dd>
/// <dt>Expected result</dt><dd>Load shall not crash and raise corresponding errors; get shall retrieve objects
/// correctly</dd>
TEST_F(CConfigManagerProjectTest, load_get_ServiceInstances_with_null)
{
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;
    bosch::vrte::stm::testing::CCaptureTraces     traces;

    // Create InstanceSpecifier
    std::vector<flatbuffers::Offset<STMFlatBuffer::InstanceSpecifier>> providedspecifiers;
    providedspecifiers.push_back(STMFlatBuffer::CreateInstanceSpecifierDirect(m_flatBufBuilder, "ContextKey", "RPath", 0, 0));
    providedspecifiers.push_back(STMFlatBuffer::CreateInstanceSpecifierDirect(m_flatBufBuilder, nullptr, nullptr, 0, 0));
    providedspecifiers.push_back(STMFlatBuffer::CreateInstanceSpecifierDirect(m_flatBufBuilder, "ContextKey", nullptr, 0, 0));
    providedspecifiers.push_back(STMFlatBuffer::CreateInstanceSpecifierDirect(m_flatBufBuilder, nullptr, "RPath", 0, 0));

    // Create STM Ecucfg
    m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder, "STM", 0, 0, nullptr, nullptr, nullptr,
                                                       nullptr, nullptr, nullptr, nullptr, nullptr, &providedspecifiers);

    m_flatBufBuilder.Finish(m_stmEcucfg);

    std::shared_ptr<std::array<uint8_t, 3600>> m_flatBuf = std::make_shared<std::array<uint8_t, 3600>>();
    std::copy(m_flatBufBuilder.GetBufferPointer(), m_flatBufBuilder.GetBufferPointer() + m_flatBufBuilder.GetSize(),
              m_flatBuf->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();

    configmanagerPtr->loadServiceInstanceSpecifiers(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "ruleContextKey or name is null."));

    auto smServiceInstancesList = configmanagerPtr->getStateMachineServiceInstanceSpecifiers();
    EXPECT_EQ(smServiceInstancesList.size(), 0U);
}

/// <dt>Description</dt><dd>Loading StateMachine, StateMachineActionItemLists and StateMachineNotifications with null
/// parameters</dd> <dt>Expected result</dt><dd>Loads shall not crash and raise corresponding errors</dd>
TEST_F(CConfigManagerProjectTest, loadStateMachines_with_null)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;
    auto                                      configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();

    configmanagerPtr->loadStateMachines(nullptr);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "StateMachineStateDefinitions config is null."));

    configmanagerPtr->loadStateMachineActionItemLists(nullptr);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "ActionItemLists config is null."));

    configmanagerPtr->loadStateMachineNotifications(nullptr);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Warn, "stateManagementStateNotification config is empty."));
}

TEST_F(CConfigManagerProjectTest, getPoolSize_loadStmFlatBufferFailed)
{
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{"SWCL1"})));
    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    EXPECT_EQ(m_ecucfg_ptr->getStmSafeMemoryPoolSize(), stm::ecucfg::SAFE_MEMORY_IN_MB_DEFAULT_VALUE);
}

TEST_F(CConfigManagerProjectTest, getPoolSize_EmptyFlatBuffer)
{
    createEmptyFlatBuffer();
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>({"SWCL1"}))));
    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1"))).WillOnce(Return(result_ptr));

    EXPECT_EQ(m_ecucfg_ptr->getStmSafeMemoryPoolSize(), stm::ecucfg::SAFE_MEMORY_IN_MB_DEFAULT_VALUE);
}

TEST_F(CConfigManagerProjectTest, getPoolSize_Fail)
{
    createEmptyFlatBuffer();
    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<std::vector<ara::core::String>>::FromValue(std::vector<ara::core::String>{})));

    EXPECT_EQ(m_ecucfg_ptr->getStmSafeMemoryPoolSize(), stm::ecucfg::SAFE_MEMORY_IN_MB_DEFAULT_VALUE);
}

/// <dt>Description</dt><dd>Loading StateMachineNotifications with null parameters</dd>
/// <dt>Expected result</dt><dd>load shall not crash and raise corresponding errors</dd>
TEST_F(CConfigManagerProjectTest, loadStateMachineNotifications_with_null)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;
    auto                                      configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();

    // Create stateManagementStateNotification objects
    std::vector<flatbuffers::Offset<STMFlatBuffer::StateManagementStateNotification>> stmStateNotifVector;

    stmStateNotifVector.push_back(
        STMFlatBuffer::CreateStateManagementStateNotificationDirect(m_flatBufBuilder, nullptr, nullptr, nullptr));
    stmStateNotifVector.push_back(
        STMFlatBuffer::CreateStateManagementStateNotificationDirect(m_flatBufBuilder, nullptr, "test/test", nullptr));
    stmStateNotifVector.push_back(
        STMFlatBuffer::CreateStateManagementStateNotificationDirect(m_flatBufBuilder, nullptr, "test/test", "SM_O"));

    // Create vector of stateManagementStateNotifications
    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateManagementStateNotification>>>
        vector_offset = m_flatBufBuilder.CreateVector(stmStateNotifVector);

    m_flatBufBuilder.Finish(vector_offset);

    auto methodInput =
        flatbuffers::GetRoot<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateManagementStateNotification>>>(
            m_flatBufBuilder.GetBufferPointer());

    configmanagerPtr->loadStateMachineNotifications(methodInput);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Notification serviceInstance is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Notification stateMachineName is null."));
}

/// <dt>Description</dt><dd>Loading and getting ActionItemLists with null parameters</dd>
/// <dt>Expected result</dt><dd>load shall not crash and raise corresponding errors; get shall retrieve objects
/// correctly</dd>
TEST_F(CConfigManagerProjectTest, load_get_ActionItemList_with_null)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;
    auto                                      configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();

    // Create actionItemLists objects
    std::vector<flatbuffers::Offset<STMFlatBuffer::ActionItemLists>> actionItemListsVector;
    // Create ModeDeclarationGroupReferences
    flatbuffers::Offset<STMFlatBuffer::ModeDeclarationReferences> modeDeclRef1 =
        STMFlatBuffer::CreateModeDeclarationReferencesDirect(m_flatBufBuilder, nullptr, nullptr);
    std::vector<flatbuffers::Offset<STMFlatBuffer::ModeDeclarationReferences>> modeDeclRef = {modeDeclRef1};

    actionItemListsVector.push_back(
        STMFlatBuffer::CreateActionItemListsDirect(m_flatBufBuilder, nullptr, nullptr, nullptr, nullptr, nullptr));
    actionItemListsVector.push_back(
        STMFlatBuffer::CreateActionItemListsDirect(m_flatBufBuilder, nullptr, "test", nullptr, nullptr, nullptr));
    actionItemListsVector.push_back(
        STMFlatBuffer::CreateActionItemListsDirect(m_flatBufBuilder, nullptr, "test", "test", nullptr, nullptr));
    actionItemListsVector.push_back(
        STMFlatBuffer::CreateActionItemListsDirect(m_flatBufBuilder, nullptr, "test", "test", nullptr, &modeDeclRef));
    modeDeclRef.push_back(
        STMFlatBuffer::CreateModeDeclarationReferencesDirect(m_flatBufBuilder, nullptr, "MachineFG/Startup"));
    actionItemListsVector.push_back(
        STMFlatBuffer::CreateActionItemListsDirect(m_flatBufBuilder, nullptr, "test", "test", nullptr, &modeDeclRef));

    // Create vector of actionItemLists
    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::ActionItemLists>>> vector_offset =
        m_flatBufBuilder.CreateVector(actionItemListsVector);

    m_flatBufBuilder.Finish(vector_offset);

    auto methodInput = flatbuffers::GetRoot<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::ActionItemLists>>>(
        m_flatBufBuilder.GetBufferPointer());

    configmanagerPtr->loadStateMachineActionItemLists(methodInput);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "actionListName is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "affectedState is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "modeDeclarationGroupReferences is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "modeDeclarationGroupReference is null."));

    auto smActionItemList = configmanagerPtr->getStateMachineActionItemList();
    EXPECT_NE(smActionItemList.size(), 0U);
}

/// <dt>Description</dt><dd>Loading and getting StateMachines with null parameters</dd>
/// <dt>Expected result</dt><dd>load shall not crash and raise corresponding errors; get shall retrieve objects
/// correctly</dd>
TEST_F(CConfigManagerProjectTest, load_get_StateMachines_with_null_components)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;
    auto                                      configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();

    // Create StateMachineDefinition objects
    std::vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>> stmDefinitionsVector;
    // Create LookUpTable
    flatbuffers::Offset<STMFlatBuffer::LookupTable> lookUpTable1 =
        STMFlatBuffer::CreateLookupTableDirect(m_flatBufBuilder, nullptr, "ev_Full", "S_Basic", "S_Full");
    std::vector<flatbuffers::Offset<STMFlatBuffer::LookupTable>> lookUpTable = {lookUpTable1};

    // StateMachineDefinition with null stateMachineName
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr));
    // StateMachineDefinition with null stmStateMachineStateNames
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr));
    // StateMachineDefinition with null serviceInstance
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr));
    // StateMachineDefinition with invalid serviceInstance
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", nullptr, nullptr, nullptr, "invalid", nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr));
    // StateMachineDefinition with null initialMode
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", nullptr, nullptr, nullptr, "test/value", nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr));
    // StateMachineDefinition with null finalMode
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", nullptr, nullptr, "test/value", nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr));
    // StateMachineDefinition with null functionalityType
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", "test", nullptr, "test/value", nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr));
    // StateMachineDefinition with null prepareUpdate
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", "test", "test", "test/value", nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr));
    // StateMachineDefinition with null prepareRollback
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", "test", "test", "test/value", "test", nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr));
    // StateMachineDefinition with null verifyUpdate
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", "test", "test", "test/value", "test", "test", nullptr,
        nullptr, nullptr, nullptr, nullptr));
    // StateMachineDefinition with null afterUpdate
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", "test", "test", "test/value", "test", "test", "test",
        nullptr, nullptr, nullptr, nullptr));
    // StateMachineDefinition with null restartState
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", "test", "test", "test/value", "test", "test", "test",
        "test", nullptr, nullptr, nullptr));
    // StateMachineDefinition with null continueUpdate
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", "test", "test", "test/value", "test", "test", "test",
        "test", "test", nullptr, nullptr));
    // StateMachineDefinition with null lookupTable
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", "test", "test", "test/value", "test", "test", "test",
        "test", "test", "test", nullptr));
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", "test", "test", "test/value", "test", "test", "test", 
        "test", "test", "test", &lookUpTable));

    // Create vector of stmDefinitions
    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>>>
        vector_offset = m_flatBufBuilder.CreateVector(stmDefinitionsVector);

    m_flatBufBuilder.Finish(vector_offset);

    auto methodInput =
        flatbuffers::GetRoot<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>>>(
            m_flatBufBuilder.GetBufferPointer());

    configmanagerPtr->loadStateMachines(methodInput);
    EXPECT_EQ(configmanagerPtr->m_stmStateMachines.at(0).m_serviceInstanceNameReferred, "test/value");
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "stateMachineName is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "stmStateMachineStateNames is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "serviceInstance is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "stmStateMachineInitialMode is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "stmStateMachineFinalMode is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "stmStateMachineType is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "stmStateMachinePrepareUpdate is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "stmStateMachinePrepareRollback is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "stmStateMachineVerifyUpdate is null."));

    auto smInfoList = configmanagerPtr->getStateMachineInfoList();
    EXPECT_NE(smInfoList.size(), 0U);
}

/// <dt>Description</dt><dd>Loading StateMachines with null lookup table</dd>
/// <dt>Expected result</dt><dd>load shall not crash and raise corresponding errors</dd>
TEST_F(CConfigManagerProjectTest, loadStateMachine_with_null_lookup)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;
    auto                                      configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();

    // Create StateMachineDefinition objects
    std::vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>> stmDefinitionsVector;

    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", "test", "test", "test/value", "test", "test", "test", "test",
        "test", "test", nullptr));

    // Create vector of stmDefinitions
    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>>>
        vector_offset = m_flatBufBuilder.CreateVector(stmDefinitionsVector);

    m_flatBufBuilder.Finish(vector_offset);

    auto methodInput =
        flatbuffers::GetRoot<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>>>(
            m_flatBufBuilder.GetBufferPointer());

    configmanagerPtr->loadStateMachines(methodInput);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "lookUpTable is null."));
}

/// <dt>Description</dt><dd>Loading StateMachines with lookup table containing null parameters</dd>
/// <dt>Expected result</dt><dd>load shall not crash and raise corresponding errors</dd>
TEST_F(CConfigManagerProjectTest, loadStateMachines_with_null_lookup_components)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;
    auto                                      configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();

    // Create StateMachineDefinition objects
    std::vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>> stmDefinitionsVector;
    // Create LookUpTable
    flatbuffers::Offset<STMFlatBuffer::LookupTable> lookUpTable1 =
        STMFlatBuffer::CreateLookupTableDirect(m_flatBufBuilder, nullptr, nullptr, nullptr, nullptr);
    flatbuffers::Offset<STMFlatBuffer::LookupTable> lookUpTable2 =
        STMFlatBuffer::CreateLookupTableDirect(m_flatBufBuilder, nullptr, "ev_Full", nullptr, nullptr);
    flatbuffers::Offset<STMFlatBuffer::LookupTable> lookUpTable3 =
        STMFlatBuffer::CreateLookupTableDirect(m_flatBufBuilder, nullptr, "ev_Full", "S_On", nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::LookupTable>> lookUpTable = {lookUpTable1, lookUpTable2,
                                                                                      lookUpTable3};

    // Create StateMachineDefinition
    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", "test", "test", "test/value", "test", "test", "test", "test",
        "test", "test", &lookUpTable));

    // Create vector of stmDefinitions
    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>>>
        vector_offset = m_flatBufBuilder.CreateVector(stmDefinitionsVector);

    m_flatBufBuilder.Finish(vector_offset);

    auto methodInput =
        flatbuffers::GetRoot<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>>>(
            m_flatBufBuilder.GetBufferPointer());

    configmanagerPtr->loadStateMachines(methodInput);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "stmTriggerEventName is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "assumedCurrentState is empty."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "nextState is null."));
    // EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "lookUpTableItem is null."));
}

/// <dt>Description</dt><dd>Displaying StateMachine information</dd>
/// <dt>Expected result</dt><dd>All parameters should be correctly loaded when STM Ecucfg is created</dd>
TEST_F(CConfigManagerProjectTest, showStateMachineInfo)
{
    bosch::vrte::stm::testing::CCaptureTraces     traces;
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;
    auto                                          configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();

    // Create loadStateMachines method input
    std::vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>> stmDefinitionsVector;

    flatbuffers::Offset<STMFlatBuffer::LookupTable> lookUpTable1 =
        STMFlatBuffer::CreateLookupTableDirect(m_flatBufBuilder, nullptr, "ev_Full", "S_Basic", "S_Full");
    std::vector<flatbuffers::Offset<STMFlatBuffer::LookupTable>> lookUpTable = {lookUpTable1};

    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "SM_0", "test", "test", "test", "test", "ServiceInstances/SMS_PSSI1", "test", "test",
        "test", "test", "test", "test", &lookUpTable));

    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>>>
        vector_offset1 = m_flatBufBuilder.CreateVector(stmDefinitionsVector);

    m_flatBufBuilder.Finish(vector_offset1);
    auto methodInput1 =
        flatbuffers::GetRoot<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>>>(
            m_flatBufBuilder.GetBufferPointer());
    configmanagerPtr->loadStateMachines(methodInput1);

    // Create loadStateMachineActionItemLists method input
    std::vector<flatbuffers::Offset<STMFlatBuffer::ActionItemLists>> actionItemListsVector;

    flatbuffers::Offset<STMFlatBuffer::ModeDeclarationReferences> modeDeclRef1 =
        STMFlatBuffer::CreateModeDeclarationReferencesDirect(m_flatBufBuilder, nullptr, "MachineFG/Startup");
    std::vector<flatbuffers::Offset<STMFlatBuffer::ModeDeclarationReferences>> modeDeclRef = {modeDeclRef1};

    actionItemListsVector.push_back(
        STMFlatBuffer::CreateActionItemListsDirect(m_flatBufBuilder, nullptr, "test", "test", "60", &modeDeclRef));

    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::ActionItemLists>>> vector_offset2 =
        m_flatBufBuilder.CreateVector(actionItemListsVector);

    m_flatBufBuilder.Finish(vector_offset2);
    auto methodInput2 = flatbuffers::GetRoot<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::ActionItemLists>>>(
        m_flatBufBuilder.GetBufferPointer());
    configmanagerPtr->loadStateMachineActionItemLists(methodInput2);

    // Create loadStateMachineNotifications method input
    std::vector<flatbuffers::Offset<STMFlatBuffer::StateManagementStateNotification>> stmStateNotifVector;

    stmStateNotifVector.push_back(STMFlatBuffer::CreateStateManagementStateNotificationDirect(
        m_flatBufBuilder, nullptr, "ServiceInstances/SMS_PSSI1", "SM_0"));
    stmStateNotifVector.push_back(STMFlatBuffer::CreateStateManagementStateNotificationDirect(
        m_flatBufBuilder, nullptr, "ServiceInstances/SMS_PSSIy", "SM_0"));

    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateManagementStateNotification>>>
        vector_offset3 = m_flatBufBuilder.CreateVector(stmStateNotifVector);

    m_flatBufBuilder.Finish(vector_offset3);
    auto methodInput3 =
        flatbuffers::GetRoot<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateManagementStateNotification>>>(
            m_flatBufBuilder.GetBufferPointer());
    configmanagerPtr->loadStateMachineNotifications(methodInput3);

    // Create loadServiceInstanceSpecifiers method input
    std::vector<flatbuffers::Offset<STMFlatBuffer::InstanceSpecifier>> providedspecifiers;
    providedspecifiers.push_back(STMFlatBuffer::CreateInstanceSpecifierDirect(m_flatBufBuilder, "ServiceInstances/SMS_PSSI1", "RPath", 112, 112));
    providedspecifiers.push_back(STMFlatBuffer::CreateInstanceSpecifierDirect(m_flatBufBuilder, "ServiceInstances/SMS_PSSIx", "RPath", 112, 112));

    m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder, "STM", 0, 0, nullptr, nullptr, nullptr,
                                                       nullptr, nullptr, nullptr, nullptr, nullptr, &providedspecifiers);

    m_flatBufBuilder.Finish(m_stmEcucfg);

    std::shared_ptr<std::array<uint8_t, 3600>> m_flatBuf = std::make_shared<std::array<uint8_t, 3600>>();
    std::copy(m_flatBufBuilder.GetBufferPointer(), m_flatBufBuilder.GetBufferPointer() + m_flatBufBuilder.GetSize(),
              m_flatBuf->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    configmanagerPtr->loadServiceInstanceSpecifiers(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));

    configmanagerPtr->showStateMachineInfo();
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug,
                                "StateMachine (name: SM_0, service Instance mapped: ServiceInstances/SMS_PSSI1, lookup-table size: 1, "
                                "state-definition count: 1, initial mode: test, final mode: test, type: test, "
                                "prepare-update: test, prepare-rollback: test)"));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug, "ActionItem: (test, state: test, num references: 1)"));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Debug,
                                "Service Instance Specifier: (ServiceInstances/SMS_PSSI1, service instance id: 112, mapped SM: SM_0)"));

    EXPECT_EQ(configmanagerPtr->getStateMachineNotifications().size(), 2U);
}

TEST_F(CConfigManagerProjectTest, loadServiceInstances_m_serviceInstanceNameReferred_notFound)
{
    bosch::vrte::stm::testing::CCaptureTraces     traces;
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;
    auto                                          configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();

    // Create loadStateMachines method input
    std::vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>> stmDefinitionsVector;

    flatbuffers::Offset<STMFlatBuffer::LookupTable> lookUpTable1 =
        STMFlatBuffer::CreateLookupTableDirect(m_flatBufBuilder, nullptr, "ev_Full", "S_Basic", "S_Full");
    std::vector<flatbuffers::Offset<STMFlatBuffer::LookupTable>> lookUpTable = {lookUpTable1};

    stmDefinitionsVector.push_back(STMFlatBuffer::CreateStateMachineDefinitionsDirect(
        m_flatBufBuilder, nullptr, "test", "test", "test", "test", "test", "ServiceInstances/SMS_PSSI1", "test", "test",
        "test", "test", "test", "test", &lookUpTable));

    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>>>
        vector_offset1 = m_flatBufBuilder.CreateVector(stmDefinitionsVector);

    m_flatBufBuilder.Finish(vector_offset1);
    auto methodInput1 =
        flatbuffers::GetRoot<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>>>(
            m_flatBufBuilder.GetBufferPointer());
    configmanagerPtr->loadStateMachines(methodInput1);

    // Create loadStateMachineActionItemLists method input
    std::vector<flatbuffers::Offset<STMFlatBuffer::ActionItemLists>> actionItemListsVector;

    flatbuffers::Offset<STMFlatBuffer::ModeDeclarationReferences> modeDeclRef1 =
        STMFlatBuffer::CreateModeDeclarationReferencesDirect(m_flatBufBuilder, nullptr, "MachineFG/Startup");
    std::vector<flatbuffers::Offset<STMFlatBuffer::ModeDeclarationReferences>> modeDeclRef = {modeDeclRef1};

    actionItemListsVector.push_back(
        STMFlatBuffer::CreateActionItemListsDirect(m_flatBufBuilder, nullptr, "test", "test", "60", &modeDeclRef));

    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::ActionItemLists>>> vector_offset2 =
        m_flatBufBuilder.CreateVector(actionItemListsVector);

    m_flatBufBuilder.Finish(vector_offset2);
    auto methodInput2 = flatbuffers::GetRoot<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::ActionItemLists>>>(
        m_flatBufBuilder.GetBufferPointer());
    configmanagerPtr->loadStateMachineActionItemLists(methodInput2);

    // Create loadStateMachineNotifications method input
    std::vector<flatbuffers::Offset<STMFlatBuffer::StateManagementStateNotification>> stmStateNotifVector;

    stmStateNotifVector.push_back(STMFlatBuffer::CreateStateManagementStateNotificationDirect(
        m_flatBufBuilder, nullptr, "STM_StateMachineService/PP_StateMachineService", "SM_0"));

    flatbuffers::Offset<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateManagementStateNotification>>>
        vector_offset3 = m_flatBufBuilder.CreateVector(stmStateNotifVector);

    m_flatBufBuilder.Finish(vector_offset3);
    auto methodInput3 =
        flatbuffers::GetRoot<flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateManagementStateNotification>>>(
            m_flatBufBuilder.GetBufferPointer());
    configmanagerPtr->loadStateMachineNotifications(methodInput3);

    // Create loadServiceInstanceSpecifiers method input
    std::vector<flatbuffers::Offset<STMFlatBuffer::ProvidedSomeipServiceInstance>> providedSomeipSIs;
    providedSomeipSIs.push_back(STMFlatBuffer::CreateProvidedSomeipServiceInstanceDirect(
        m_flatBufBuilder, nullptr, "SMS_PSSI1", 10001, "test/test"));

    m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder, "STM", 0, 0, nullptr, nullptr, nullptr,
                                                       nullptr, nullptr, nullptr, &providedSomeipSIs, nullptr);

    m_flatBufBuilder.Finish(m_stmEcucfg);

    std::shared_ptr<std::array<uint8_t, 3600>> m_flatBuf = std::make_shared<std::array<uint8_t, 3600>>();
    std::copy(m_flatBufBuilder.GetBufferPointer(), m_flatBufBuilder.GetBufferPointer() + m_flatBufBuilder.GetSize(),
              m_flatBuf->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr =
        ara::core::Result<std::shared_ptr<void>>::FromValue(m_flatBuf);

    configmanagerPtr->m_stmStateMachines[0].m_serviceInstanceNameReferred.assign(0, 'x');
    configmanagerPtr->loadServiceInstanceSpecifiers(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));
}

/// <dt>Description</dt><dd>Testing NM instantiation</dd>
/// <dt>Expected result</dt><dd>Expect all positive and negative scenarios to be covered</dd>
TEST_F(CConfigManagerProjectTest, loadMachineInfoNetworkInstantiation)
{
    flatbuffers::Offset<STMFlatBuffer::STMEcuCfg> m_stmEcucfg;
    bosch::vrte::stm::testing::CCaptureTraces     traces;
    EXPECT_CALL(*ecucfg::g_mockCNMConfig,
                addNetworkHandleToStateMachineMapping(bosch::vrte::stm::String("NM_NetworkHandle_PN1"),
                                                      bosch::vrte::stm::String("Controller")))
        .Times(1);
    EXPECT_CALL(*ecucfg::g_mockCNMConfig,
                addNetworkHandleToInstanceIdMapping(bosch::vrte::stm::String("NM_NetworkHandle_PN1"), 60000))
        .Times(1);

    // NmInstantiationMapping default constructor
    flatbuffers::Offset<STMFlatBuffer::NmInstantiationMapping> valid = {};
    // Set valid to an "empty","invalid" state or nullptr
    valid = STMFlatBuffer::CreateNmInstantiationMapping(m_flatBufBuilder);
    flatbuffers::Offset<STMFlatBuffer::NmInstantiationMapping> valid1 =
        STMFlatBuffer::CreateNmInstantiationMappingDirect(m_flatBufBuilder, 0,
                                                          "NM-NETWORK-HANDLE-TO-STATE-MACHINE-MAPPING",
                                                          "NM_Instantiation_PN1/NM_NetworkHandle_PN1", "Controller", 0);
    flatbuffers::Offset<STMFlatBuffer::NmInstantiationMapping> valid2 =
        STMFlatBuffer::CreateNmInstantiationMappingDirect(m_flatBufBuilder, 0,
                                                          "SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING",
                                                          "NM_Instantiation_PN1/NM_NetworkHandle_PN1", 0, 60000);
    flatbuffers::Offset<STMFlatBuffer::NmInstantiationMapping> nullMappingTypeGid =
        STMFlatBuffer::CreateNmInstantiationMappingDirect(m_flatBufBuilder, 0, nullptr, nullptr, 0, 0);
    flatbuffers::Offset<STMFlatBuffer::NmInstantiationMapping> invalidPath =
        STMFlatBuffer::CreateNmInstantiationMappingDirect(m_flatBufBuilder, 0, "", "", 0, 0);
    flatbuffers::Offset<STMFlatBuffer::NmInstantiationMapping> invalidType =
        STMFlatBuffer::CreateNmInstantiationMappingDirect(m_flatBufBuilder, 0, "invalid",
                                                          "NM_Instantiation_PN1/NM_NetworkHandle_PN1", 0, 0);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmInstantiationMapping>> nmMappingElements = {
        valid, valid1, valid2, nullMappingTypeGid, invalidPath, invalidType};
    flatbuffers::Offset<STMFlatBuffer::AdminDataStorage> adminData1 =
        STMFlatBuffer::CreateAdminDataStorageDirect(m_flatBufBuilder, 0, "NetworkConfiguration", &nmMappingElements);
    flatbuffers::Offset<STMFlatBuffer::AdminDataStorage> adminData2 =
        STMFlatBuffer::CreateAdminDataStorageDirect(m_flatBufBuilder, 0, "NetworkConfiguration", nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::AdminDataStorage>> adminData = {adminData1, adminData2};
    // Create NMHandle
    flatbuffers::Offset<STMFlatBuffer::NmHandle> nmHandle1 =
        STMFlatBuffer::CreateNmHandleDirect(m_flatBufBuilder, nullptr, "NM_NetworkHandle_PN1", nullptr);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmHandle>> nmHandle = {nmHandle1};
    // Create NmInstantiation
    flatbuffers::Offset<STMFlatBuffer::NmInstantiation> nmInstantiation1 = STMFlatBuffer::CreateNmInstantiationDirect(
        m_flatBufBuilder, nullptr, "NM_Instantiation_PN1", &nmHandle, &adminData);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::NmInstantiation>> nmInstantiation = {nmInstantiation1};
    // Create Machine
    flatbuffers::Offset<STMFlatBuffer::Machine> machine1 =
        STMFlatBuffer::CreateMachineDirect(m_flatBufBuilder, nullptr, "Machine1", &nmInstantiation);
    const std::vector<flatbuffers::Offset<STMFlatBuffer::Machine>> machines = {machine1};
    // Create STM Ecucfg
    m_stmEcucfg = STMFlatBuffer::CreateSTMEcuCfgDirect(m_flatBufBuilder, "STM", 0, 0, &machines, nullptr, nullptr,
                                                       nullptr, nullptr, nullptr, nullptr, nullptr);

    m_flatBufBuilder.Finish(m_stmEcucfg);

    std::shared_ptr<std::array<uint8_t, 3600>> buffer = std::make_shared<std::array<uint8_t, 3600>>();
    std::copy(m_flatBufBuilder.GetBufferPointer(), m_flatBufBuilder.GetBufferPointer() + m_flatBufBuilder.GetSize(),
              buffer->begin());

    ara::core::Result<std::shared_ptr<void>> result_ptr = ara::core::Result<std::shared_ptr<void>>::FromValue(buffer);

    auto configmanagerPtr = std::make_shared<ecucfg::CConfigManagerProject>();

    configmanagerPtr->loadMachineInfo(STMFlatBuffer::GetSTMEcuCfg(result_ptr.Value().get()));

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "nmMappingElement pointer is null!"));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "networkTypeGid or networkHandle pointer is null."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Invalid networkHandlePath"));
    EXPECT_TRUE(configmanagerPtr->getNmConfig());
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
