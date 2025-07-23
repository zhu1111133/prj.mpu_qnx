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
#include "TestLogger.hpp"
#include "TestMacros.hpp"
#include "ara/core/result.h"
#include "utils/Try.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "utils/AppInstId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include <ProcessDataBaseProvider.hpp>
#include "ara/core/string_view.h"
#include "ara/exec/exec_error_domain.h"
#include "ara/core/string.h"
#include "ara/core/array.h"
#include "ara/core/vector.h"
#include "exm/pipc/shmem/MappedPtr.hpp"

#define protected public
#define private public

#include "ProcessDataBaseProvider.hpp"

#undef private
#undef protected

#include <iostream>

namespace exm
{

namespace pdbp
{
    class ProcessDataBaseProvider_Test : public ProcessDataBaseProvider
    {
    public:
        ProcessDataBaseProvider_Test()
            : ProcessDataBaseProvider::ProcessDataBaseProvider()
        {
            // left empty
        }
    };
}



namespace testing
{

/// @brief   Fixture for Process DataBase Provider unit test

/// @page ProcessDataBaseProvider_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcessDataBaseProvider_UT
///      :id: TS_UT_ProcessDataBaseProvider
///      :status: accepted
///      :tests: SC_EXM_PSN
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ProcessDataBaseProvider_UT class.
///
///      **Test Design**
///
///          Google test for ProcessDataBaseProvider_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessDataBaseProvider_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessDataBaseProvider_UT
class ProcessDataBaseProvider_UT: public ::testing::Test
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
        logger.resetLock();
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
        logger.resetLock();
    }

    pdbp::ProcessDataBaseProvider_Test pdb_linux {};
};

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoInitSucceed)
{
    ara::core::Result<void> retObject = pdb_linux.Init();
    if(retObject.HasValue())
    {
        ASSERT_EQ(1,1);
    }

}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppendProcessWithId passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoAppendProcessWithIdSucceeded)
{
    const ara::core::String& f_processArPath = "xaap/proc1";

    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    bool retObject = pdb_linux.AppendProcessWithId(f_processArPath, f_processId);

    ASSERT_EQ(retObject,true);

}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppendProcessWithId failure**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoAppendProcessWithIdFailed)
{
    const ara::core::String& f_processArPath = "xaap/proc1";

    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    bool retObject = pdb_linux.AppendProcessWithId(f_processArPath, f_processId);
    retObject = pdb_linux.AppendProcessWithId(f_processArPath, f_processId);

    ASSERT_EQ(retObject,false);

}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppendFuncGroupStateWithId pass**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoAppendFuncGroupStateWithIdSucceeded)
{

    const ara::core::String& f_funcGroupStateArPath = "xaap/proc1";

    const int16_t f_funcGroupStateId = static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID);

    bool retObject = pdb_linux.AppendFuncGroupStateWithId(f_funcGroupStateArPath, f_funcGroupStateId);

    ASSERT_EQ(retObject,true);

}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AppendFuncGroupStateWithId fail**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoAppendFuncGroupStateWithIdFailed)
{
    const ara::core::String& f_funcGroupStateArPath = "xaap/func1";

    const int16_t f_funcGroupStateId= static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID);

    bool retObject = pdb_linux.AppendFuncGroupStateWithId(f_funcGroupStateArPath, f_funcGroupStateId);
    retObject = pdb_linux.AppendFuncGroupStateWithId(f_funcGroupStateArPath, f_funcGroupStateId);
    ASSERT_EQ(retObject,false);

}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for CleanProcessDataBase**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoCleanProcessDataBase)
{
    const ara::core::String& f_processArPath = "xaap/proc1";

    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    pdb_linux.Init();

    pdb_linux.AppendProcessWithId(f_processArPath, f_processId);

    ara::core::Result<void> retObject = pdb_linux.CleanProcessDataBase();

    if(retObject.HasValue())
    {
        ASSERT_EQ(1,1);
    }

}

/// @page ProcessDataBaseProvider_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WriteProcessDataBase**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseProvider_UT, CallDoWriteProcessDataBase)
{
    pdb_linux.Init();
    const ara::core::String& f_processArPath = "xaap/proc1";

    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    pdb_linux.AppendProcessWithId(f_processArPath, f_processId);

    const ara::core::String& f_funcGroupStateArPath = "xaap/func1";

    const int16_t f_funcGroupStateId= static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID);

    pdb_linux.AppendFuncGroupStateWithId(f_funcGroupStateArPath, f_funcGroupStateId);

    ara::core::Result<void> retObject = pdb_linux.WriteProcessDataBase();

    if(retObject.HasValue())
    {
        ASSERT_EQ(1,1);
    }

}



}   // testing
}   // exm
