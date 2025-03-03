#include "gmock_extra_action.hpp"
#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"

#include "node_parser/PrdCfgUtils.hpp"
#define private public
#include "apl/ApplicationInstance.hpp" // unit under test
#include "apl/Operation.hpp"
#undef private
#include "prd_node.hpp"
#include "apl/IProcess.hpp"
#include "utils/PrdFdbus.h"
#include "mocks/Mock_IExecutor.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "mocks/MockAppInstanceLauncher.hpp"
#include "mocks/MockOperation.hpp"
#include "mocks/MockAppInstanceLauncherNotificator.hpp"
#include "apl/IPidTracer.hpp"

#include "node_parser/PrdCfgUtils.hpp"
#include "ParserFactory.hpp"
#include "NodeDepAdjuster.hpp"
#include "NodeChecker.hpp"

namespace prd
{
namespace testing
{
class ApplicationInstanceTest : public ::testing::Test
{
public:

    ApplicationInstanceTest()
        : em_worker_("PRD_AppLauncher")
    {
    }
    ~ApplicationInstanceTest() noexcept override
    {
    }
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }

    virtual void SetUp() override
    {
        prd::TestHelper helper;
        helper.load_configuration(prd_cfg_utils_);
    }

    virtual void TearDown() override
    {
    }
    MockAppInstanceLauncherNotificator notificator_;
    node_parser::PrdCfgUtils prd_cfg_utils_;
    CBaseWorker em_worker_;


private:
};

class PidTracerPriv : public apl::IPidTracer
{
public:
    ~PidTracerPriv() = default;
    void set_running(AppInstId) override {}
    void set_terminated(AppInstId ) override {}
};

TEST_F(ApplicationInstanceTest, InitNoOperation)
{
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;
    MockAppInstanceLauncher apl;

    EXPECT_CALL(apl, get_operation)
        .WillOnce(Return(nullptr));

    node_parser::Node node;
    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    EXPECT_FALSE(app_inst.init());
}

TEST_F(ApplicationInstanceTest, InitDependentAppNotExist)
{
    MockAppInstanceLauncher apl;

    apl::Operation op{notificator_};
    EXPECT_CALL(apl, get_operation)
        .WillOnce(Return(&op));
    EXPECT_CALL(apl, get_instance)
        .Times(3)
        .WillRepeatedly(Return(nullptr));
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    node_parser::Node node;
    node.dependencies.push_back({app_inst_id::FromId(2), Dependency::Type::RUNNING, Dependency::State::STATELESS});
    node.resolvers.push_back({app_inst_id::FromId(3), Dependency::Type::RUNNING});
    node.session_resolvers.push_back({app_inst_id::FromId(3), Dependency::Type::RUNNING});
    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    EXPECT_TRUE(app_inst.init());
}

TEST_F(ApplicationInstanceTest, InitiateStateOpInitializeFailed)
{
    MockAppInstanceLauncher apl;

    Mock_ITimeoutServer tm_server;
    MockOperation op;

    EXPECT_CALL(apl, get_tm_server)
        .WillOnce(ReturnRef(tm_server));

    EXPECT_CALL(op, initialize)
        .WillOnce(Return(false));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    EXPECT_FALSE(app_inst.initiate_start(op));
}

TEST_F(ApplicationInstanceTest, InitiateStateOpStopping)
{
    MockAppInstanceLauncher apl;

    Mock_ITimeoutServer tm_server;
    
    MockOperation op;

    EXPECT_CALL(apl, get_tm_server)
        .WillOnce(ReturnRef(tm_server));

    EXPECT_CALL(op, initialize)
        .WillOnce(Return(true));

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::STOPPING));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    EXPECT_FALSE(app_inst.initiate_start(op));
}

TEST_F(ApplicationInstanceTest, InitiateStateOpCancelFailed)
{
    MockAppInstanceLauncher apl;

    Mock_ITimeoutServer tm_server;
    
    MockOperation op;

    EXPECT_CALL(apl, get_tm_server)
        .WillOnce(ReturnRef(tm_server));

    EXPECT_CALL(op, initialize)
        .WillOnce(Return(true));

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::NO_OPERATION));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    EXPECT_FALSE(app_inst.initiate_start(op));
}

TEST_F(ApplicationInstanceTest, InitiateStateOK)
{
    MockAppInstanceLauncher apl;

    Mock_ITimeoutServer tm_server;
    MockOperation op;

    EXPECT_CALL(apl, get_tm_server)
        .WillOnce(ReturnRef(tm_server));

    EXPECT_CALL(op, initialize)
        .WillOnce(Return(true));

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::NO_OPERATION));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::STARTING;
    EXPECT_TRUE(app_inst.initiate_start(op));
}

TEST_F(ApplicationInstanceTest, InitiateStateError)
{
    MockAppInstanceLauncher apl;

    Mock_ITimeoutServer tm_server;
    MockOperation op;

    EXPECT_CALL(apl, get_tm_server)
        .WillOnce(ReturnRef(tm_server));

    EXPECT_CALL(op, initialize)
        .WillOnce(Return(true));

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::NO_OPERATION));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::ERROR;
    EXPECT_FALSE(app_inst.initiate_start(op));
}

TEST_F(ApplicationInstanceTest, InitiateStartInternalAlreadyRunning)
{
    MockAppInstanceLauncher apl;

    MockOperation op;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::RUNNING;

    EXPECT_TRUE(app_inst.initiate_start_internal(op));
}

TEST_F(ApplicationInstanceTest, InitiateStartInternalStateInitializingStartTimeoutOK)
{
    MockAppInstanceLauncher apl;

    MockOperation op;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::INITIALIZING;

    EXPECT_TRUE(app_inst.initiate_start_internal(op));
}

TEST_F(ApplicationInstanceTest, InitiateStopOpInitializeFailed)
{
    MockAppInstanceLauncher apl;

    Mock_ITimeoutServer tm_server;
    MockOperation op;

    EXPECT_CALL(apl, get_tm_server)
        .WillOnce(ReturnRef(tm_server));

    EXPECT_CALL(op, initialize)
        .WillOnce(Return(false));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    EXPECT_FALSE(app_inst.initiate_stop(op));
}

TEST_F(ApplicationInstanceTest, InitiateStopOpCancelFailed)
{
    MockAppInstanceLauncher apl;

    Mock_ITimeoutServer tm_server;
    
    MockOperation op;

    EXPECT_CALL(apl, get_tm_server)
        .WillOnce(ReturnRef(tm_server));

    EXPECT_CALL(op, initialize)
        .WillOnce(Return(true));

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::NO_OPERATION));

    EXPECT_CALL(op, cancel_timeout_if_needed)
        .WillOnce(Return(false));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    EXPECT_FALSE(app_inst.initiate_stop(op));
}

TEST_F(ApplicationInstanceTest, InitiateStopOpInitiateFailed)
{
    MockAppInstanceLauncher apl;

    Mock_ITimeoutServer tm_server;
    
    MockOperation op;

    EXPECT_CALL(apl, get_tm_server)
        .WillOnce(ReturnRef(tm_server));

    EXPECT_CALL(op, initialize)
        .WillOnce(Return(true));

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::NO_OPERATION));

    EXPECT_CALL(op, cancel_timeout_if_needed)
        .WillOnce(Return(true));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    EXPECT_TRUE(app_inst.initiate_stop(op));
}

TEST_F(ApplicationInstanceTest, InitiateStopInternalOpCompleteFailed)
{
    MockAppInstanceLauncher apl;

    Mock_ITimeoutServer tm_server;
    
    MockOperation op;

    EXPECT_CALL(apl, get_tm_server)
        .WillOnce(ReturnRef(tm_server));

    EXPECT_CALL(op, initialize)
        .WillOnce(Return(true));

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::STOPPING));

    EXPECT_CALL(op, cancel_timeout_if_needed)
        .WillOnce(Return(true));

    

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    EXPECT_TRUE(app_inst.initiate_stop(op));
}

TEST_F(ApplicationInstanceTest, InitiateStopOK)
{
    MockAppInstanceLauncher apl;

    Mock_ITimeoutServer tm_server;
    
    MockOperation op;

    EXPECT_CALL(apl, get_tm_server)
        .WillOnce(ReturnRef(tm_server));

    EXPECT_CALL(op, initialize)
        .WillOnce(Return(true));

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::STOPPING));

    EXPECT_CALL(op, cancel_timeout_if_needed)
        .WillOnce(Return(true));

    

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    EXPECT_TRUE(app_inst.initiate_stop(op));
}

TEST_F(ApplicationInstanceTest, InitiateStopInternalStateStartingOpCancelFailed)
{
    MockAppInstanceLauncher apl;

    

    MockOperation op;


    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::STARTING;

    EXPECT_TRUE(app_inst.initiate_stop_internal(apl::Operation::Type::STARTING, op));
}

TEST_F(ApplicationInstanceTest, InitiateStopInternalStateError)
{
    MockAppInstanceLauncher apl;
    MockOperation op;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::ERROR;

    EXPECT_TRUE(app_inst.initiate_stop_internal(apl::Operation::Type::STARTING, op));
}

TEST_F(ApplicationInstanceTest, InitiateStopInternalStateStartingOpInitiateFailed)
{
    MockAppInstanceLauncher apl;

    

    MockOperation op;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::STARTING;

    EXPECT_TRUE(app_inst.initiate_stop_internal(apl::Operation::Type::STARTING, op));
}

TEST_F(ApplicationInstanceTest, InitiateStopInternalStateStartingOpCompleteFailed)
{
    MockAppInstanceLauncher apl;

    

    MockOperation op;

    

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::STARTING;

    EXPECT_TRUE(app_inst.initiate_stop_internal(apl::Operation::Type::STARTING, op));
}

TEST_F(ApplicationInstanceTest, DoChangeStateCancelResolvers)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    node_parser::Node node;
    node.reset_level = ResetLevel::NO_RST;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    apl::IProcess::AppTermState term_status{apl::IProcess::AppTermState::TERM_FAILURE};
    app_inst.do_change_state(apl::ApplicationInstance::State::IDLE, term_status, op);
}

TEST_F(ApplicationInstanceTest, DoChangeStateBeingRestartedCurrently)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    node_parser::Node node;
    node.reset_level = ResetLevel::NO_RST;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    apl::IProcess::AppTermState term_status{apl::IProcess::AppTermState::TERM_FAILURE};
    app_inst.currently_being_restarted_ = true;
    app_inst.do_change_state(apl::ApplicationInstance::State::IDLE, term_status, op);
}

TEST_F(ApplicationInstanceTest, DoChangeStateNoResolverAppToBeRunning)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    node_parser::Node node;
    node.reset_level = ResetLevel::NO_RST;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    apl::IProcess::AppTermState term_status{apl::IProcess::AppTermState::TERM_FAILURE};

    apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
    app_inst.resolver_with_insts_.emplace_back(&resolve_app, Dependency::Type::RUNNING);

    app_inst.do_change_state(apl::ApplicationInstance::State::RUNNING, term_status, op);
}

TEST_F(ApplicationInstanceTest, DoChangeStateResolverAppsToBeRunning)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    apl::Operation resolver_op{notificator_};

    node_parser::Node node;
    node.reset_level = ResetLevel::NO_RST;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    apl::IProcess::AppTermState term_status{apl::IProcess::AppTermState::TERM_FAILURE};

    apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
    app_inst.resolver_with_insts_.emplace_back(&resolve_app, Dependency::Type::RUNNING);

    app_inst.state_ = apl::ApplicationInstance::State::INITIALIZING;

    EXPECT_CALL(apl, get_operation)
        .WillOnce(Return(&resolver_op));

    app_inst.do_change_state(apl::ApplicationInstance::State::RUNNING, term_status, op);
}

TEST_F(ApplicationInstanceTest, DoChangeStateResolverAppsNoOperationPtr)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    node_parser::Node node;
    node.reset_level = ResetLevel::NO_RST;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    apl::IProcess::AppTermState term_status{apl::IProcess::AppTermState::TERM_FAILURE};

    apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
    app_inst.resolver_with_insts_.emplace_back(&resolve_app, Dependency::Type::RUNNING);

    app_inst.state_ = apl::ApplicationInstance::State::INITIALIZING;

    EXPECT_CALL(apl, get_operation)
        .WillOnce(Return(nullptr));

    app_inst.do_change_state(apl::ApplicationInstance::State::RUNNING, term_status, op);
}

TEST_F(ApplicationInstanceTest, DoChangeStateNotRestartedNoDependencyAppToBeTerminated)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    EXPECT_CALL(apl, get_operation)
        .WillOnce(Return(nullptr));

    node_parser::Node node;
    node.reset_level = ResetLevel::NO_RST;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    apl::IProcess::AppTermState term_status{apl::IProcess::AppTermState::TERM_FAILURE};

    apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
    app_inst.dependency_with_insts_.emplace_back(&resolve_app, Dependency::Type::RUNNING);

    app_inst.currently_being_restarted_ = false;

    app_inst.do_change_state(apl::ApplicationInstance::State::IDLE, term_status, op);
}

TEST_F(ApplicationInstanceTest, DoChangeStateNotRestarted)
{
    MockAppInstanceLauncher apl;

    apl::Operation op{notificator_};
    EXPECT_CALL(apl, get_operation)
        .WillOnce(Return(&op));

    node_parser::Node node;
    node.reset_level = ResetLevel::NO_RST;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    apl::IProcess::AppTermState term_status{apl::IProcess::AppTermState::TERM_FAILURE};

    apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
    app_inst.dependency_with_insts_.emplace_back(&resolve_app, Dependency::Type::RUNNING);

    app_inst.currently_being_restarted_ = false;

    app_inst.do_change_state(apl::ApplicationInstance::State::IDLE, term_status, op);
}

TEST_F(ApplicationInstanceTest, CancelResolvers)
{
    MockAppInstanceLauncher apl;

    apl::Operation op{notificator_};
    EXPECT_CALL(apl, get_operation)
        .WillOnce(Return(nullptr))
        .WillOnce(Return(&op));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
    apl::ApplicationInstance resolve_app2{app_inst_id::FromId(3), apl, timeout_notif, node};
    app_inst.resolver_with_insts_.emplace_back(&resolve_app, Dependency::Type::RUNNING);
    app_inst.resolver_with_insts_.emplace_back(&resolve_app2, Dependency::Type::RUNNING);
    app_inst.cancel_pending_resolvers();
}

TEST_F(ApplicationInstanceTest, CheckOneshotProcessIsTerminated)
{

    MockAppInstanceLauncher apl;
    bool r = apl::ApplicationInstance::one_shot_process_is_terminated(true, false, apl::ApplicationInstance::State::RUNNING);
    EXPECT_FALSE(r);
    r = apl::ApplicationInstance::one_shot_process_is_terminated(true, false, apl::ApplicationInstance::State::IDLE);
    EXPECT_FALSE(r);

    r = apl::ApplicationInstance::one_shot_process_is_terminated(true, true, apl::ApplicationInstance::State::RUNNING);
    EXPECT_FALSE(r);
    r = apl::ApplicationInstance::one_shot_process_is_terminated(true, true, apl::ApplicationInstance::State::IDLE);
    EXPECT_TRUE(r);

    r = apl::ApplicationInstance::one_shot_process_is_terminated(false, false, apl::ApplicationInstance::State::RUNNING);
    EXPECT_FALSE(r);
    r = apl::ApplicationInstance::one_shot_process_is_terminated(false, false, apl::ApplicationInstance::State::IDLE);
    EXPECT_FALSE(r);

    r = apl::ApplicationInstance::one_shot_process_is_terminated(false, true, apl::ApplicationInstance::State::RUNNING);
    EXPECT_FALSE(r);
    r = apl::ApplicationInstance::one_shot_process_is_terminated(false, true, apl::ApplicationInstance::State::IDLE);
    EXPECT_FALSE(r);

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::RUNNING;
    app_inst.set_state_starting_if_possible();
}

TEST_F(ApplicationInstanceTest, SetStateInitializingIfPossible)
{
    MockAppInstanceLauncher apl;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::STARTING;

    apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
    resolve_app.state_ = apl::ApplicationInstance::State::RUNNING;
    app_inst.dependency_with_insts_.emplace_back(&resolve_app, Dependency::Type::RUNNING);

    node.oneshot = true;
    apl::ApplicationInstance resolve_app2{app_inst_id::FromId(3), apl, timeout_notif, node};
    resolve_app2.is_self_terminated_ = true;
    resolve_app2.state_ = apl::ApplicationInstance::State::IDLE;
    app_inst.dependency_with_insts_.emplace_back(&resolve_app2, Dependency::Type::TERMINATED);

    node.oneshot = true;
    apl::ApplicationInstance resolve_app3{app_inst_id::FromId(4), apl, timeout_notif, node};
    resolve_app3.is_self_terminated_ = true;
    resolve_app3.state_ = apl::ApplicationInstance::State::IDLE;
    app_inst.dependency_with_insts_.emplace_back(&resolve_app3, Dependency::Type::RUNNING);

    apl::ApplicationInstance resolve_app4{app_inst_id::FromId(5), apl, timeout_notif, node};
    resolve_app4.is_self_terminated_ = true;
    resolve_app4.state_ = apl::ApplicationInstance::State::IDLE;
    app_inst.dependency_with_insts_.emplace_back(&resolve_app4, Dependency::Type::NOT_INIT);

    app_inst.set_state_initializing_if_possible();
}

TEST_F(ApplicationInstanceTest, SetStateInitializingIfPossibleInIDLE)
{
    MockAppInstanceLauncher apl;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};  
    app_inst.state_ = apl::ApplicationInstance::State::IDLE;
    EXPECT_EQ(app_inst.set_state_initializing_if_possible(), apl::ApplicationInstance::DoActionType::NOT_YET_READY);

}

TEST_F(ApplicationInstanceTest, SetStateInitializingIfPossibleOverflow)
{
    MockAppInstanceLauncher apl;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;    
    {
        apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
        app_inst.state_ = apl::ApplicationInstance::State::STARTING;

        // dep running + error state
        apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
        resolve_app.state_ = static_cast<apl::ApplicationInstance::State>(-1);
        app_inst.dependency_with_insts_.emplace_back(&resolve_app, Dependency::Type::TERMINATED);

        EXPECT_EQ(app_inst.set_state_initializing_if_possible(), apl::ApplicationInstance::DoActionType::NOT_YET_READY);
    }

}

TEST_F(ApplicationInstanceTest, SetStateInitializingIfPossibleDependentAppInErrorState)
{
    MockAppInstanceLauncher apl;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    {
        apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
        app_inst.state_ = apl::ApplicationInstance::State::STARTING;

        // dep running + error state
        apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
        resolve_app.state_ = apl::ApplicationInstance::State::ERROR;
        app_inst.dependency_with_insts_.emplace_back(&resolve_app, Dependency::Type::RUNNING);

        EXPECT_EQ(app_inst.set_state_initializing_if_possible(), apl::ApplicationInstance::DoActionType::NEVER);
    }

    {
        apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
        app_inst.state_ = apl::ApplicationInstance::State::STARTING;

        // dep terminated + error state
        apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
        resolve_app.state_ = apl::ApplicationInstance::State::ERROR;
        app_inst.dependency_with_insts_.emplace_back(&resolve_app, Dependency::Type::TERMINATED);

        EXPECT_EQ(app_inst.set_state_initializing_if_possible(), apl::ApplicationInstance::DoActionType::NEVER);
    }
}

TEST_F(ApplicationInstanceTest, set_state_initializing_for_self_node)
{
    MockAppInstanceLauncher apl;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::STARTING;

    app_inst.set_state_initializing_for_self_node();
}

TEST_F(ApplicationInstanceTest, do_truly_terminate_with_error)
{
    MockAppInstanceLauncher apl;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::STARTING;

    apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
    resolve_app.state_ = apl::ApplicationInstance::State::ERROR;
    app_inst.dependency_with_insts_.emplace_back(&resolve_app, Dependency::Type::TERMINATED);

    apl::Operation op{notificator_};
    EXPECT_CALL(apl, get_operation)
        .WillOnce(Return(nullptr))
        .WillOnce(Return(&op));
        
    app_inst.do_truly_terminate_with_error();
    app_inst.do_truly_terminate_with_error();
}

TEST_F(ApplicationInstanceTest, change_state_to_runningCompleteFailed)
{
    MockAppInstanceLauncher apl;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::INITIALIZING;
    
    NiceMock<MockOperation> op;
    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::STARTING));
    

    app_inst.change_state_to_running(op);
}



TEST_F(ApplicationInstanceTest, CanTerminate)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::NO_OPERATION))
        .WillRepeatedly(Return(apl::IOperation::Type::STOPPING));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    EXPECT_EQ(app_inst.can_terminate(op), apl::ApplicationInstance::DoActionType::NOT_YET_READY);

    app_inst.state_ = apl::ApplicationInstance::State::IDLE;
    EXPECT_EQ(app_inst.can_terminate(op), apl::ApplicationInstance::DoActionType::READY);

    app_inst.state_ = apl::ApplicationInstance::State::RUNNING;
    EXPECT_EQ(app_inst.can_terminate(op), apl::ApplicationInstance::DoActionType::READY);

    app_inst.state_ = apl::ApplicationInstance::State::TERMINATING;
    EXPECT_EQ(app_inst.can_terminate(op), apl::ApplicationInstance::DoActionType::READY);

    apl::ApplicationInstance resolve_app2{app_inst_id::FromId(3), apl, timeout_notif, node};
    resolve_app2.state_ = apl::ApplicationInstance::State::IDLE;
    app_inst.session_resolver_with_insts_.emplace_back(&resolve_app2, Dependency::Type::RUNNING);

    apl::ApplicationInstance resolve_app3{app_inst_id::FromId(4), apl, timeout_notif, node};
    resolve_app3.state_ = apl::ApplicationInstance::State::STARTING;
    app_inst.session_resolver_with_insts_.emplace_back(&resolve_app3, Dependency::Type::RUNNING);

    apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
    resolve_app.state_ = apl::ApplicationInstance::State::RUNNING;
    app_inst.session_resolver_with_insts_.emplace_back(&resolve_app, Dependency::Type::RUNNING);

    EXPECT_EQ(app_inst.can_terminate(op), apl::ApplicationInstance::DoActionType::NOT_YET_READY);

}

TEST_F(ApplicationInstanceTest, change_state_to_terminating)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::STOPPING))
        .WillOnce(Return(apl::IOperation::Type::STOPPING))
        .WillOnce(Return(apl::IOperation::Type::STARTING));

    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    {
        node_parser::Node node;
        apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
        app_inst.state_ = apl::ApplicationInstance::State::RUNNING;
        EXPECT_TRUE(app_inst.change_state_to_terminating(op));
    }

    {
        node_parser::Node node;
        apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
        app_inst.state_ = apl::ApplicationInstance::State::INITIALIZING;
        EXPECT_TRUE(app_inst.change_state_to_terminating(op));
    }

    {
        node_parser::Node node;
        node.oneshot = true;
        apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
        
        app_inst.state_ = apl::ApplicationInstance::State::RUNNING;
        EXPECT_TRUE(app_inst.change_state_to_terminating(op));
    }
}

TEST_F(ApplicationInstanceTest, change_state_to_idle_or_error)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    EXPECT_CALL(op, get)
        .WillRepeatedly(Return(apl::IOperation::Type::NO_OPERATION));

    NiceMock<MockAppInstanceLauncherNotificator> app_crashed_notificator;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    {
        node_parser::Node node;
        node.oneshot = true;
        apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
        app_inst.state_ = apl::ApplicationInstance::State::TERMINATING;
        EXPECT_TRUE(app_inst.change_state_to_idle_or_error(apl::IProcess::AppTermState::TERM_SUCCESS, op));
    }

    {
        node_parser::Node node;
        node.oneshot = false;
        apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
        app_inst.state_ = apl::ApplicationInstance::State::TERMINATING;
        app_inst.set_app_crashed_notificator(&app_crashed_notificator);
        EXPECT_FALSE(app_inst.change_state_to_idle_or_error(apl::IProcess::AppTermState::TERM_SUCCESS, op));
    }

    {
        node_parser::Node node;
        node.oneshot = false;
        apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
        app_inst.state_ = apl::ApplicationInstance::State::TERMINATING;
        app_inst.set_app_crashed_notificator(nullptr);
        EXPECT_FALSE(app_inst.change_state_to_idle_or_error(apl::IProcess::AppTermState::TERM_SUCCESS, op));
    }

    {
        node_parser::Node node;
        node.oneshot = false;
        apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
        app_inst.state_ = apl::ApplicationInstance::State::TERMINATING;
        
        EXPECT_FALSE(app_inst.change_state_to_idle_or_error(apl::IProcess::AppTermState::TERM_SUCCESS, op));
    }

    {
        node_parser::Node node;
        node.oneshot = true;
        apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
        app_inst.state_ = apl::ApplicationInstance::State::TERMINATING;
        
        EXPECT_TRUE(app_inst.change_state_to_idle_or_error(apl::IProcess::AppTermState::TERM_IGNORED, op));
    }


}

TEST_F(ApplicationInstanceTest, change_state_to_idleOpStarting)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::STARTING));

    
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    node_parser::Node node;
    node.oneshot = false;
    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::TERMINATING;
    
    EXPECT_FALSE(app_inst.change_state_to_idle_or_error(apl::IProcess::AppTermState::TERM_SUCCESS, op));
}

TEST_F(ApplicationInstanceTest, change_state_to_idleOpNoOperation)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::NO_OPERATION))
        .WillOnce(Return(apl::IOperation::Type::NO_OPERATION));

    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    node_parser::Node node;
    node.oneshot = true;
    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::RUNNING;
    app_inst.change_state_to_idle_or_error(apl::IProcess::AppTermState::TERM_FAILURE, op);

    app_inst.state_ = apl::ApplicationInstance::State::TERMINATING;
    app_inst.change_state_to_idle_or_error(apl::IProcess::AppTermState::TERM_FAILURE, op);
}

TEST_F(ApplicationInstanceTest, change_state_to_idleOpStopping)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::STOPPING));

    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    node_parser::Node node;
    node.oneshot = true;
    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::TERMINATING;
    app_inst.change_state_to_idle_or_error(apl::IProcess::AppTermState::TERM_FAILURE, op);
}

TEST_F(ApplicationInstanceTest, timeout_notification)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::STARTING))
        .WillOnce(Return(apl::IOperation::Type::STARTING));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.timeout_notification(op);
    app_inst.timeout_notification(op);
}

TEST_F(ApplicationInstanceTest, initiate_start_operation)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    EXPECT_FALSE(app_inst.initiate_start_operation(op));
}

TEST_F(ApplicationInstanceTest, terminate_if_possibleStartTimeoutFailed)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    EXPECT_CALL(op, get)
        .WillOnce(Return(apl::IOperation::Type::STOPPING));

    EXPECT_CALL(op, start_timeout)
        .WillOnce(Return(false));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::RUNNING;
    EXPECT_FALSE(app_inst.terminate_if_possible(op, apl::IOperation::Type::NO_OPERATION));
}

TEST_F(ApplicationInstanceTest, terminate_if_possible)
{
    MockAppInstanceLauncher apl;

    NiceMock<MockOperation> op;

    EXPECT_CALL(op, get)
        .WillRepeatedly(Return(apl::IOperation::Type::STOPPING));

    EXPECT_CALL(op, start_timeout)
        .WillRepeatedly(Return(true));

    NiceMock<Mock_IExecutor> executor;

    ON_CALL(apl, get_executor)
        .WillByDefault(ReturnRef(executor));

    EXPECT_CALL(executor, terminate)
        .WillOnce(Return(true))
        .WillOnce(Return(false));

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::RUNNING;
    
    EXPECT_TRUE(app_inst.terminate_if_possible(op, apl::IOperation::Type::NO_OPERATION));
    EXPECT_FALSE(app_inst.terminate_if_possible(op, apl::IOperation::Type::NO_OPERATION));
    EXPECT_TRUE(app_inst.terminate_if_possible(op, apl::IOperation::Type::STOPPING));

}

TEST_F(ApplicationInstanceTest, PidTracerPrivDtor)
{
    PidTracerPriv priv;
    priv.set_running(AppInstId::FIRST_VALID_ID);
    priv.set_terminated(AppInstId::FIRST_VALID_ID);
}

TEST_F(ApplicationInstanceTest, initiate_stop_internal)
{
    MockAppInstanceLauncher apl;
    
    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;
    NiceMock<MockOperation> op;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::RUNNING;
    app_inst.initiate_stop_internal(apl::Operation::Type::STARTING, op);

    app_inst.state_ = apl::ApplicationInstance::State::TERMINATING;
    app_inst.initiate_stop_internal(apl::Operation::Type::STARTING, op);
}

TEST_F(ApplicationInstanceTest, cancelPendingLaunchProcessStateStarting)
{
    MockAppInstanceLauncher apl;
    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    NiceMock<MockOperation> op;

    app_inst.state_ = apl::ApplicationInstance::State::STARTING;
    app_inst.cancel_pending_launch_process(op);
}

TEST_F(ApplicationInstanceTest, initialize_if_possible_internalSetStateCheck)
{
    MockAppInstanceLauncher apl;
    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    ASSERT_EQ(app_inst.get_state(), apl::ApplicationInstance::State::IDLE);
    app_inst.set_state_starting_if_possible();
    auto possible = app_inst.set_state_initializing_if_possible();
    ASSERT_EQ(possible, apl::ApplicationInstance::DoActionType::READY);
}

TEST_F(ApplicationInstanceTest, initialize_if_possible_internalActionNever)
{
    MockAppInstanceLauncher apl;
    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    ASSERT_EQ(app_inst.get_state(), apl::ApplicationInstance::State::IDLE);
    app_inst.set_state_starting_if_possible();


    apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
    resolve_app.state_ = apl::ApplicationInstance::State::ERROR;

    app_inst.dependency_with_insts_.emplace_back(&resolve_app, Dependency::Type::RUNNING);

    NiceMock<MockOperation> op;
    // EXPECT_CALL(op, complete);
    

    EXPECT_FALSE(app_inst.initialize_if_possible_internal(op));
}

TEST_F(ApplicationInstanceTest, initialize_if_possible_internalActionNotReady)
{
    MockAppInstanceLauncher apl;
    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    ASSERT_EQ(app_inst.get_state(), apl::ApplicationInstance::State::IDLE);
    app_inst.set_state_starting_if_possible();


    apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node};
    resolve_app.state_ = apl::ApplicationInstance::State::STARTING;

    app_inst.dependency_with_insts_.emplace_back(&resolve_app, Dependency::Type::RUNNING);

    NiceMock<MockOperation> op;
    // EXPECT_CALL(op, complete);
    

    EXPECT_TRUE(app_inst.initialize_if_possible_internal(op));
}

TEST_F(ApplicationInstanceTest, initialize_if_possible_internalOperationCompleteCallFailed)
{
    MockAppInstanceLauncher apl;
    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    ASSERT_EQ(app_inst.get_state(), apl::ApplicationInstance::State::IDLE);
    app_inst.set_state_starting_if_possible();

    NiceMock<MockOperation> op;
    EXPECT_CALL(op, start_timeout)
        .WillOnce(Return(false));
    

    EXPECT_FALSE(app_inst.initialize_if_possible_internal(op));
}

TEST_F(ApplicationInstanceTest, initialize_if_possible_internalSpawnFailed)
{
    MockAppInstanceLauncher apl;
    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    ASSERT_EQ(app_inst.get_state(), apl::ApplicationInstance::State::IDLE);
    app_inst.set_state_starting_if_possible();

    NiceMock<MockOperation> op;
    EXPECT_CALL(op, start_timeout)
        .WillOnce(Return(true));

    NiceMock<Mock_IExecutor> executor;

    ON_CALL(apl, get_executor)
        .WillByDefault(ReturnRef(executor));

    EXPECT_CALL(executor, spawn)
        .WillOnce(Return(false));

    

    EXPECT_FALSE(app_inst.initialize_if_possible_internal(op));
}

TEST_F(ApplicationInstanceTest, initialize_if_possible_internalSpawnOK)
{
    MockAppInstanceLauncher apl;
    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};

    ASSERT_EQ(app_inst.get_state(), apl::ApplicationInstance::State::IDLE);
    app_inst.set_state_starting_if_possible();

    NiceMock<MockOperation> op;
    EXPECT_CALL(op, start_timeout)
        .WillOnce(Return(true));

    NiceMock<Mock_IExecutor> executor;

    ON_CALL(apl, get_executor)
        .WillByDefault(ReturnRef(executor));

    EXPECT_CALL(executor, spawn)
        .WillOnce(Return(true));


    EXPECT_TRUE(app_inst.initialize_if_possible_internal(op));
}

TEST_F(ApplicationInstanceTest, remove_dependencies_on_oneshot_apps)
{
    MockAppInstanceLauncher apl;

    node_parser::Node node;
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    apl::ApplicationInstance app_inst{AppInstId::FIRST_VALID_ID, apl, timeout_notif, node};
    app_inst.state_ = apl::ApplicationInstance::State::RUNNING;

    node_parser::Node node2;
    node2.oneshot = true;
    apl::ApplicationInstance resolve_app{app_inst_id::FromId(2), apl, timeout_notif, node2};
    resolve_app.state_ = apl::ApplicationInstance::State::RUNNING;

    apl::ApplicationInstance resolve_app2{app_inst_id::FromId(3), apl, timeout_notif, node};
    resolve_app.state_ = apl::ApplicationInstance::State::RUNNING;

    apl::ApplicationInstance resolve_app3{app_inst_id::FromId(4), apl, timeout_notif, node};
    resolve_app.state_ = apl::ApplicationInstance::State::RUNNING;

    app_inst.dependency_with_insts_.emplace_back(&resolve_app, Dependency::Type::RUNNING);
    app_inst.dependency_with_insts_.emplace_back(&resolve_app2, Dependency::Type::RUNNING);
    app_inst.dependency_with_insts_.emplace_back(&resolve_app3, Dependency::Type::TERMINATED);

    app_inst.remove_dependencies_on_oneshot_apps();
    app_inst.get_appname();
}


} // testing
} // prd
