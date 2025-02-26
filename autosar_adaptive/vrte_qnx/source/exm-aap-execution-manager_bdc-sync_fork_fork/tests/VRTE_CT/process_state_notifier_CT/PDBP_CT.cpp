//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      IProcessDataBaseProvider_CT.cpp
/// @brief     Component test for the IProcessDataBaseProvider.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Riho Miyake
//=====================================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "pipc_sa/shmem/MappedPtr.hpp"
#define private public
#define protected public
#include "cfgldr/ConfigLoader.hpp"
#include "IProcessDataBaseProvider.hpp"
#include "ProcessDataBaseProvider.hpp"
#undef private
#undef protected

// #include "exm/psc/MemoryPool.hpp"
#include "ara/core/initialization.h"
#include "utils/DaemonMemoryPool.hpp"
#include "mocks/Mock_IConfigLoaderDriver.hpp"
#include "mocks/Mock_IFunctionDependencies.hpp"
#include "mocks/Mock_IMutex.hpp"
#include "mocks/Mock_InstanceIf.hpp"

using testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;

namespace exm
{
namespace testing
{

class PDBP_CT : public ::testing::Test
{
public:
    PDBP_CT() {}

    void SetUp() override {}

    void TearDown() override {}

    static void SetUpTestSuite()
    {
        exm::utils::InitDaemonMemoryPool();
    }

    static void TearDownTestSuite()
    {
        exm::utils::DeInitDaemonMemoryPool();
    }
};

TEST_F(PDBP_CT, InitAndCleanProcessDataBaseAndWriteProcessDataBaseSuccess)
{
    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    // Create ConfigLoader (Call ProcessDataBaseProvider::Init)
    EXPECT_CALL(ecucfg, UnLoadConfiguration()).Times(1);
    EXPECT_CALL(ecucfg, LoadConfiguration()).Times(1);
    EXPECT_CALL(pdbp.m_ProcessDatabaseMap, create(_)).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    // ________________________method to be tested________________________
    // ConfigLoader::ConfigLoader -> ProcessDataBaseProvider::Init
    cfgldr::ConfigLoader cfgldr(mfe, ecucfg, pdbp);

    // for Configure (Call ProcessDataBaseProvider::CleanProcessDataBase, WriteProcessDataBase)
    EXPECT_CALL(ecucfg, isOperational()).Times(1).WillOnce(Return(true));

    // for Configure/ConfigureFuncGroups
    cfgldr::IConfigLoaderDriver::AutosarArPath arPathAu1;
    cfgldr::IConfigLoaderDriver::FGsArPathList arPathFGs;
    exm::cfgldr::IConfigLoaderDriver::FGSsArPathList arPathFGSs;
    ASSERT_EQ(arPathAu1.TrySetNonEmptyStr("NAME1"), StdReturnType::OK);
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    EXPECT_CALL(ecucfg, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));
    uint32_t fgIdListSize = 1U;

    // for Configure/ConfigureFuncGroups/ConfigureFuncGroup
    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    // for Configure/ConfigureFuncGroups/ConfigureFuncGroup/ConfigureFuncGroupState
    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));
    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    // for Configure/ConfigureFuncGroups/RemoveSurplusStates
    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(mfe, GetListOfFuncGroupStateIds(::testing::_, ::testing::_, ::testing::_, utils::MAX_FUNC_GROUP_STATE_PER_FG))
            .WillOnce(::testing::DoAll(::testing::SetArgPointee<2>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    // for Configure/ConfigureFuncGroups/RemoveSurplusStates/IsStateNameInConfigurationFuncGroup
    EXPECT_CALL(ecucfg, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    // for Configure/ConfigureFuncGroups/RemoveSurplusStates
    EXPECT_CALL(mfe, FuncGroupState_Remove(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    // for Configure/ConfigureProcesses
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> shortNames;
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    ASSERT_EQ(shortName.TrySetNonEmptyStr("NAME1"), StdReturnType::OK);
    ASSERT_EQ(shortNames.Push_back(shortName), true);
    EXPECT_CALL(ecucfg, getProcessShortnames(::testing::_))
            .WillOnce(DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);
    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    // for Configure/ConfigureProcesses/CreateProcess
    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).Times(1).WillOnce(::testing::Return(nullptr));
    exm::cfgldr::ProcessConfig configObj;
    configObj.reportsProcessState = true;
    configObj.isOneShot = false;
    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(configObj), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::Return(StdReturnType::OK));

    // for WriteProcessDataBase
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);

    const ara::core::String& f_funcGroupStateArPath = "xaap/func1";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));
    processDatabaseMap->setState(0, prodStruct);

    EXPECT_CALL(pdbp.m_ProcessDatabaseMap, operatorArrow_()).WillRepeatedly(Return(processDatabaseMap));
    // ________________________method to be tested________________________
    // ConfigLoader::Configure -> ProcessDataBaseProvider::CleanProcessDataBase, ProcessDataBaseProvider::WriteProcessDataBase
    ASSERT_EQ(cfgldr.Configure(), StdReturnType::OK);
    delete processDatabaseMap;
}

TEST_F(PDBP_CT, AppendProcessWithIdSuccess)
{
    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    EXPECT_CALL(ecucfg, UnLoadConfiguration()).Times(1);
    EXPECT_CALL(ecucfg, LoadConfiguration()).Times(1);
    EXPECT_CALL(pdbp.m_ProcessDatabaseMap, create(_)).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    cfgldr::ConfigLoader cfgldr(mfe, ecucfg, pdbp);

    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> shortNames;
    ASSERT_EQ(shortName.TrySetNonEmptyStr("Name"), StdReturnType::OK);
    ASSERT_EQ(shortNames.Push_back(shortName), true);
    bool needsConfiguring = false;

    ldr::Instance ldrInstance;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);
    exm::cfgldr::ProcessConfig configObj;
    configObj.reportsProcessState = true;
    configObj.isOneShot = false;

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(configObj), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<2>(configObj), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, reloadregisterInstance(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(0));
    cfgldr::IConfigLoaderDriver::AutosarArPath arPathAu1;
    ASSERT_EQ(arPathAu1.TrySetNonEmptyStr("NAME"), StdReturnType::OK);
    EXPECT_CALL(ecucfg, getProcessArPath(::testing::_, ::testing::_))
            .WillOnce(DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppIDByName(::testing::_)).Times(1).WillOnce(::testing::Return(AppInstId::FIRST_VALID_ID));
    // ________________________method to be tested________________________
    // ConfigLoader::CreateProcess -> ProcessDataBaseProvider::AppendProcessWithId
    ASSERT_EQ(cfgldr.CreateProcess(shortName, needsConfiguring), StdReturnType::OK);
    ASSERT_TRUE(needsConfiguring);
}

TEST_F(PDBP_CT, AppendFuncGroupStateWithIdSuccess)
{

    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;

    EXPECT_CALL(ecucfg, UnLoadConfiguration()).Times(1);
    EXPECT_CALL(ecucfg, LoadConfiguration()).Times(1);
    EXPECT_CALL(pdbp.m_ProcessDatabaseMap, create(_)).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    cfgldr::ConfigLoader cfgldr(mfe, ecucfg, pdbp);

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    cfgldr::IConfigLoaderDriver::AutosarArPath arPathAu1;
    ASSERT_EQ(arPathAu1.TrySetNonEmptyStr("NAME"), StdReturnType::OK);

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(DoAll(SetArgReferee<2>(arPathAu1), ::testing::Return(StdReturnType::OK)));
    // ________________________method to be tested________________________
    // ConfigLoader::ConfigureFuncGroupState -> ProcessDataBaseProvider::AppendFuncGroupStateWithId
    ASSERT_EQ(cfgldr.ConfigureFuncGroupState(FuncGroupId::FIRST_VALID_ID, arPathAu1), StdReturnType::OK);
}
} // namespace testing
} // namespace exm