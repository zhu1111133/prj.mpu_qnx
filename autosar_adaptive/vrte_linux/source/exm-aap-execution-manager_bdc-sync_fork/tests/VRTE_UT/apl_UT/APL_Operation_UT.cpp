//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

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
///
///      **Test Scope**
///
///           This unit test case is to verify the process operations based on the timeout.
///
///      **Test Design**
///
///          Google test with mocked interfaces for APL_Operation_UT class.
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
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));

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
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::OK));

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
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));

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
        .WillByDefault(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout), ::testing::Return(StdReturnType::FATAL_ERROR)));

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
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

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
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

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
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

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
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(StdReturnType::OK)));

    rv = op.Initialize(timeoutServer);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(timeout, Cancel()).WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));

    rv = op.Cancel(notifiers, skipCancelTimeout);
    ASSERT_EQ(rv, StdReturnType::FATAL_ERROR);

    VerifyAndClearAllExpectations();
}

} // testing
} // exm
