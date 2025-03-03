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
/// @file      APL_Timeout_UT.cpp
/// @brief     Unit tests for the Timeout class
/// @author    Denis Gurita
//====================================================================================

#include "apl/Timeout.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "gtest/gtest.h"

namespace exm
{
namespace testing
{
using ::testing::DoAll;
/// @brief Fixture for apl/Timeout Unit Test Cases

/// @page APL_Timeout_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APL_Timeout_UT
///      :id: TS_UT_APL_Timeout
///      :status: accepted
///      :tests: SC_EXM_APL
///      :tags:
///         no_test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the starting and ending of the process.
///
///      **Test Design**
///
///         Google test with individual instances of the apl::Timeout object in each test.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: APL_Timeout_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for InitializeFails**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, InitializeFails)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;

    EXPECT_CALL(server_mock, GetNew(::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<0>(&timeout_mock), ::testing::Return(StdReturnType::FATAL_ERROR)));

    apl::Timeout timeout;
    timeout.SetReportingFlag(false);

    ASSERT_NE(timeout.Initialize(server_mock), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for StartStartingFails**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, StartStartingFails)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = true;

    EXPECT_CALL(server_mock, GetNew(::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull()))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);
    ASSERT_NE(timeout.Start_StartingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for StartStoppingFails**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, StartStoppingFails)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = true;

    EXPECT_CALL(server_mock, GetNew(::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull()))
            .Times(1)
            .WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);
    ASSERT_NE(timeout.Start_StoppingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for CancelFails**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, CancelFails)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = true;

    EXPECT_CALL(server_mock, GetNew(::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, Cancel()).Times(1).WillRepeatedly(::testing::Return(StdReturnType::FATAL_ERROR));

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);

    ASSERT_EQ(timeout.Start_StartingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);

    ASSERT_NE(timeout.Cancel(), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for InitializeStartStartingAndCancelReportingProcess**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, InitializeStartStartingAndCancelReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = true;

    EXPECT_CALL(server_mock, GetNew(::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, Cancel()).Times(1);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);

    // re-call it to chekc that GetNew() won't be called
    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);

    ////// start starting and cancel ///////////////////
    ASSERT_EQ(timeout.Start_StartingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);

    ASSERT_EQ(timeout.Cancel(), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for InitializeStartStartingAndCancelNonReportingProcess**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, InitializeStartStartingAndCancelNonReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = false;

    EXPECT_CALL(server_mock, GetNew(::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull())).Times(0);
    EXPECT_CALL(timeout_mock, Cancel()).Times(0);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);

    // re-call it to chekc that GetNew() won't be called
    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);

    ASSERT_EQ(timeout.Start_StartingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);

    ASSERT_EQ(timeout.Cancel(), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for InitializeStartStoppingAndCancelReportingProcess**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, InitializeStartStoppingAndCancelReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = true;

    EXPECT_CALL(server_mock, GetNew(::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, Cancel()).Times(1);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);

    // re-call it to chekc that GetNew() won't be called
    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);

    ////// start starting and cancel ///////////////////
    ASSERT_EQ(timeout.Start_StoppingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);

    ASSERT_EQ(timeout.Cancel(), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for InitializeStartStoppingAndCancelNonReportingProcess**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, InitializeStartStoppingAndCancelNonReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = false;

    EXPECT_CALL(server_mock, GetNew(::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, Cancel()).Times(1);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);

    // re-call it to chekc that GetNew() won't be called
    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);

    ASSERT_EQ(timeout.Start_StoppingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);

    ASSERT_EQ(timeout.Cancel(), StdReturnType::OK);
}

/// @page APL_Timeout_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for InitializeStartStoppingAndExpireReportingProcess**
///
/// @endverbatim
/// @}
TEST(APL_Timeout_UT, InitializeStartStoppingAndExpireReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool isReporting = true;

    EXPECT_CALL(server_mock, GetNew(::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<0>(&timeout_mock), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(timeout_mock, Start(::testing::Ne(0), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, Cancel()).Times(0);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);
    timeout.SetReportingFlag(isReporting);

    // re-call it to chekc that GetNew() won't be called
    ASSERT_EQ(timeout.Initialize(server_mock), StdReturnType::OK);

    ////// start starting and cancel ///////////////////
    ASSERT_EQ(timeout.Start_StoppingTimeout(10, notif_mock, static_cast<void*>(&x)), StdReturnType::OK);

    timeout.TimeoutExpired();

    ASSERT_EQ(timeout.Cancel(), StdReturnType::OK);
}
} // namespace testing
} // namespace exm