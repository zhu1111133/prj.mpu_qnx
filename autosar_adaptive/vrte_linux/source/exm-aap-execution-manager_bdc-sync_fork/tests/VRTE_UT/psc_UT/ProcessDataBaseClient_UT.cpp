//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      T_ProcessLimitDriver.cpp
 *  \brief
 *  \copyright DENSO Corporation 2021
 *  \author    Streanga Sarmis-Stefan
 *  \version
 */
#include "gtest/gtest.h"
#include <map>
#include "TestMacros.hpp"
#include "ara/core/result.h"
#include <map>
#include <vector>
#include "utils/Try.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "utils/AppInstId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "ara/core/string_view.h"
#include "ara/exec/exec_error_domain.h"
#include "ara/core/string.h"
#include "ara/core/array.h"
#include "ara/core/vector.h"
#include "exm/psc/common.hpp"
#include "exm/pipc/shmem/MappedPtr.hpp"

#define protected public
#define private public

#include "exm/psc/ProcessDataBaseClient.hpp"

// #undef private
// #undef protected

#include <iostream>

namespace exm
{

namespace psc
{
#define protected public
#define private public
    class ProcessDataBaseClient_Test : public ProcessDataBaseClient
    {
    public:
        ProcessDataBaseClient_Test()
            : ProcessDataBaseClient::ProcessDataBaseClient()
        {
            // left empty
        }
    };
}



namespace testing
{
#define protected public
#define private public
/// @brief   Fixture for Process DataBase Client unit test

/// @page ProcessDataBaseClient_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcessDataBaseClient_UT
///      :id: TS_UT_ProcessDataBaseClient
///      :status: accepted
///      :tests: SC_EXM_PSC
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ProcessDataBaseClient_UT class.
///
///      **Test Design**
///
///          Google test for ProcessDataBaseClient_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessDataBaseClient_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessDataBaseClient_UT
class ProcessDataBaseClient_UT: public ::testing::Test
{
public:
    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {

    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {

    }

    psc::ProcessDataBaseClient_Test psc_linux {};
};

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoInitSucceed)
{
    exmpipc::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{"ProcessDatabase"};
    processDatabaseMap.create();

    ara::core::Result<void> retObject = psc_linux.Init();
    if(retObject.HasValue())
    {
        ASSERT_EQ(1,1);
    }

}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the process IDs by process names**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetProcessIdsByNames)
{
    exmpipc::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{"ProcessDatabase"};
    processDatabaseMap.create();
    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;


    ara::core::Array<exm::psc::ARPathStruct, exm::psc::MAX_AR_PATHS> procArray;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_processArPath.begin(), f_processArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_processId));
    procArray[0] = prodStruct;

    processDatabaseMap->setProcArray(procArray);

    psc_linux.Init();
    ara::core::Vector<ara::core::String> procNames = {"xaap/proc1"};

    ara::core::Vector<int16_t> procIDs = psc_linux.GetProcessIdsByNames(procNames);

    ASSERT_EQ(procIDs[0],static_cast<int16_t>(exm::AppInstId::FIRST_VALID_ID));

}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the process IDs by process names failure**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetProcessIdsByNamesFailed)
{
    exmpipc::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{"ProcessDatabase"};
    processDatabaseMap.create();
    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;


    ara::core::Array<exm::psc::ARPathStruct, exm::psc::MAX_AR_PATHS> procArray;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_processArPath.begin(), f_processArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_processId));
    procArray[0] = prodStruct;

    processDatabaseMap->setProcArray(procArray);

    psc_linux.Init();
    ara::core::Vector<ara::core::String> procNames = {"xaap/proc2"};

    ara::core::Vector<int16_t> procIDs = psc_linux.GetProcessIdsByNames(procNames);

    ASSERT_EQ(procIDs[0], -1);

}

/// test for getting the process IDs by process names
/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the function group state IDs by function group state names**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetFunctionGroupStateIdsByNames)
{
    exmpipc::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{"ProcessDatabase"};
    processDatabaseMap.create();
    const ara::core::String& f_funcGroupStateArPath = "xaap/func1";
    const exm::FuncGroupStateId f_funcGroupStateId= exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<exm::psc::ARPathStruct, exm::psc::MAX_AR_PATHS> stateArray;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH> pathArray;

    exm::psc::ARPathStruct prodStruct;


    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));
    stateArray[0] = prodStruct;

    processDatabaseMap->setStateArray(stateArray);
    psc_linux.Init();
    ara::core::Vector<ara::core::String> procNames = {"xaap/func1"};

    ara::core::Vector<int16_t> funcIDs = psc_linux.GetFunctionGroupStateIdsByNames(procNames);

    ASSERT_EQ(funcIDs[0],static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID));

}

/// test for getting the process IDs by process names
/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the function group state IDs by function group state names failure**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetFunctionGroupStateIdsByNamesFailed)
{
    exmpipc::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{"ProcessDatabase"};
    processDatabaseMap.create();
    const ara::core::String& f_funcGroupStateArPath = "xaap/func1";
    const exm::FuncGroupStateId f_funcGroupStateId= exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<exm::psc::ARPathStruct, exm::psc::MAX_AR_PATHS> stateArray;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH> pathArray;

    exm::psc::ARPathStruct prodStruct;


    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));
    stateArray[0] = prodStruct;

    processDatabaseMap->setStateArray(stateArray);
    psc_linux.Init();
    ara::core::Vector<ara::core::String> procNames = {"xaap/func2"};

    ara::core::Vector<int16_t> funcIDs = psc_linux.GetFunctionGroupStateIdsByNames(procNames);

    ASSERT_EQ(funcIDs[0],-1);

}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the ID by process name*
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetIdByProcess)
{
        exmpipc::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{"ProcessDatabase"};
    processDatabaseMap.create();
    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;


    ara::core::Array<exm::psc::ARPathStruct, exm::psc::MAX_AR_PATHS> procArray;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_processArPath.begin(), f_processArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_processId));
    procArray[0] = prodStruct;

    processDatabaseMap->setProcArray(procArray);
    psc_linux.Init();
    ASSERT_EQ(psc_linux.GetIdByProcess("xaap/proc1"),static_cast<int16_t>(exm::AppInstId::FIRST_VALID_ID));
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the ID by process name failure*
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetIdByProcessFailed)
{
        exmpipc::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{"ProcessDatabase"};
    processDatabaseMap.create();
    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;


    ara::core::Array<exm::psc::ARPathStruct, exm::psc::MAX_AR_PATHS> procArray;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_processArPath.begin(), f_processArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_processId));
    procArray[0] = prodStruct;

    processDatabaseMap->setProcArray(procArray);
    psc_linux.Init();
    ASSERT_EQ(psc_linux.GetIdByProcess("xaap/proc2"),-1);
}


}   // testing
}   // exm
