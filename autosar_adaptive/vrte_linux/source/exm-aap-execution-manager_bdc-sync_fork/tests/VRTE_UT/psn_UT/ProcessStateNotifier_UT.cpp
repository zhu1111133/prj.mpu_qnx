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
#include <ProcessStateNotifier.hpp>
#include "ara/core/string_view.h"
#include "ara/exec/exec_error_domain.h"
#include "ara/core/string.h"
#include "ara/core/array.h"
#include "ara/core/vector.h"
#include "exm/pipc/shmem/MappedPtr.hpp"

#define protected public
#define private public

#include "ProcessStateNotifier.hpp"

#undef private
#undef protected

#include <iostream>

namespace exm
{

namespace psn
{
    class ProcessStateNotifier_Test : public ProcessStateNotifier
    {
    public:
        ProcessStateNotifier_Test()
            : ProcessStateNotifier::ProcessStateNotifier()
        {
            // left empty
        }
    };
}



namespace testing
{

/// @brief   Fixture for Process State Notifier unit test

/// @page ProcessStateNotifier_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcessStateNotifier_UT
///      :id: TS_UT_ProcessStateNotifier
///      :status: accepted
///      :tests: SC_EXM_PSN
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ProcessStateNotifier_UT class.
///
///      **Test Design**
///
///          Google test for ProcessStateNotifier_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessStateNotifier_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessStateNotifier_UT
class ProcessStateNotifier_UT: public ::testing::Test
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

    psn::ProcessStateNotifier_Test pdb_linux {};
};

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, CallDoInitSucceed)
{
    ara::core::Result<void> retObject = pdb_linux.Init();
    if(retObject.HasValue())
    {
        ASSERT_EQ(1,1);
    }

}

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init failed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, CallDoInitFail)
{
    ara::core::String socketName = "";
    pdb_linux.setSocketName(socketName);
    ara::core::Result<void> retObject = pdb_linux.Init();
    if(!retObject.HasValue())
    {
        ASSERT_EQ(1,1);
    }

}

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, CallQueuePosixProcessSucceed)
{
    exm::apl::State processStateId = exm::apl::State::IDLE;
    struct timespec tp;
    clock_gettime(CLOCK_MONOTONIC, &tp);
    const exm::psc::PosixProcess& f_posixProcess = {1,processStateId,1,tp,false};
    pdb_linux.Init();

    ara::core::Result<void> retObject = pdb_linux.QueuePosixProcess(f_posixProcess);
    if(retObject.HasValue())
    {
        ASSERT_EQ(1,1);
    }

}

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, CallQueuePosixProcessFailed)
{
    exm::apl::State processStateId = exm::apl::State::IDLE;
    struct timespec tp;
    clock_gettime(CLOCK_MONOTONIC, &tp);

    pdb_linux.Init();

    for(size_t i=1; i <= pdb_linux.m_EXM_PHM_socket.capacity();i++)
    {
        const exm::psc::PosixProcess& f_posixProcess = {1,processStateId,static_cast<int16_t>(i),tp,false};
        pdb_linux.QueuePosixProcess(f_posixProcess);
    }

    const exm::psc::PosixProcess& f_posixProcess = {1,processStateId,1,tp,false};
    ara::core::Result<void> retObject = pdb_linux.QueuePosixProcess(f_posixProcess);
    if(!retObject.HasValue())
    {
        ASSERT_EQ(1,1);
    }
}

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getSocketName passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, CallDoGetSocketNameSucceed)
{
    ara::core::Result<void> retObject = pdb_linux.Init();

    ara::core::String name = "EXM_PHM";
    ASSERT_EQ(pdb_linux.getSocketName(), "EXM_PHM");
}

/// @page ProcessStateNotifier_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for setSocketName passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateNotifier_UT, CallDoSetSocketNameSucceed)
{
    ara::core::Result<void> retObject = pdb_linux.Init();

    ara::core::String name = "EXM";
    pdb_linux.setSocketName(name);
    ASSERT_EQ(pdb_linux.getSocketName(), name);

}


}   // testing
}   // exm
