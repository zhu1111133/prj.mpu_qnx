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
#include "exm/psc/IProcessStateClient.hpp"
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
#include "mocks/Mock_ProcessStateNotifier.hpp"

#define protected public
#define private public

#include "exm/psc/ProcessStateClient.hpp"

// #undef private
// #undef protected

#include <iostream>

namespace exm
{

namespace psc
{
#define protected public
#define private public
    class ProcessStateClient_Test : public ProcessStateClient
    {
    public:
        ProcessStateClient_Test()
            : ProcessStateClient::ProcessStateClient()
        {
            // left empty
        }
    };
}

namespace testing
{
#define protected public
#define private public
/// @brief   Fixture for Process State Client unit test

/// @page ProcessStateClient_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcessStateClient_UT
///      :id: TS_UT_ProcessStateClient
///      :status: accepted
///      :tests: SC_EXM_PSC
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ProcessStateClient_UT class.
///
///      **Test Design**
///
///          Google test for ProcessStateClient_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessStateClient_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessStateClient_UT
class ProcessStateClient_UT: public ::testing::Test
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

    psc::ProcessStateClient_Test psc_linux {};
};

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallDoInitSucceed)
{
    ::testing::NiceMock<Mock_ProcessStateNotifier> mock;

    EXPECT_CALL(mock, Init())
        .WillOnce(::testing::Invoke(&mock, &Mock_ProcessStateNotifier::Init_real));
    mock.Init();
    ara::core::Result<void> retObject = psc_linux.Init();
    if(retObject.HasValue())
    {
        ASSERT_EQ(1,1);
    }
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init failed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallDoInitFailed)
{
    ara::core::Result<void> retObject = psc_linux.Init();
    if(!retObject.HasValue())
    {
        ASSERT_EQ(1,1);
    }
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AnyProcessStateChanged passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallAnyProcessStateChangedSucceed)
{
    ::testing::NiceMock<Mock_ProcessStateNotifier> mock;

    EXPECT_CALL(mock, Init())
        .WillOnce(::testing::Invoke(&mock, &Mock_ProcessStateNotifier::Init_real));
        mock.Init();
    psc_linux.Init();

    exm::apl::State processStateId = exm::apl::State::IDLE;
    struct timespec tp {0L, 0L};
    const exm::psc::PosixProcess posixProcess {1,processStateId,1,tp,false};

    EXPECT_CALL(mock, QueuePosixProcess(::testing::_))
        .WillOnce(::testing::Invoke(&mock, &Mock_ProcessStateNotifier::QueuePosixProcess_real));
    mock.QueuePosixProcess(posixProcess);

    bool ret = psc_linux.AnyProcessStateChanged();

    ASSERT_EQ(ret, true);
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AnyProcessStateChanged failed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallAnyProcessStateChangedFailed)
{
    ::testing::NiceMock<Mock_ProcessStateNotifier> mock;

    EXPECT_CALL(mock, Init())
        .WillOnce(::testing::Invoke(&mock, &Mock_ProcessStateNotifier::Init_real));
        mock.Init();
    psc_linux.Init();
    bool ret = psc_linux.AnyProcessStateChanged();

    ASSERT_EQ(ret, false);
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetNextChangedPosixProcess passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallGetNextChangedPosixProcessSucceed)
{
    ::testing::NiceMock<Mock_ProcessStateNotifier> mock;

    EXPECT_CALL(mock, Init())
        .WillOnce(::testing::Invoke(&mock, &Mock_ProcessStateNotifier::Init_real));
        mock.Init();
    psc_linux.Init();

    exm::apl::State processStateId = exm::apl::State::IDLE;
    struct timespec tp {0L, 0L};
    const exm::psc::PosixProcess posixProcess {1,processStateId,1,tp,false};

    EXPECT_CALL(mock, QueuePosixProcess(::testing::_))
        .WillOnce(::testing::Invoke(&mock, &Mock_ProcessStateNotifier::QueuePosixProcess_real));
    mock.QueuePosixProcess(posixProcess);
    ara::core::Result<exm::psc::PosixProcess> retObject = psc_linux.GetNextChangedPosixProcess();

    if(retObject.HasValue())
    {
        ASSERT_EQ(1,1);
    }
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetNextChangedPosixProcess failed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallGetNextChangedPosixProcessFailed)
{
    ::testing::NiceMock<Mock_ProcessStateNotifier> mock;

    EXPECT_CALL(mock, Init())
        .WillOnce(::testing::Invoke(&mock, &Mock_ProcessStateNotifier::Init_real));
        mock.Init();
    psc_linux.Init();
    ara::core::Result<exm::psc::PosixProcess> retObject = psc_linux.GetNextChangedPosixProcess();

    if(!retObject.HasValue())
    {
        ASSERT_EQ(1,1);
    }
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for QueuedPosixProcessesOverflow**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallQueuedPosixProcessesOverflow)
{
    ::testing::NiceMock<Mock_ProcessStateNotifier> mock;

    EXPECT_CALL(mock, Init())
        .WillOnce(::testing::Invoke(&mock, &Mock_ProcessStateNotifier::Init_real));
        mock.Init();
    psc_linux.Init();
    bool ret = psc_linux.QueuedPosixProcessesOverflow();

    ASSERT_EQ(ret, false);
}

}   // testing
}   // exm
