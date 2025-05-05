#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "SystemWrap_priv.h"
#include "CpuMonitor.h"
#include "SystemTypes.h"
//#include "mockcpp.hpp"

using namespace testing;
using namespace bosch::hwmonitor;
using namespace bosch::hwmonitor::utils;

#define CPU_CORE_NUM 12
class CpuMonitor_UT : public ::testing::Test
{
public:
    CpuMonitor_UT() {};
    ~CpuMonitor_UT() override {};
    void SetUp() override {
    }

    void TearDown() override {

    }

};

TEST_F(CpuMonitor_UT, init_success)
{
    EXPECT_CALL(wrapper->_thread, w_pthread_create(_,_,_,_)).Times(1)
    .WillRepeatedly(DoAll(SetArgPointee<0>(~0), Return(0)));
    EXPECT_CALL(wrapper->_thread, w_pthread_join(_,_)).Times(1).WillRepeatedly(Return(1));

    CpuMonitor* mm = new CpuMonitor();
    EXPECT_TRUE(mm->initialize(95));
    mm->release();
    delete mm;
}

TEST_F(CpuMonitor_UT, get_idle_sutime_success)
{
    EXPECT_CALL(wrapper->_system, w_open(_,_)).Times(1)
    .WillRepeatedly(Return(0));
    EXPECT_CALL(wrapper->_system, w_devctl(_,_,_,_,_)).Times(13)
    .WillOnce(Invoke([](int32_t, int32_t, void* dev_data_ptr, size_t, int32_t*) {
        procfs_info *_info = (procfs_info *)dev_data_ptr;
        _info->flags = 0;
        return EOK;
    }))
    .WillRepeatedly(Return(EOK));

    CpuMonitor mm;
    uint64_t start_idle_time[CPU_CORE_NUM] = {0};
    mm.get_idle_sutime(start_idle_time,CPU_CORE_NUM);
    mm.release();
}

TEST_F(CpuMonitor_UT, get_idle_sutime_devctl_fail)
{
    EXPECT_CALL(wrapper->_system, w_open(_,_)).Times(1)
    .WillRepeatedly(Return(0));
    EXPECT_CALL(wrapper->_system, w_devctl(_,_,_,_,_)).Times(1)
    .WillOnce(Return(ENG));

    CpuMonitor mm;
    mm._threshold = 95;
    uint64_t start_idle_time[CPU_CORE_NUM] = {0};
    mm.get_idle_sutime(start_idle_time,CPU_CORE_NUM);
}

TEST_F(CpuMonitor_UT, calculate_idle_load_success)
{
    EXPECT_CALL(wrapper->_system, w_open(_,_)).Times(2)
    .WillRepeatedly(Return(0));
    EXPECT_CALL(wrapper->_system, w_devctl(_,_,_,_,_)).Times(26)
    .WillOnce(Invoke([](int32_t, int32_t, void* dev_data_ptr, size_t, int32_t*) {
        procfs_info *_info = (procfs_info *)dev_data_ptr;
        _info->flags = 0;
        return EOK;
    }))
    .WillRepeatedly(Return(EOK));

    int32_t calc_interval = 2000;
    CpuMonitor mm;
    mm._threshold = 95;
    mm._bootTimeWait = 1;
    mm.calculate_idle_load(calc_interval);
}


TEST_F(CpuMonitor_UT, calculate_idle_load_success_report_diag)
{
    EXPECT_CALL(wrapper->_system, w_open(_,_)).Times(AtLeast(1))
    .WillRepeatedly(Return(0));
    EXPECT_CALL(wrapper->_system, w_devctl(_,_,_,_,_)).Times(AtLeast(1))
    .WillOnce(Invoke([](int32_t, int32_t, void* dev_data_ptr, size_t, int32_t*) {
        procfs_info *_info = (procfs_info *)dev_data_ptr;
        _info->flags = 0;
        return EOK;
    }))
    .WillRepeatedly(Return(EOK));

    int32_t calc_interval = 2000;
    CpuMonitor mm;
    mm._threshold = 100;
    mm._bootTimeWait = 1;
    mm._warnStatus   = true;
    mm.calculate_idle_load(calc_interval);
}


TEST_F(CpuMonitor_UT, calculate_idle_load_success_2)
{
    InSequence s;
    EXPECT_CALL(wrapper->_system, w_open(_,_)).Times(AtLeast(1))
    .WillRepeatedly(Return(0));
    EXPECT_CALL(wrapper->_system, w_devctl(_,_,_,_,_)).Times(AtLeast(1))
    .WillOnce(Invoke([](int32_t, int32_t, void* dev_data_ptr, size_t, int32_t*) {
        procfs_status *_info = (procfs_status *)dev_data_ptr;
        _info->flags = 0;
        _info->sutime = 1;
        return EOK;
    }))
    .WillRepeatedly(Invoke([](int32_t, int32_t, void* dev_data_ptr, size_t, int32_t*) {
        procfs_status *_info = (procfs_status *)dev_data_ptr;
        _info->flags = 0;
        _info->sutime = 1;
        return EOK;
    }));
    EXPECT_CALL(wrapper->_system, w_open(_,_)).Times(1)
    .WillRepeatedly(Return(0));
    EXPECT_CALL(wrapper->_system, w_devctl(_,_,_,_,_)).Times(13)
    .WillOnce(Invoke([](int32_t, int32_t, void* dev_data_ptr, size_t, int32_t*) {
        procfs_status *_info = (procfs_status *)dev_data_ptr;
        _info->flags = 0;
        _info->sutime = 1900;
        return EOK;
    }))
    .WillRepeatedly(Invoke([](int32_t, int32_t, void* dev_data_ptr, size_t, int32_t*) {
        procfs_status *_info = (procfs_status *)dev_data_ptr;
        _info->flags = 0;
        _info->sutime = ((2 << 64) -1);
        return EOK;
    }));

    int32_t calc_interval = 2000;
    CpuMonitor mm;
    mm._threshold = 95;
    mm._bootTimeWait = 1;
    mm.calculate_idle_load(calc_interval);
}


TEST_F(CpuMonitor_UT, calculate_idle_load_fail)
{

    EXPECT_CALL(wrapper->_system, w_open(_,_)).Times(1)
    .WillOnce(Return(0));
    EXPECT_CALL(wrapper->_system, w_devctl(_,_,_,_,_)).Times(2)
    .WillOnce(Invoke([](int32_t, int32_t, void* dev_data_ptr, size_t, int32_t*) {
        procfs_info *_info = (procfs_info *)dev_data_ptr;
        _info->flags = 0;
        return EOK;
    }))
    .WillRepeatedly(Return(ENG));

    int32_t calc_interval = 2000;
    CpuMonitor mm;
    mm.calculate_idle_load(calc_interval);
}

TEST_F(CpuMonitor_UT, calculate_idle_load_fail_sutime)
{
    InSequence s;

    EXPECT_CALL(wrapper->_system, w_open(_,_)).Times(1)
    .WillRepeatedly(Return(0));
    EXPECT_CALL(wrapper->_system, w_devctl(_,_,_,_,_)).Times(AtLeast(1))
    .WillRepeatedly(Return(EOK));
    EXPECT_CALL(wrapper->_system, w_open(_,_)).Times(1)
    .WillRepeatedly(Return(0));
    EXPECT_CALL(wrapper->_system, w_devctl(_,_,_,_,_)).Times(1)
    .WillOnce(Invoke([](int32_t, int32_t, void* dev_data_ptr, size_t, int32_t*) {
        procfs_info *_info = (procfs_info *)dev_data_ptr;
        _info->flags = 1;
        return EOK;
    }))
    .WillRepeatedly(Return(EOK));


    int32_t calc_interval = 2000;
    CpuMonitor mm;
    mm.calculate_idle_load(calc_interval);
}

TEST_F(CpuMonitor_UT, ThreadRun_failed)
{
    EXPECT_CALL(wrapper->_system, w_open(_,_)).Times(1)
    .WillRepeatedly(Return(-1));

    CpuMonitor mm;
    mm.release();
    CpuMonitor::threadRun(&mm);
    CpuMonitor::threadRun(nullptr);
}

TEST_F(CpuMonitor_UT, actionHandlerThreadFunction_fail)
{
    EXPECT_CALL(wrapper->_system, w_open(_,_)).Times(1)
    .WillRepeatedly(Return(0));
    EXPECT_CALL(wrapper->_system, w_devctl(_,_,_,_,_)).Times(1)
    .WillOnce(Invoke([](int32_t, int32_t, void* dev_data_ptr, size_t, int32_t*) {
        procfs_info *_info = (procfs_info *)dev_data_ptr;
        _info->flags = 1;
        return EOK;
    }));

    //int32_t calc_interval = 2000;
    CpuMonitor mm;
    mm._threshold = 95;
    mm.actionHandlerThreadFunction();
}

TEST_F(CpuMonitor_UT, actionHandlerThreadFunction_success)
{
    EXPECT_CALL(wrapper->_system, w_open(_,_)).Times(AtLeast(1))
    .WillRepeatedly(Return(0));
    EXPECT_CALL(wrapper->_system, w_devctl(_,_,_,_,_)).Times(AtLeast(1))
    .WillRepeatedly(Return(EOK));

    CpuMonitor mm;
    mm._threshold = 95;
    mm._stop = true;
    mm.actionHandlerThreadFunction();
}



