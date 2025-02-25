#include "gtest/gtest.h"
#include "prd_gtest_context.hpp"
#define private public
#include "apl/Operation.hpp" // unit under test
#undef private
#include "gmock_extra_action.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "mocks/Mock_ITimeoutServices.hpp"
#include "mocks/MockAppInstanceLauncherNotificator.hpp"

#include "utils/AppInstStatus.hpp"
#include "utils/Time.hpp"
#include "utils/Timeout.hpp"

namespace prd
{
namespace testing
{
using ::testing::DoAll;
class Operation_UT : public ::testing::Test
{
public:
    Operation_UT()
    : op{notificator_}
    {

    }

    ~Operation_UT() noexcept override
    {
    }

    virtual void SetUp() {}

    void VerifyAndClearAllExpectations()
    {
        ::testing::Mock::VerifyAndClearExpectations(&timeout_notificator);
    }

    virtual void TearDown() {}


    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notificator;
    MockAppInstanceLauncherNotificator notificator_;
    apl::Operation op; // Unit under test
    AppInstId app_id = AppInstId::FIRST_VALID_ID;

private:
};

TEST_F(Operation_UT, start_timeoutCancelTimeoutFail)
{
    ::testing::NiceMock<Mock_ITimeout> timeout;
    ::testing::NiceMock<Mock_ITimeoutServer> timeout_server;

    // timeout Cancel fails
    bool rv = true;
    const uint32_t START_TIMEOUT = 123456;
    op.current_op_type_ = apl::Operation::Type::STOPPING;

    apl::ApplicationInstance* app_inst = nullptr;

    ON_CALL(timeout_server, get_new(::testing::_))
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(true)));

    rv = op.initialize(timeout_server);
    ASSERT_EQ(rv, true);

    ON_CALL(timeout, start(::testing::_, ::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(false));

    rv = op.start_timeout(START_TIMEOUT, timeout_notificator, app_inst);
    ASSERT_EQ(rv, false);

    op.current_op_type_ = apl::Operation::Type::STARTING;
    op.start_timeout(START_TIMEOUT, timeout_notificator, app_inst);
    VerifyAndClearAllExpectations();
}

TEST_F(Operation_UT, start_timeout_OperationStartTimerFail)
{
    ::testing::NiceMock<Mock_ITimeout> timeout;
    ::testing::NiceMock<Mock_ITimeoutServer> timeout_server;    
    // timeout Cancel fails
    bool rv = true;
    const uint32_t START_TIMEOUT = 123456;
    op.current_op_type_ = apl::Operation::Type::STOPPING;

    apl::ApplicationInstance* app_inst = nullptr;

    ON_CALL(timeout_server, get_new(::testing::_))
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(true)));

    rv = op.initialize(timeout_server);
    ASSERT_EQ(rv, true);

    ON_CALL(timeout, start(::testing::_, ::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(true));

    rv = op.start_timeout(START_TIMEOUT, timeout_notificator, app_inst);
    ASSERT_NE(rv, false);

    VerifyAndClearAllExpectations();
}

TEST_F(Operation_UT, start_timeoutNoOperationFail)
{
    ::testing::NiceMock<Mock_ITimeout> timeout;
    ::testing::NiceMock<Mock_ITimeoutServer> timeout_server;    
    bool rv = true;
    const uint32_t START_TIMEOUT = 123456;
    op.current_op_type_ = apl::Operation::Type::NO_OPERATION;

    apl::ApplicationInstance* app_inst = nullptr;

    ON_CALL(timeout_server, get_new(::testing::_))
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(true)));

    rv = op.initialize(timeout_server);
    ASSERT_EQ(rv, true);

    ON_CALL(timeout, start(::testing::_, ::testing::_, ::testing::_))
        .WillByDefault(::testing::Return(false));

    rv = op.start_timeout(START_TIMEOUT, timeout_notificator, app_inst);

    ASSERT_EQ(rv, false);

    VerifyAndClearAllExpectations();
}

TEST_F(Operation_UT, InitializeInvalideParametrs)
{
    ::testing::NiceMock<Mock_ITimeout> timeout;
    ::testing::NiceMock<Mock_ITimeoutServer> timeout_server;    
    bool rv = true;

    ON_CALL(timeout_server, get_new(::testing::_))
        .WillByDefault(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout), ::testing::Return(false)));

    rv = op.initialize(timeout_server);
    ASSERT_EQ(rv, false);

    VerifyAndClearAllExpectations();
}

TEST_F(Operation_UT, CompleteTimeoutCancelFailed)
{
    ::testing::NiceMock<Mock_ITimeout> timeout;
    ::testing::NiceMock<Mock_ITimeoutServer> timeout_server;    
    bool rv = true;

    ON_CALL(timeout_server, get_new(::testing::_))
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(true)));

    rv = op.initialize(timeout_server);
    ASSERT_EQ(rv, true);

    AppInstStatus status = AppInstStatus::RUNNING;
    op.current_op_type_ = apl::Operation::Type::STOPPING;
    op.timeout.is_reporting = true;
    op.timeout.timeout_active = true;
    op.timeout.skip_next_cancel = false;

    ON_CALL(timeout, cancel()).WillByDefault(::testing::Return(false));
    op.complete(app_id, status);

    VerifyAndClearAllExpectations();
}

TEST_F(Operation_UT, CompleteTimeout_OperationEndTimerFail)
{
    ::testing::NiceMock<Mock_ITimeout> timeout;
    ::testing::NiceMock<Mock_ITimeoutServer> timeout_server;    
    bool rv = true;

    ON_CALL(timeout_server, get_new(::testing::_))
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(true)));

    rv = op.initialize(timeout_server);
    ASSERT_EQ(rv, true);

    AppInstStatus status = AppInstStatus::RUNNING;
    op.current_op_type_ = apl::Operation::Type::STOPPING;
    op.timeout.is_reporting = true;
    op.timeout.timeout_active = true;
    op.timeout.skip_next_cancel = false;

    ON_CALL(timeout, cancel()).WillByDefault(::testing::Return(true));
    op.complete(app_id, status);

    VerifyAndClearAllExpectations();
}

TEST_F(Operation_UT, reinitiateTimeoutCancelFail)
{
    ::testing::NiceMock<Mock_ITimeout> timeout;
    ::testing::NiceMock<Mock_ITimeoutServer> timeout_server;    
    bool rv = true;
    op.current_op_type_ = apl::Operation::Type::STOPPING;
    op.timeout.is_reporting = true;
    op.timeout.timeout_active = true;
    op.timeout.skip_next_cancel = false;

    ON_CALL(timeout_server, get_new(::testing::_))
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(true)));

    rv = op.initialize(timeout_server);
    ASSERT_EQ(rv, true);

    ON_CALL(timeout, cancel()).WillByDefault(::testing::Return(false));

    op.current_op_type_ = apl::Operation::Type::NO_OPERATION;

    VerifyAndClearAllExpectations();
}

TEST_F(Operation_UT, CancelTimeoutFail)
{
    ::testing::NiceMock<Mock_ITimeout> timeout;
    ::testing::NiceMock<Mock_ITimeoutServer> timeout_server;    
    bool rv = true;
    op.current_op_type_ = apl::Operation::Type::STOPPING;
    op.timeout.is_reporting = true;
    op.timeout.timeout_active = true;
    op.timeout.skip_next_cancel = false;

    bool skip_cancel_timeout = false;

    ON_CALL(timeout_server, get_new(::testing::_))
        .WillByDefault(
            ::testing::DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(true)));

    rv = op.initialize(timeout_server);
    ASSERT_EQ(rv, true);

    ON_CALL(timeout, cancel()).WillByDefault(::testing::Return(false));

    rv = op.cancel_timeout_if_needed();
    ASSERT_EQ(rv, false);

    op.current_op_type_ = apl::Operation::Type::NO_OPERATION;
    op.cancel_timeout_if_needed();

    VerifyAndClearAllExpectations();
}

TEST_F(Operation_UT, timeout_expired)
{
    op.get();
    op.timeout_expired();
    op.initiate(apl::IOperation::Type::NO_OPERATION);
}

TEST_F(Operation_UT, complete)
{
    MockAppInstanceLauncherNotificator notificator;
    op.current_op_type_ = apl::IOperation::Type::NO_OPERATION;
    
    op.complete(AppInstId::FIRST_VALID_ID, AppInstStatus::RUNNING);
}

TEST_F(Operation_UT, cancelNoSkip)
{
    NiceMock<MockAppInstanceLauncherNotificator> notificator;
    op.current_op_type_ = apl::IOperation::Type::STARTING;
    
    op.cancel_timeout_if_needed();
}

TEST_F(Operation_UT, cancelSkip)
{
    NiceMock<MockAppInstanceLauncherNotificator> notificator;
    op.current_op_type_ = apl::IOperation::Type::STARTING;
    
    op.cancel_timeout_if_needed();
}

TEST_F(Operation_UT, start_timeout)
{
    NiceMock<MockAppInstanceLauncherNotificator> notificator;
    NiceMock<Mock_ITimeoutServer> timeout_server;
    NiceMock<Mock_ITimeoutServices> timeout_services;

    utils::Timeout timeout{timeout_services};
    utils::ITimeout *ptimeout = &timeout;
    utils::ITimeout **pptimeout = &ptimeout;

    EXPECT_CALL(timeout_server, get_new)
        .WillOnce(DoAll(SetArgPointee<0>(ptimeout), Return(true)));

    const uint32_t START_TIMEOUT = 123456;

    op.current_op_type_ = apl::IOperation::Type::STARTING;
    
    apl::ApplicationInstance* app_inst = nullptr;

    op.set_report_flag(true);
    op.initialize(timeout_server);
    op.start_timeout(START_TIMEOUT, timeout_notificator, app_inst);

}

TEST_F(Operation_UT, start_timeoutWithUnknownType)
{
    op.current_op_type_ = static_cast<apl::IOperation::Type>(INT8_MAX);
    EXPECT_FALSE(op.start_timeout(0, timeout_notificator, nullptr));

}


} // testing
} // prd
