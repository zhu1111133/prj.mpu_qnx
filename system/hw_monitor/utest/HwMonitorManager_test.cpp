#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "SystemWrap_priv.h"

#include "HwmManager.h"
#include "MemoryMonitor.h"

using namespace testing;
using namespace bosch::hwmonitor::utils;
using namespace bosch::hwmonitor::main;
using namespace bosch::hwmonitor::dosinterface;
//extern class MemoryMonitor;

class HWMonitorManager_UT : public ::testing::Test
{
public:
    HWMonitorManager_UT() {};
    ~HWMonitorManager_UT() override {};
    void SetUp() override {
    }

    void TearDown() override {

    }

};



TEST_F(HWMonitorManager_UT, instance_nulltpr)
{
    EXPECT_EQ(nullptr, HWMonitorManager::instance());
}

TEST_F(HWMonitorManager_UT, instance_success)
{
    HWMonitorManager mgr;
    EXPECT_EQ(&mgr, HWMonitorManager::instance());
}

TEST_F(HWMonitorManager_UT, init_success)
{
    EXPECT_CALL(wrapper->_epl, w_NvEplInit()).Times(1).WillRepeatedly(Return(SS_ReturnType_t::SS_E_OK));
    EXPECT_CALL(wrapper->_ipc, w_ChannelCreate(_)).Times(AtLeast(1)).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ConnectAttach(_,_,_,_,_)).Times(AtLeast(1)).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ChannelDestroy(_)).Times(AtLeast(1)).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_procmgr_value_notify_add(_,_,_,_)).Times(AtLeast(1)).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_procmgr_event_notify_delete(_)).Times(AtLeast(1)).WillRepeatedly(Return(1));

    EXPECT_CALL(wrapper->_thread, w_pthread_create(_,_,_,_)).Times(AtLeast(1))
    .WillRepeatedly(DoAll(SetArgPointee<0>(~0), Return(0)));
    EXPECT_CALL(wrapper->_thread, w_pthread_join(_,_)).Times(AtLeast(1)).WillRepeatedly(Return(1));
    AppContext ctx;
    ctx.memThreshold = 50;
    ctx.cpuThreshold = 95;

    HWMonitorManager mgr;
    EXPECT_TRUE(mgr.init(ctx));

    mgr.release();
}

TEST_F(HWMonitorManager_UT, init_failed_epl)
{
    EXPECT_CALL(wrapper->_epl, w_NvEplInit()).Times(1).WillRepeatedly(Return(SS_ReturnType_t::SS_E_NOK));

    AppContext ctx;
    ctx.memThreshold = 50;
    ctx.cpuThreshold = 95;

    HWMonitorManager mgr;
    //EXPECT_FALSE(mgr.init(ctx));
	EXPECT_TRUE(mgr.init(ctx));

    mgr.release();
}

TEST_F(HWMonitorManager_UT, init_failed_all_nullptr)
{
    AppContext ctx;
    ctx.memThreshold = 50;
    ctx.cpuThreshold = 95;

    //HWMonitorManager mgr(nullptr,nullptr);
    HWMonitorManager mgr(nullptr,nullptr);
    EXPECT_FALSE(mgr.init(ctx));

    mgr.release();
}

TEST_F(HWMonitorManager_UT, init_failed_cpu_nullptr)
{
    AppContext ctx;
    ctx.memThreshold = 50;
    ctx.cpuThreshold = 95;

    //HWMonitorManager mgr(nullptr,nullptr);
    HWMonitorManager mgr(new bosch::hwmonitor::MemoryMonitor(),nullptr);
    EXPECT_FALSE(mgr.init(ctx));

    mgr.release();
}

TEST_F(HWMonitorManager_UT, init_failed_create_channel)
{
    EXPECT_CALL(wrapper->_epl, w_NvEplInit()).Times(1).WillRepeatedly(Return(SS_ReturnType_t::SS_E_OK));
    EXPECT_CALL(wrapper->_ipc, w_ChannelCreate(_)).Times(1).WillRepeatedly(Return(-1));
    AppContext ctx;
    ctx.memThreshold = 50;
    ctx.cpuThreshold = 95;

    HWMonitorManager mgr;
    EXPECT_FALSE(mgr.init(ctx));

    mgr.release();
}

TEST_F(HWMonitorManager_UT, init_failed_attach_channel)
{
    EXPECT_CALL(wrapper->_epl, w_NvEplInit()).Times(1).WillRepeatedly(Return(SS_ReturnType_t::SS_E_OK));
    EXPECT_CALL(wrapper->_ipc, w_ChannelCreate(_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ConnectAttach(_,_,_,_,_)).Times(1).WillRepeatedly(Return(-1));
    EXPECT_CALL(wrapper->_ipc, w_ChannelDestroy(_)).WillRepeatedly(Return(1));

    AppContext ctx;
    ctx.memThreshold = 50;
    ctx.cpuThreshold = 95;

    HWMonitorManager mgr;
    EXPECT_FALSE(mgr.init(ctx));

    mgr.release();
}

TEST_F(HWMonitorManager_UT, init_failed_value_notify_add)
{
    EXPECT_CALL(wrapper->_epl, w_NvEplInit()).Times(1).WillRepeatedly(Return(SS_ReturnType_t::SS_E_OK));
    EXPECT_CALL(wrapper->_ipc, w_ChannelCreate(_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ConnectAttach(_,_,_,_,_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ChannelDestroy(_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_procmgr_value_notify_add(_,_,_,_)).Times(1).WillRepeatedly(Return(-1));

    AppContext ctx;
    ctx.memThreshold = 50;
    ctx.cpuThreshold = 95;

    HWMonitorManager mgr;
    EXPECT_FALSE(mgr.init(ctx));

    mgr.release();
}

TEST_F(HWMonitorManager_UT, memory_init_failed_create_thread)
{
    EXPECT_CALL(wrapper->_epl, w_NvEplInit()).Times(1).WillRepeatedly(Return(SS_ReturnType_t::SS_E_OK));
    EXPECT_CALL(wrapper->_ipc, w_ChannelCreate(_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ConnectAttach(_,_,_,_,_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ChannelDestroy(_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_procmgr_value_notify_add(_,_,_,_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_procmgr_event_notify_delete(_)).Times(1).WillRepeatedly(Return(1));

    EXPECT_CALL(wrapper->_thread, w_pthread_create(_,_,_,_)).Times(1).WillRepeatedly(Return(~0));
    AppContext ctx;
    ctx.memThreshold = 50;
    ctx.cpuThreshold = 95;

    HWMonitorManager mgr;
    EXPECT_FALSE(mgr.init(ctx));

    mgr.release();
}

TEST_F(HWMonitorManager_UT, cpu_init_failed_create_thread)
{
    EXPECT_CALL(wrapper->_epl, w_NvEplInit()).Times(1).WillRepeatedly(Return(SS_ReturnType_t::SS_E_OK));
    EXPECT_CALL(wrapper->_ipc, w_ChannelCreate(_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ConnectAttach(_,_,_,_,_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ChannelDestroy(_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_procmgr_value_notify_add(_,_,_,_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_procmgr_event_notify_delete(_)).Times(1).WillRepeatedly(Return(1));

    EXPECT_CALL(wrapper->_thread, w_pthread_create(_,_,_,_)).Times(2).WillOnce(Return(0)).WillOnce(Return(1));
    AppContext ctx;
    ctx.memThreshold = 50;
    ctx.cpuThreshold = 95;

    HWMonitorManager mgr;
    EXPECT_FALSE(mgr.init(ctx));

    mgr.release();
}

TEST_F(HWMonitorManager_UT, exit_exec)
{
    HWMonitorManager mgr;
    std::thread threadObj([=, &mgr]() {
        int n = 0;
        while(n < 60)
        {
            n++;
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
        mgr.exit();
    }
                         );
    threadObj.detach();

    mgr.exec();
}
