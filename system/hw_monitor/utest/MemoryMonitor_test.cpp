#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "SystemWrap_priv.h"
#include "MemoryMonitor.h"

using namespace testing;
using namespace bosch::hwmonitor;
using namespace bosch::hwmonitor::utils;
using namespace bosch::hwmonitor::dosinterface;

class MemoryMonitor_UT : public ::testing::Test
{
public:
    MemoryMonitor_UT() {};
    ~MemoryMonitor_UT() override {};
    void SetUp() override {
    }

    void TearDown() override {

    }

};

TEST_F(MemoryMonitor_UT, init_success)
{
    EXPECT_CALL(wrapper->_ipc, w_ChannelCreate(_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ConnectAttach(_,_,_,_,_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ChannelDestroy(_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_procmgr_value_notify_add(_,_,_,_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_procmgr_event_notify_delete(_)).Times(1).WillRepeatedly(Return(1));

    EXPECT_CALL(wrapper->_thread, w_pthread_create(_,_,_,_)).Times(1)
        .WillRepeatedly(DoAll(SetArgPointee<0>(~0), Return(0)));
    EXPECT_CALL(wrapper->_thread, w_pthread_join(_,_)).Times(1).WillRepeatedly(Return(1));

    MemoryMonitor* mm = new MemoryMonitor();
    EXPECT_TRUE(mm->initialize(5000));
    mm->release();
    delete mm;
}

TEST_F(MemoryMonitor_UT, init_failed_create_channel)
{
    EXPECT_CALL(wrapper->_ipc, w_ChannelCreate(_)).Times(1).WillRepeatedly(Return(-1));

    MemoryMonitor mm;
    EXPECT_FALSE(mm.initialize(50));
    mm.release();
}

TEST_F(MemoryMonitor_UT, init_failed_MsgRegisterEvent)
{
    EXPECT_CALL(wrapper->_ipc, w_MsgRegisterEvent(_,_)).Times(1).WillRepeatedly(Return(-1));

    MemoryMonitor mm;
    //EXPECT_FALSE(mm.initialize(50));
    mm.release();
}

TEST_F(MemoryMonitor_UT, init_failed_attach_channel)
{
    EXPECT_CALL(wrapper->_ipc, w_ChannelCreate(_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ConnectAttach(_,_,_,_,_)).Times(1).WillRepeatedly(Return(-1));
    EXPECT_CALL(wrapper->_ipc, w_ChannelDestroy(_)).WillRepeatedly(Return(1));

    MemoryMonitor mm;
    EXPECT_FALSE(mm.initialize(50));
    mm.release();
}

TEST_F(MemoryMonitor_UT, init_failed_value_notify_add)
{
    EXPECT_CALL(wrapper->_ipc, w_ChannelCreate(_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ConnectAttach(_,_,_,_,_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_ChannelDestroy(_)).Times(1).WillRepeatedly(Return(1));
    EXPECT_CALL(wrapper->_ipc, w_procmgr_value_notify_add(_,_,_,_)).WillRepeatedly(Return(-1));

    MemoryMonitor mm;
    EXPECT_FALSE(mm.initialize(50));

    mm.release();
}


TEST_F(MemoryMonitor_UT, actionHandlerThreadFunction_low_mem)
{
    EXPECT_CALL(wrapper->_epl, w_NvEpl_ReportError(_)).Times(1).WillRepeatedly(Return(SS_ReturnType_t::SS_E_OK));
    EXPECT_CALL(wrapper->_system, w_ClockCycles()).Times(1).WillRepeatedly(Return(~0));

    EXPECT_CALL(wrapper->_ipc, w_procmgr_value_current(_)).Times(2).WillRepeatedly(Return(50));
    EXPECT_CALL(wrapper->_ipc, w_MsgReceivePulse(_,_,_,_)).Times(1)
        .WillRepeatedly(Invoke([](int, void* pulse, int, _msg_info*) -> int {
            struct _pulse *p = (struct _pulse *) pulse;
            p->code = (_PULSE_CODE_MINAVAIL + 3);
            p->value.sival_int = 50;
            return 0;
        }));

    MemoryMonitor mm;
    mm.release();

    mm.actionHandlerThreadFunction();
}


TEST_F(MemoryMonitor_UT, actionHandlerThreadFunction_low_mem_failed)
{
    EXPECT_CALL(wrapper->_epl, w_NvEpl_ReportError(_)).Times(1).WillRepeatedly(Return(SS_ReturnType_t::SS_E_NOK));
    EXPECT_CALL(wrapper->_system, w_ClockCycles()).Times(1).WillRepeatedly(Return(~0));

    EXPECT_CALL(wrapper->_ipc, w_procmgr_value_current(_)).Times(2).WillRepeatedly(Return(50));
    EXPECT_CALL(wrapper->_ipc, w_MsgReceivePulse(_,_,_,_)).Times(1)
        .WillRepeatedly(Invoke([](int, void* pulse, int, _msg_info*) -> int {
            struct _pulse *p = (struct _pulse *) pulse;
            p->code = (_PULSE_CODE_MINAVAIL + 3);
            p->value.sival_int = 50;
            return 0;
        }));


    MemoryMonitor mm;
    mm.release();

    mm.actionHandlerThreadFunction();
}

TEST_F(MemoryMonitor_UT, actionHandlerThreadFunction_exit)
{
    EXPECT_CALL(wrapper->_ipc, w_MsgReceivePulse(_,_,_,_)).Times(1)
        .WillRepeatedly(Invoke([](int, void* pulse, int, _msg_info*) -> int {
            struct _pulse *p = (struct _pulse *) pulse;
            p->code = (_PULSE_CODE_MINAVAIL + 2);
            p->value.sival_int = 50;
            return 0;
        }));

    MemoryMonitor mm;
    mm.release();
    mm.actionHandlerThreadFunction();
}

TEST_F(MemoryMonitor_UT, actionHandlerThreadFunction_default)
{
    EXPECT_CALL(wrapper->_ipc, w_MsgReceivePulse(_,_,_,_)).Times(1)
        .WillRepeatedly(Invoke([](int, void* pulse, int, _msg_info*) -> int {
            struct _pulse *p = (struct _pulse *) pulse;
            p->code = (_PULSE_CODE_MINAVAIL + 4);
            p->value.sival_int = 50;
            return 0;
        }));

    MemoryMonitor mm;
    mm.release();
    mm.actionHandlerThreadFunction();
}

TEST_F(MemoryMonitor_UT, actionHandlerThreadFunction_receive_pulse_failed)
{
    EXPECT_CALL(wrapper->_ipc, w_MsgReceivePulse(_,_,_,_)).Times(1)
        .WillRepeatedly(Return(-1));

    MemoryMonitor mm;
    mm.release();
    mm.actionHandlerThreadFunction();
}

TEST_F(MemoryMonitor_UT, actionHandlerThreadFunction_receive_pulse_failed_thread)
{
    EXPECT_CALL(wrapper->_ipc, w_MsgReceivePulse(_,_,_,_))
        .WillRepeatedly(Invoke([](int, void* pulse, int, _msg_info*) -> int {
            struct _pulse *p = (struct _pulse *) pulse;
            p->code = (_PULSE_CODE_MINAVAIL + 4);
            p->value.sival_int = 50;
            return 0;
        }));

    MemoryMonitor mm;

    std::thread threadObj([=, &mm](){
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cout<<"mm.release <<<"<<std::endl;
        mm.release();
    }
    );
    threadObj.detach();

    mm.actionHandlerThreadFunction();
}

TEST_F(MemoryMonitor_UT, ThreadRun_failed)
{
    EXPECT_CALL(wrapper->_ipc, w_MsgReceivePulse(_,_,_,_)).Times(1)
        .WillRepeatedly(Return(-1));

    MemoryMonitor mm;
    mm.release();
    MemoryMonitor::threadRun(&mm);
    MemoryMonitor::threadRun(nullptr);
    blockSize(1024, nullptr);
}
