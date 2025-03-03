#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"

#include "lr/Launcher.hpp"

#define private public
#define protected public
#include "sm/SysMonitor.hpp"
#include "sm/PidTracer.hpp"
#include "sm/Component.hpp"
#undef protected
#undef private
#include "utils/PrdFdbus.h"
#include "apl/ApplicationLauncher.hpp"
#include "utils/Expectations.hpp"
#include "mocks/Mock_ILauncher.hpp"
#include "mocks/Mock_ISelfTerminatedHandler.hpp"
#include "mocks/MockSelfAppStateManager.hpp"
#include "mocks/Mock_IProcessFd.hpp"
#include "node_parser/PrdCfgUtils.hpp"
#include "ParserFactory.hpp"
#include "NodeDepAdjuster.hpp"
#include "NodeChecker.hpp"

using ::testing::Return;
using ::testing::NiceMock;

extern prd::node_parser::PrdCfgUtils g_prd_cfg_utils;

namespace prd
{
namespace testing
{
class ComponentTest : public ::testing::Test
{
public:
    ComponentTest()
    : handler_{} 
    , self_app_state_mgr_{}
    , iprocfd_{}
    , tracer_{g_prd_cfg_utils, launcher_, handler_, worker_, self_app_state_mgr_, iprocfd_}
    {
        worker_.start();
    }
    ~ComponentTest() noexcept override
    {
        worker_.exit(1);
        worker_.join();
    }

    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {

    }

    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {

    }

protected:
    CBaseWorker worker_;

    Mock_ILauncher launcher_;
    Mock_ISelfTerminatedHandler handler_;
    MockSelfAppStateManager self_app_state_mgr_;
    NiceMock<Mock_IProcessFd> iprocfd_;
    sm::PidTracer tracer_;
};

TEST_F(ComponentTest, SelfComponent)
{
    EXPECT_CALL(handler_, handle_self_termination)
        .WillRepeatedly(Return());
    
    std::string name = "SelfComponent_name";
    sm::SelfComponent selfComponent(name,AppInstId::FIRST_VALID_ID,sm::Component::State::RUNNING,ResetLevel::SOC, MonitorTimeout::MONITOR_PROCESS_DONE, MonitorTimeoutAction::NO_ACTION);
    selfComponent.handle_implicated_process_crashed(tracer_);
    selfComponent.do_handle_crashed(tracer_);
    selfComponent.state_str();
}

TEST_F(ComponentTest, handle_implicted_processInBothContainer)
{
    tracer_.init();   
    ASSERT_GT(tracer_.exm_container_.size(), 0u);
    auto exm = tracer_.exm_container_.front();
    sm::SelfComponent self{
        exm->name(),
        AppInstId::FIRST_VALID_ID,
        sm::Component::State::RUNNING,
        ResetLevel::SOC,
        MonitorTimeout::MONITOR_PROCESS_DONE,
        MonitorTimeoutAction::NO_ACTION};

    ASSERT_TRUE(self.check_in_exm(tracer_));
    self.handle_implicated_process_crashed(tracer_);
}

TEST_F(ComponentTest, check_in_exm_empty_container)
{
    // empty and not found
    {
        sm::ExmComponent component{
            "app1",
            AppInstId::FIRST_VALID_ID,
            sm::Component::State::RUNNING,
            ResetLevel::NO_RST,
            MonitorTimeout::MONITOR_PROCESS_DONE,
            MonitorTimeoutAction::NO_ACTION};
        auto result = component.check_in_exm(tracer_);
        ASSERT_FALSE(result);
    }
}

TEST_F(ComponentTest, check_in_exm)
{
    auto pcomponent{ new sm::ExmComponent(
        "app1",
        AppInstId::FIRST_VALID_ID,
        sm::Component::State::RUNNING,
        ResetLevel::NO_RST,
        MonitorTimeout::MONITOR_PROCESS_DONE,
        MonitorTimeoutAction::NO_ACTION)};
    
    auto pcomponent1{ new sm::ExmComponent(
        "test1",
        AppInstId::FIRST_VALID_ID,
        sm::Component::State::RUNNING,
        ResetLevel::NO_RST,
        MonitorTimeout::MONITOR_PROCESS_DONE,
        MonitorTimeoutAction::NO_ACTION)}; 
    tracer_.exm_container_.push_back(pcomponent);
    tracer_.exm_container_.push_back(pcomponent1);
    constexpr size_t expect_size_2{2};
    ASSERT_EQ(tracer_.exm_container_.size(), expect_size_2);
    
    // found
    {
        sm::ExmComponent component{
            "app1",
            AppInstId::FIRST_VALID_ID,
            sm::Component::State::RUNNING,
            ResetLevel::NO_RST,
            MonitorTimeout::MONITOR_PROCESS_DONE,
            MonitorTimeoutAction::NO_ACTION};
        auto result = component.check_in_exm(tracer_);
        ASSERT_TRUE(result);
    }

    // not found
    {
        sm::ExmComponent component{
            "not_existed",
            AppInstId::FIRST_VALID_ID,
            sm::Component::State::RUNNING,
            ResetLevel::NO_RST,
            MonitorTimeout::MONITOR_PROCESS_DONE,
            MonitorTimeoutAction::NO_ACTION};
        auto result = component.check_in_exm(tracer_);
        ASSERT_FALSE(result);
    }
}

TEST_F(ComponentTest, do_handle_crashed)
{
    auto pcomponent{ new sm::ExmComponent(
        "app1",
        AppInstId::FIRST_VALID_ID,
        sm::Component::State::RUNNING,
        ResetLevel::NO_RST,
        MonitorTimeout::MONITOR_PROCESS_DONE,
        MonitorTimeoutAction::NO_ACTION)};
    tracer_.exm_container_.push_back(pcomponent);
    ASSERT_EQ(tracer_.exm_container_.size(), 1u);

    {
        sm::ExmComponent component{
            "app1",
            AppInstId::FIRST_VALID_ID,
            sm::Component::State::RUNNING,
            ResetLevel::NO_RST,
            MonitorTimeout::MONITOR_PROCESS_DONE,
            MonitorTimeoutAction::NO_ACTION};
        component.do_handle_crashed(tracer_);
    }
}

TEST_F(ComponentTest, state_str_unknown)
{
    sm::Component::State state{static_cast<sm::Component::State>(100)};
    sm::ExmComponent component{
        "app1",
        AppInstId::FIRST_VALID_ID,
        state,
        ResetLevel::NO_RST,
        MonitorTimeout::MONITOR_PROCESS_DONE,
        MonitorTimeoutAction::NO_ACTION};
    EXPECT_EQ("unknown", component.state_str());
}

TEST_F(ComponentTest, ExmComponentNotAttached)
{
    sm::ExmComponent component{
        "not_attached",
        AppInstId::FIRST_VALID_ID,
        sm::Component::State::RUNNING,
        ResetLevel::NO_RST,
        MonitorTimeout::MONITOR_PROCESS_DONE,
        MonitorTimeoutAction::NO_ACTION};
    
    component.do_service_restart(tracer_);
    component.do_handle_crashed(tracer_);

}

TEST_F(ComponentTest, state_str)
{
    sm::ExmComponent component{
        "app1",
        AppInstId::FIRST_VALID_ID,
        sm::Component::State::GETTING_PID,
        ResetLevel::NO_RST,
        MonitorTimeout::MONITOR_PROCESS_DONE,
        MonitorTimeoutAction::NO_ACTION};
    EXPECT_EQ("GETTING_PID", component.state_str());

    component.set_state(sm::Component::State::NO_OPERATION);
    EXPECT_EQ("NO_OPERATION", component.state_str());

    component.set_state(sm::Component::State::RUNNING);
    EXPECT_EQ("RUNNING", component.state_str());

    component.set_state(sm::Component::State::STARTING);
    EXPECT_EQ("STARTING", component.state_str());

    component.set_state(sm::Component::State::TERMINATED);
    EXPECT_EQ("TERMINATED", component.state_str());
}

}
}
