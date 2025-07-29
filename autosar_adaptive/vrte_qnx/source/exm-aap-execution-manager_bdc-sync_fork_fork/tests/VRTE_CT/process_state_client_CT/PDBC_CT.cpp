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
/// @file      IProcessDataBaseStateClient_CT.cpp
/// @brief     Component test for the IProcessDataBaseStateClient.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis
//=====================================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#define private public
#define protected public
#include "exm/psc/IProcessDataBaseClient.hpp"
#include "exm/psc/ProcessDataBaseClient.hpp"
#undef private
#undef protected

#include "exm/psc/common.hpp"
#include "exm/psc/MemoryPool.hpp"

using testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;
namespace exm
{
namespace testing
{

class PDBC_CT : public ::testing::Test
{
public:
    PDBC_CT() {}

    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        exm::psc::InitPscMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::TearDownTestCase() after running the last
     * test in test case Foo.  Hence a sub-class can define its own
     * TearDownTestCase() method to shadow the one defined in the super class
     */
    static void TearDownTestCase()
    {
        exm::psc::DeInitPscMemoryPool();
    }

    void SetUp() override {}

    void TearDown() override {}

    psc::ProcessDataBaseClient processDataBaseClient;
};

TEST_F(PDBC_CT, InitSuccess)
{
    EXPECT_CALL(processDataBaseClient.m_unrecoverableStateHolder, open()).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(processDataBaseClient.m_processDatabaseMap, open()).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    // configure ARPathStruct to return
    exm::psc::ProcessDatabase* processDataBase = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDataBase);

    EXPECT_CALL(processDataBaseClient.m_processDatabaseMap, operatorArrow_()).WillRepeatedly(Return(processDataBase));
    ara::core::Result<void> retObject = processDataBaseClient.Init();
    EXPECT_TRUE(retObject.HasValue());
    delete processDataBase;
}

TEST_F(PDBC_CT, GetFunctionGroupStateIdsByNamesSuccess)
{
    // for Init call (preparation)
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

    EXPECT_CALL(processDataBaseClient.m_unrecoverableStateHolder, open()).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(processDataBaseClient.m_processDatabaseMap, open()).WillOnce(Return(pipc_sa::ReturnCode::kOk));

    EXPECT_CALL(processDataBaseClient.m_processDatabaseMap, operatorArrow_()).WillRepeatedly(Return(processDatabaseMap));

    processDataBaseClient.Init();
    EXPECT_EQ(
            processDataBaseClient.m_FunctionGroupStateToIdMappings.at("xaap/func1"),
            static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID));
    ara::core::Vector<ara::core::String> procNames = {"xaap/func1"};

    // for GetFunctionGroupStateIdsByNames call
    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);
    EXPECT_CALL(processDataBaseClient.m_unrecoverableStateHolder, operatorArrow_()).WillOnce(Return(unrecoverableStateHolder));
    ara::core::Result<ara::core::Vector<int16_t>> funcIDs = processDataBaseClient.GetFunctionGroupStateIdsByNames(procNames);

    EXPECT_TRUE(funcIDs.HasValue());
    EXPECT_EQ(funcIDs.Value()[0], static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID));
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

TEST_F(PDBC_CT, GetProcessIdsByNamesSuccess)
{
    // for Init call (preparation)
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);

    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_processArPath.begin(), f_processArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_processId));
    processDatabaseMap->setProc(0, prodStruct);

    EXPECT_CALL(processDataBaseClient.m_unrecoverableStateHolder, open()).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(processDataBaseClient.m_processDatabaseMap, open()).WillOnce(Return(pipc_sa::ReturnCode::kOk));

    EXPECT_CALL(processDataBaseClient.m_processDatabaseMap, operatorArrow_()).WillRepeatedly(Return(processDatabaseMap));
    processDataBaseClient.Init();
    EXPECT_EQ(processDataBaseClient.m_ProcessToIdMappings.at("xaap/proc1"), static_cast<int16_t>(exm::AppInstId::FIRST_VALID_ID));

    // for GetProcessIdsByNames call
    ara::core::Vector<ara::core::String> procNames = {"xaap/proc1"};

    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);

    EXPECT_CALL(processDataBaseClient.m_unrecoverableStateHolder, operatorArrow_()).WillOnce(Return(unrecoverableStateHolder));
    ara::core::Result<ara::core::Vector<int16_t>> procIDs = processDataBaseClient.GetProcessIdsByNames(procNames);

    EXPECT_TRUE(procIDs.HasValue());
    EXPECT_EQ(procIDs.Value()[0], static_cast<int16_t>(exm::AppInstId::FIRST_VALID_ID));
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

TEST_F(PDBC_CT, GetIdByProcessSuccess)
{
    // for Init call (preparation)
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);

    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_processArPath.begin(), f_processArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_processId));
    processDatabaseMap->setProc(0, prodStruct);

    EXPECT_CALL(processDataBaseClient.m_unrecoverableStateHolder, open()).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(processDataBaseClient.m_processDatabaseMap, open()).WillOnce(Return(pipc_sa::ReturnCode::kOk));

    EXPECT_CALL(processDataBaseClient.m_processDatabaseMap, operatorArrow_()).WillRepeatedly(Return(processDatabaseMap));
    processDataBaseClient.Init();
    EXPECT_EQ(processDataBaseClient.m_ProcessToIdMappings.at("xaap/proc1"), static_cast<int16_t>(exm::AppInstId::FIRST_VALID_ID));

    // for GetIdByProcess call
    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);

    EXPECT_CALL(processDataBaseClient.m_unrecoverableStateHolder, operatorArrow_()).WillOnce(Return(unrecoverableStateHolder));
    EXPECT_EQ(processDataBaseClient.GetIdByProcess("xaap/proc1"), static_cast<int16_t>(exm::AppInstId::FIRST_VALID_ID));
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

} // namespace testing
} // namespace exm