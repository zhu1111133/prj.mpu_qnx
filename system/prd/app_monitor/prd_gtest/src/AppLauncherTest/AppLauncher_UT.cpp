#include "gmock_extra_action.hpp"
#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "node_parser/PrdCfgUtils.hpp"
#define private public
#include "apl/ApplicationInstance.hpp"
#include "apl/ApplicationLauncher.hpp" // unit under test
#include "apl/Operation.hpp"
#undef private
#include "prd_node.hpp"
#include "apl/IProcess.hpp"
#include "utils/PrdFdbus.h"
#include "mocks/Mock_IExecutor.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "mocks/MockAppInstanceLauncherNotificator.hpp"

#include "node_parser/PrdCfgUtils.hpp"

extern prd::node_parser::PrdCfgUtils g_prd_cfg_utils;

namespace prd
{
namespace testing
{
class AppLauncher_UT : public ::testing::Test
{
public:

    AppLauncher_UT()
        : executor()
        , em_worker_("PRD_AppLauncher")
        , timeout_server()
        , apl(em_worker_, executor, timeout_server)
    {
        auto& root_nodes = g_prd_cfg_utils.get_nodes();
        EXPECT_NE(root_nodes.size(), 0u);
        for (auto& node : root_nodes) {
            auto app = new apl::ApplicationInstance(node.app_id, apl, apl, node);
            if (not app) {
                return ;
            }
            apl.instances_.push_back(app);

            auto op = new apl::Operation(notificator_);
            if (not op) {
                return ;
            }
            apl.operations_.push_back(op);
        }
    }
    ~AppLauncher_UT() noexcept override
    {
    }
    virtual void SetUp() {}

    virtual void TearDown() {}

    void VerifyAndClearAllExpectations()
    {
    }
    MockAppInstanceLauncherNotificator notificator_;
    ::testing::NiceMock<Mock_IExecutor> executor;
    CBaseWorker em_worker_;

    ::testing::NiceMock<Mock_ITimeoutServer> timeout_server;
    
    apl::ApplicationLauncher apl; // Unit under test
    node_parser::Node node;

    AppInstId app_id = AppInstId::FIRST_VALID_ID;

private:
};

TEST_F(AppLauncher_UT, AplDestructor)
{
    ::testing::NiceMock<Mock_IExecutor> local_executor;
    ::testing::NiceMock<Mock_ITimeoutServer> local_timeout_server;

    apl::ApplicationLauncher p_apl(em_worker_, local_executor, local_timeout_server);
}

TEST_F(AppLauncher_UT, init)
{
    apl.init(g_prd_cfg_utils.get_nodes(), notificator_);
}

TEST_F(AppLauncher_UT, start_app)
{
    apl.start_app(app_id);
}

TEST_F(AppLauncher_UT, stop_app)
{
    apl.stop_app(app_id);
}

TEST_F(AppLauncher_UT, do_report_state)
{
    apl.do_report_state(app_id, apl::ApplicationInstance::State::IDLE, apl::IProcess::AppTermState::TERM_SUCCESS);
    apl.do_report_state(AppInstId::INVALID, apl::ApplicationInstance::State::IDLE, apl::IProcess::AppTermState::TERM_SUCCESS);
}

TEST_F(AppLauncher_UT, truly_terminate_with_error)
{
    apl.truly_terminate_with_error(app_id);
}

TEST_F(AppLauncher_UT, running)
{
    apl.running(app_id);
}

TEST_F(AppLauncher_UT, terminating)
{
    apl.terminating(app_id);
}

TEST_F(AppLauncher_UT, terminated)
{
    apl.terminated(app_id, apl::IProcess::AppTermState::TERM_FAILURE);
}

TEST_F(AppLauncher_UT, set_pid_2_execinfo)
{
    apl.set_pid_2_execinfo(app_id, 10);
}

TEST_F(AppLauncher_UT, do_set_pid_2_execinfo)
{
    apl.do_set_pid_2_execinfo(app_id, 10);
    apl.do_set_pid_2_execinfo(AppInstId::INVALID, 10);
}

TEST_F(AppLauncher_UT, report_self_running)
{
    apl.report_self_running(app_id, 10);
}

TEST_F(AppLauncher_UT, timeout_notification)
{
    apl.timeout_notification(nullptr);
}

TEST_F(AppLauncher_UT, set_app_crashed_notificator)
{
    apl.set_app_crashed_notificator(app_id, nullptr);
    apl.set_app_crashed_notificator(AppInstId::INVALID, nullptr);
}

TEST_F(AppLauncher_UT, get_operation)
{
    apl.get_operation(app_id);
    apl.get_operation(AppInstId::INVALID);
}

TEST_F(AppLauncher_UT, set_state_initializing_for_self_node)
{
    apl.set_state_initializing_for_self_node(app_id);
    apl.set_state_initializing_for_self_node(AppInstId::INVALID);
}

TEST_F(AppLauncher_UT, get_instance)
{
    apl.get_instance(AppInstId::INVALID);
}

TEST_F(AppLauncher_UT, get_state)
{ 
    apl::Operation operation{notificator_};
    // EXPECT_EQ(apl.instances_.size(), 1u);
    apl::ApplicationInstance* appInstance = apl.instances_[0];
    appInstance->get_state();
    appInstance->cancel_pending_launch_process(operation);
    appInstance->cancel_pending_resolvers();
    appInstance->get_appid();
    appInstance->do_truly_terminate_with_error();
}

TEST_F(AppLauncher_UT, initiate_start)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0];
    appInstance->initiate_start(operation);
}

TEST_F(AppLauncher_UT, initiate_start_operation)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0];
    appInstance->initiate_start_operation(operation);
}

TEST_F(AppLauncher_UT, initiate_start_internal)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0];    
    appInstance->initiate_start_internal(operation);

    appInstance->state_ = apl::ApplicationInstance::State::STARTING;
    appInstance->initiate_start_internal(operation);

    appInstance->state_ = apl::ApplicationInstance::State::INITIALIZING;
    appInstance->initiate_start_internal(operation);

    appInstance->state_ = apl::ApplicationInstance::State::TERMINATING;
    appInstance->initiate_start_internal(operation);

    appInstance->state_ = apl::ApplicationInstance::State::RUNNING;
    appInstance->initiate_start_internal(operation);
}

TEST_F(AppLauncher_UT, initiate_stop)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0];    
    appInstance->initiate_stop(operation);
}

TEST_F(AppLauncher_UT, initiate_stop_internal)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0];    
    appInstance->initiate_stop_internal(apl::IOperation::Type::STARTING,operation);

    appInstance->state_ = apl::ApplicationInstance::State::INITIALIZING;
    appInstance->initiate_stop_internal(apl::IOperation::Type::STARTING,operation);

    appInstance->state_ = apl::ApplicationInstance::State::STARTING;
    appInstance->initiate_stop_internal(apl::IOperation::Type::STARTING,operation); 
}

TEST_F(AppLauncher_UT, can_terminate)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0];    
    appInstance->can_terminate(operation);

    appInstance->state_ = apl::ApplicationInstance::State::RUNNING;
    operation.current_op_type_ = apl::IOperation::Type::STOPPING; 
    appInstance->can_terminate(operation);
}

TEST_F(AppLauncher_UT, change_state_to_running)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0];    
    appInstance->change_state_to_running(operation);

    appInstance->state_ = apl::ApplicationInstance::State::INITIALIZING;
    operation.current_op_type_ = apl::IOperation::Type::STARTING; 
    appInstance->change_state_to_running(operation);
}

TEST_F(AppLauncher_UT, change_state_to_terminating)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0];    
    appInstance->change_state_to_terminating(operation);

    appInstance->state_ = apl::ApplicationInstance::State::RUNNING;
    appInstance->change_state_to_terminating(operation);
}

TEST_F(AppLauncher_UT, app_timeout_notification)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0];    
    appInstance->timeout_notification(operation);

    operation.current_op_type_ = apl::IOperation::Type::STOPPING;
    appInstance->timeout_notification(operation);
}

TEST_F(AppLauncher_UT, terminate_if_possible)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0];    
    appInstance->terminate_if_possible(operation,apl::IOperation::Type::STARTING);

    // operation.current_op_type_ = apl::IOperation::Type::STOPPING;
    // appInstance->state_ = apl::ApplicationInstance::State::IDLE;
    // appInstance->terminate_if_possible(operation,apl::IOperation::Type::STARTING);
}

TEST_F(AppLauncher_UT, state_to_string)
{
    apl::ApplicationInstance* appInstance = apl.instances_[0];    
    appInstance->state_to_string(apl::ApplicationInstance::State::IDLE);
    appInstance->state_to_string(apl::ApplicationInstance::State::STARTING);
    appInstance->state_to_string(apl::ApplicationInstance::State::INITIALIZING);
    appInstance->state_to_string(apl::ApplicationInstance::State::RUNNING);
    appInstance->state_to_string(apl::ApplicationInstance::State::TERMINATING);
    appInstance->state_to_string(apl::ApplicationInstance::State::ERROR);
    appInstance->state_to_string(static_cast<apl::ApplicationInstance::State>(100));
}

TEST_F(AppLauncher_UT, change_state_to_idle_or_error)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0];  

    operation.current_op_type_ = apl::IOperation::Type::STARTING; 
    appInstance->change_state_to_idle_or_error(apl::IProcess::AppTermState::TERM_SUCCESS,operation);

    operation.current_op_type_ = apl::IOperation::Type::STOPPING; 
    appInstance->change_state_to_idle_or_error(apl::IProcess::AppTermState::TERM_SUCCESS,operation);

    operation.current_op_type_ = apl::IOperation::Type::NO_OPERATION;
    appInstance->state_ = apl::ApplicationInstance::State::TERMINATING;
    appInstance->change_state_to_idle_or_error(apl::IProcess::AppTermState::TERM_SUCCESS,operation);
}

TEST_F(AppLauncher_UT, set_state_initializing_if_possible)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0]; 
    appInstance->state_ = apl::ApplicationInstance::State::STARTING;
    appInstance->dependency_with_insts_.emplace_back(appInstance, Dependency::Type::RUNNING);


    appInstance->set_state_initializing_if_possible();

    appInstance->dependency_with_insts_.clear();

    appInstance->dependency_with_insts_.emplace_back(appInstance, Dependency::Type::RUNNING);

    appInstance->set_state_initializing_if_possible();
}



TEST_F(AppLauncher_UT, do_change_state)
{
    apl::Operation operation{notificator_};
    apl::ApplicationInstance* appInstance = apl.instances_[0]; 
    appInstance->resolver_with_insts_.emplace_back(appInstance, Dependency::Type::RUNNING);

    appInstance->do_change_state(apl::ApplicationInstance::State::RUNNING,apl::IProcess::AppTermState::TERM_FAILURE,operation);
    appInstance->do_change_state(apl::ApplicationInstance::State::TERMINATING,apl::IProcess::AppTermState::TERM_SUCCESS,operation);
    appInstance->do_change_state(static_cast<apl::ApplicationInstance::State>(100),apl::IProcess::AppTermState::TERM_SUCCESS,operation);
}

TEST_F(AppLauncher_UT, get_all_resolvers_recursively)
{
    apl::ApplicationInstance* appInstance = apl.instances_[0]; 
    appInstance->resolver_with_insts_.emplace_back(appInstance, Dependency::Type::RUNNING);

    std::set<apl::ApplicationInstance*> all_resolvers;
    appInstance->get_all_resolvers_recursively(all_resolvers);
}


TEST_F(AppLauncher_UT, get_all_resolvers_recursivelyStateError)
{
    apl::ApplicationInstance* appInstance = apl.instances_[0];
    appInstance->state_ =  apl::ApplicationInstance::State::ERROR;

    appInstance->resolver_with_insts_.emplace_back(appInstance, Dependency::Type::RUNNING);

    std::set<apl::ApplicationInstance*> all_resolvers;
    appInstance->get_all_resolvers_recursively(all_resolvers);
}


TEST_F(AppLauncher_UT, get_tm_server)
{
    apl.get_tm_server();
}

extern bool g_app_inst_factory_app_inst_flag;
extern bool g_app_inst_factory_op_flag;

TEST_F(AppLauncher_UT, initCreateAppInstNull)
{
    g_app_inst_factory_app_inst_flag = true;

    node_parser::Nodes root_nodes;
    node_parser::Node node;
    root_nodes.push_back(node);
    apl.init(root_nodes, notificator_);

    g_app_inst_factory_app_inst_flag = false;
    g_app_inst_factory_op_flag = true;
    apl.init(root_nodes, notificator_);    
}


} // testing
} // prd
