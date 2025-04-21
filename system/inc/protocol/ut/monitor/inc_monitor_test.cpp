#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <google/stub.h>
#include "monitor/inc_monitor.h"
#include "inc_protocol/inc_router.h"

namespace platform {
namespace inc {
namespace test {

class IncMonitorTest : public ::testing::Test {
protected:
    void SetUp() override {
    }

    void TearDown() override {
    }

    IncMonitor monitor;
};

static sem_t *sem_open_stub (const char *__name, int __oflag, ...)
{
    return (sem_t *)1;
}

static void *mmap_stub(void *addr, size_t length, int prot, int flags, int fd, off_t offset)
{
    return static_cast<void*>(MAP_FAILED);
}

// Test initialization and singleton pattern
TEST_F(IncMonitorTest, init) {
    // mock mmap error
    Stub stub;
    stub.set(sem_open, sem_open_stub);
    stub.set(mmap, mmap_stub);

    monitor.init("inc_ut");
    monitor._monitor_sem = SEM_FAILED;
    stub.reset(mmap);
    stub.reset(sem_open);

    stub.set(mmap, mmap_stub);
    monitor.init("inc_ut");
    stub.reset(mmap);

}

int ftruncate_stub(int fd, off_t length)
{
    return -1;
}
int shm_open_stub(const char *name, int oflag, mode_t mode)
{
    return -1;
}

TEST_F(IncMonitorTest, initShm) {
    // mock mmap error
    Stub stub;
    stub.set(ftruncate, ftruncate_stub);
    monitor._user_name = "INC_UT_SHM_ERR";
    monitor.initShm();
    stub.reset(ftruncate);
    
    stub.set(shm_open, shm_open_stub);
    monitor.initShm();
    stub.reset(shm_open);
}

TEST_F(IncMonitorTest, monitorShmLoop) {
    // _monitor_sem == SEM_FAILED
    monitor.monitorShmLoop();

    monitor.init("UT_monitorShmLoop");
    monitor.start();

    // MON_CMD_QRY_TRANS_STATUS
    monitor._monitor_shm->monitor_cmd.cmd = MON_CMD_QRY_TRANS_STATUS;
    static_cast<void>(sem_post(monitor._monitor_sem));
    std::this_thread::sleep_for(std::chrono::milliseconds(1100));

    
    // MON_CMD_QRY_TRANS_DELAY
    static_cast<void>(sem_wait(monitor._monitor_sem));
    monitor._monitor_shm->monitor_cmd.cmd = MON_CMD_QRY_TRANS_DELAY;
    static_cast<void>(sem_post(monitor._monitor_sem));
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    // MON_CMD_QRY_EINC_ERR
    static_cast<void>(sem_wait(monitor._monitor_sem));
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    monitor._monitor_shm->monitor_cmd.cmd = MON_CMD_QRY_EINC_ERR;
    static_cast<void>(sem_post(monitor._monitor_sem));
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    static_cast<void>(sem_wait(monitor._monitor_sem));

    monitor.stop();
}

TEST_F(IncMonitorTest, raiseError) {
    monitor.raiseError(TARGET_NODE_INVALID, 0, 0, ERR_OTHER_INTERNAL_ERR);
}

TEST_F(IncMonitorTest, endDelayTest) {

    monitor._delay_status_map[0].inDelayTest = true;
    monitor.endDelayTest(0);

    monitor._delay_status_map[0].inDelayTest = false;
    monitor.endDelayTest(0);
}

TEST_F(IncMonitorTest, recordDelay) {
    // Invalid node id
    monitor.recordDelay(TARGET_NODE_INVALID);

    // // Invalid delay
    // monitor.recordDelay(TARGET_NODE_INVALID, 1, 0);

    // monitor.recordDelay(TARGET_NODE_MASTER_MCU, 0, 100);

    // monitor.recordDelay(TARGET_NODE_MASTER_MCU, 0, 99);

    // monitor.recordDelay(TARGET_NODE_MASTER_MCU, 0, 101);
}

TEST_F(IncMonitorTest, recordEincLog) {
    std::vector<uint8_t> test_data(EINC_LOG_MAX_LEN + 1, 0);
    monitor.recordEincLog(TARGET_NODE_MASTER_MCU, test_data.data(), test_data.size());
}

TEST_F(IncMonitorTest, countMsg) {
    // countUpMsg
    monitor.countUpMsg(0, TARGET_NODE_MASTER_SOC, 0);

    // countUpErrMsg
    monitor.countUpErrMsg(0, TARGET_NODE_INVALID, CHAN_ID_INC_INTERNAL);
    monitor.countUpErrMsg(0, TARGET_NODE_MASTER_SOC, 0);

    // countDownMsg
    monitor.countDownMsg(0, TARGET_NODE_INVALID, CHAN_ID_INC_INTERNAL);
    monitor.countDownMsg(0, TARGET_NODE_MASTER_SOC, 0);
    monitor.countDownMsg(0, TARGET_NODE_MASTER_MCU, 0);
    monitor.countDownMsg(0, TARGET_NODE_MASTER_MCU, 0);

    // countDownErrMsg
    monitor.countDownErrMsg(0, TARGET_NODE_MASTER_SOC, 0);
}

TEST_F(IncMonitorTest, fillShmTransStat) {
    monitor.init("UT_fillShmTransStat");
    uint16_t key = 0;
    for (size_t i = 0; i < (MON_SHM_NUM_CHANNEL * MON_SHM_NUM_MSG_PER_CHANNEL) + 1; i++)
    {
        TransceiveStatT test_data;
        monitor._statistics[TARGET_NODE_MASTER_MCU].insert(std::make_pair(key, test_data));
        key++;
    }

    monitor.fillShmTransStat(TARGET_NODE_MASTER_MCU);

    for (size_t i = 0; i < ERR_HISTORY_MAX_NUM + 1; i++)
    {
        TransceiveErrT test_data;
        monitor._err_history_map[TARGET_NODE_MASTER_MCU].insert(test_data);
    }
    monitor._err_history_map[TARGET_NODE_MASTER_MCU].print();
    monitor.fillShmEincErr(TARGET_NODE_MASTER_MCU);
    monitor.stop();
}

TEST_F(IncMonitorTest, CircularBuffer) {
    CircularBuffer<int32_t, 10> tBuffer;
    EXPECT_EQ(tBuffer.max_size(), 10);

    try
    {
        int32_t x = tBuffer[11];
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    int32_t y = tBuffer[0];
    EXPECT_EQ(y, 0);

    const CircularBuffer<int32_t, 10> tcBuffer;
    const int32_t z = tcBuffer[0];
    EXPECT_EQ(z, 0);

    try
    {
        const int32_t err_z = tcBuffer[11];
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
}

}  // namespace test
}  // namespace inc
}  // namespace platform 
