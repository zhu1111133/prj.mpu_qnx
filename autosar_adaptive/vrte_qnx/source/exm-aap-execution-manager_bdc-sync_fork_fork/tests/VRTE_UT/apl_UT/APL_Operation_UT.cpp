//-----------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      APL_Operation_UT.cpp
/// @brief     Unit tests for the ApplicationLauncher class
/// @author    Denis Gurita
//====================================================================================


#include "gtest/gtest.h"

#define private public
#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "apl/Operation.hpp" // unit under test
#undef private
#include "../../../deliverables/src/app_launcher/src/Notifiers.hpp"
#include "../../common/gmock_extra_action.hpp"
#include "mocks/Mock_IAppInstanceLauncherNotificator.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "utils/AppInstStatus.hpp"
#include "utils/Time.hpp"
#include "../../common/function_replacement/Time.hpp"

namespace exm
{
namespace testing
{
using ::testing::DoAll;
/// @brief Fixture for APL_Operation_UT

/// @page APL_Operation_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: APL_Operation_UT
///      :id: TS_UT_APL_Operation
///      :status: accepted
///      :tests: SC_EXM_APL
///      :tags:
///         test_equi_class,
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
///         This unit test case is to verify the process operations based on the timeout.
///
///      **Test Design**
///
///         Google test with mocked interfaces for APL_Operation_UT class.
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
///      .. doxygenpage:: APL_Operation_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    APL_Operation_UT
class APL_Operation_UT : public ::testing::Test
{
public:
    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp() {}

    /*! \brief Verify and clear all mock expectations
     *
     *  \return void
     */
    void VerifyAndClearAllExpectations()
    {
        ::testing::Mock::VerifyAndClearExpectations(&timeoutServer);
        ::testing::Mock::VerifyAndClearExpectations(&timeout);
        ::testing::Mock::VerifyAndClearExpectations(&timeout_notificator);
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     */

    virtual void TearDown() {}

    /*! \brief ITimeoutServer Interface Mock */

    ::testing::NiceMock<Mock_ITimeoutServer> timeoutServer;
    ::testing::NiceMock<Mock_ITimeout> timeout;

    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notificator;

    exm::apl::Operation op; // Unit under test
    const AppInstId appid = static_cast<AppInstId>(100);

private:
};

/// @page APL_Operation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request StartTimeout cancel timeout failed**
///
/// @endverbatim
/// @}
TEST_F(APL_Operation_UT, StartTimeoutCancelTimeoutFail)
{
    // timeout Cancel fails
    StdReturnType rv = StdReturnType::OK;
    const uint32_t START_TIMEOUT = 123456;
    op.currentOpType = exm::apl::Operation::Type::STOPPING;

    exm::apl::ApplicationInstance* app_inst = nullptr;

    ON_CALL(timeoutServer, GetNew(::testing::_))
            .WillByDefault(::testing::DoAll(::testing::SetArgReferee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));

    rv = op.StartTimeout(START_TIMEOUT, timeout_notificator, app_inst);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Operation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request StartTimeout -> emulate the failure of operation start timer**
///
/// @endverbatim
/// @}
TEST_F(APL_Operation_UT, StartTimeout_OperationStartTimerFail)
{
    // timeout Cancel fails
    StdReturnType rv = StdReturnType::OK;
    const uint32_t START_TIMEOUT = 123456;
    op.currentOpType = exm::apl::Operation::Type::STOPPING;

    exm::apl::ApplicationInstance* app_inst = nullptr;

    ON_CALL(timeoutServer, GetNew(::testing::_))
            .WillByDefault(::testing::DoAll(::testing::SetArgReferee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::OK));

    FailGetTimeIn(1);
    rv = op.StartTimeout(START_TIMEOUT, timeout_notificator, app_inst);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Operation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request StartTimeout without ongoing operation**
///
/// @endverbatim
/// @}
TEST_F(APL_Operation_UT, StartTimeoutNoOperationFail)
{
    StdReturnType rv = StdReturnType::OK;
    const uint32_t START_TIMEOUT = 123456;
    op.currentOpType = exm::apl::Operation::Type::NO_OPERATION;

    exm::apl::ApplicationInstance* app_inst = nullptr;

    ON_CALL(timeoutServer, GetNew(::testing::_))
            .WillByDefault(::testing::DoAll(::testing::SetArgReferee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));

    rv = op.StartTimeout(START_TIMEOUT, timeout_notificator, app_inst);

    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Operation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request StartTimeout with invalid currernt operation type**
///
/// @endverbatim
/// @}
TEST_F(APL_Operation_UT, StartTimeoutInvlidCurrentOperationType)
{
    StdReturnType rv = StdReturnType::OK;
    const uint32_t START_TIMEOUT = 123456;
    op.currentOpType = static_cast<exm::apl::Operation::Type>(0x04); // not defined value

    exm::apl::ApplicationInstance* app_inst = nullptr;

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = op.StartTimeout(START_TIMEOUT, timeout_notificator, app_inst);

    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Operation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request operation Initialize with Invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(APL_Operation_UT, InitializeInvalidParameters)
{
    StdReturnType rv = StdReturnType::OK;

    ON_CALL(timeoutServer, GetNew(::testing::_))
            .WillByDefault(::testing::DoAll(::testing::SetArgReferee<0>(&timeout), ::testing::Return(StdReturnType::FATAL_ERROR)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Operation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request operation Cancel, emulate the operation end timer failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Operation_UT, CompleteTimeoutCancelFailed)
{
    StdReturnType rv = StdReturnType::OK;

    ON_CALL(timeoutServer, GetNew(::testing::_))
            .WillByDefault(::testing::DoAll(::testing::SetArgReferee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Notifiers notifiers(appid);
    exm::AppInstStatus status = exm::AppInstStatus::RUNNING;
    op.currentOpType = exm::apl::Operation::Type::STOPPING;
    op.timeout.is_reporting = true;
    op.timeout.timeout_active = true;
    op.timeout.skip_next_cancel = false;

    ON_CALL(timeout, Cancel()).WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));
    rv = op.Complete(notifiers, status);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Operation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request operation Cancel, emulate the operation end timer failure**
///
/// @endverbatim
/// @}
TEST_F(APL_Operation_UT, CompleteTimeout_OperationEndTimerFail)
{
    StdReturnType rv = StdReturnType::OK;

    ON_CALL(timeoutServer, GetNew(::testing::_))
            .WillByDefault(::testing::DoAll(::testing::SetArgReferee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Notifiers notifiers(appid);
    exm::AppInstStatus status = exm::AppInstStatus::RUNNING;
    op.currentOpType = exm::apl::Operation::Type::STOPPING;
    op.timeout.is_reporting = true;
    op.timeout.timeout_active = true;
    op.timeout.skip_next_cancel = false;

    FailGetTimeIn(1);
    ON_CALL(timeout, Cancel()).WillByDefault(::testing::Return(StdReturnType::OK));
    rv = op.Complete(notifiers, status);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}
/// @page APL_Operation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request operation Cancel, emulate the operation end timer Overflow**
///
/// @endverbatim
/// @}

TEST_F(APL_Operation_UT, CompleteTimeout_OperationEndTimerOverflow)
{
    StdReturnType rv = StdReturnType::OK;
    const uint32_t START_TIMEOUT = 123456;

    ON_CALL(timeoutServer, GetNew(::testing::_))
            .WillByDefault(::testing::DoAll(::testing::SetArgReferee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    exm::apl::Notifiers notifiers(appid);
    exm::AppInstStatus status = exm::AppInstStatus::RUNNING;
    op.currentOpType = exm::apl::Operation::Type::STOPPING;
    op.timeout.is_reporting = true;
    op.timeout.timeout_active = true;
    op.timeout.skip_next_cancel = false;

    exm::apl::ApplicationInstance* app_inst = nullptr;
    rv = op.StartTimeout(START_TIMEOUT, timeout_notificator, app_inst);

    ChangeGetTimeIn(1,0,1,0);
    ON_CALL(timeout, Cancel()).WillByDefault(::testing::Return(StdReturnType::OK));
    rv = op.Complete(notifiers, status);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Operation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request operation  ReInitiate with wrong parameters**
///
/// @endverbatim
/// @}
TEST_F(APL_Operation_UT, ReInitiateTimeoutCancelFail)
{
    StdReturnType rv = StdReturnType::OK;
    op.currentOpType = exm::apl::Operation::Type::STOPPING;
    op.timeout.is_reporting = true;
    op.timeout.timeout_active = true;
    op.timeout.skip_next_cancel = false;

    ON_CALL(timeoutServer, GetNew(::testing::_))
            .WillByDefault(::testing::DoAll(::testing::SetArgReferee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(timeout, Cancel()).WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));

    rv = op.ReInitiate(exm::apl::Operation::Type::STARTING);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

/// @page APL_Operation_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Request operation cancel timeout with wrong parameters**
///
/// @endverbatim
/// @}
TEST_F(APL_Operation_UT, CancelTimeoutFail)
{
    StdReturnType rv = StdReturnType::OK;
    op.currentOpType = exm::apl::Operation::Type::STOPPING;
    op.timeout.is_reporting = true;
    op.timeout.timeout_active = true;
    op.timeout.skip_next_cancel = false;

    exm::apl::Notifiers notifiers(appid);
    bool skipCancelTimeout = false;

    ON_CALL(timeoutServer, GetNew(::testing::_))
            .WillByDefault(::testing::DoAll(::testing::SetArgReferee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(timeout, Cancel()).WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));

    rv = op.Cancel(notifiers, skipCancelTimeout);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

} // namespace testing
} // namespace exm
