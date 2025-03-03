#include <iostream>
#include <memory>

#include "NvEpl.h"

#include "einc_log.h"
#include "einc_config.h"
#include "einc_safety_err.h"
#include "einc_safety_handler.h"
#include "einc_monitor.h"
#include "einc_data_handler.h"
#include "einc_monitor_shared.h"
#include "einc_err.h"
#include "gtest/gtest.h"
#include "einc_task.h"

using namespace wave3::einc;

class TestSafety: public ::testing::Test
{
protected:
    void SetUp() override {
        EincLoggerContext::getInstance().createLogger(std::make_shared<EincAraLogger>("EINC", "EINC Server Log"),
                                                  LOG_LEVEL_DEBUG);
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
        sem_unlink(MON_SEM_NAME.c_str());
        shm_unlink(MON_SHM_NAME.c_str());
    }
    
    std::string _basic_config_file = "einc/einc_basic_config_ut.json";
};

TEST_F(TestSafety, tc1_internalToSafetyErr)
{
    uint32_t safety_err = EincSafetyHandler::getInstance()->internalToSafetyErr(
        ERR_FILE_NOT_EXIST, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EXPECT_EQ(safety_err, EINC_EPL_ERRCODE_SYSYEM_ERR | (TARGET_NODE_MASTER_MCU << 16 & 0x00ff0000) |  (CHAN_ID_SYSTEM_STATE<< 8 & 0x0000ff00));

    safety_err = EincSafetyHandler::getInstance()->internalToSafetyErr(
        ERR_PARSE_FILE, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EXPECT_EQ(safety_err, EINC_EPL_ERRCODE_SYSYEM_ERR | (TARGET_NODE_MASTER_MCU << 16 & 0x00ff0000) |  (CHAN_ID_SYSTEM_STATE<< 8 & 0x0000ff00));

    safety_err = EincSafetyHandler::getInstance()->internalToSafetyErr(
        ERR_INVALID_NETWORK_CONFIG, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EXPECT_EQ(safety_err, EINC_EPL_ERRCODE_SYSYEM_ERR | (TARGET_NODE_MASTER_MCU << 16 & 0x00ff0000) |  (CHAN_ID_SYSTEM_STATE<< 8 & 0x0000ff00));

    safety_err = EincSafetyHandler::getInstance()->internalToSafetyErr(
        ERR_INVALID_NETWORK_PARAM, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EXPECT_EQ(safety_err, EINC_EPL_ERRCODE_SYSYEM_ERR | (TARGET_NODE_MASTER_MCU << 16 & 0x00ff0000) |  (CHAN_ID_SYSTEM_STATE<< 8 & 0x0000ff00));

    safety_err = EincSafetyHandler::getInstance()->internalToSafetyErr(
        ERR_E2E_CHECK_COUNTER, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EXPECT_EQ(safety_err, EINC_EPL_ERRCODE_E2E_COUNTER_ERR | (TARGET_NODE_MASTER_MCU << 16 & 0x00ff0000) |  (CHAN_ID_SYSTEM_STATE<< 8 & 0x0000ff00));

    safety_err = EincSafetyHandler::getInstance()->internalToSafetyErr(
        ERR_E2E_CHECK_CRC, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EXPECT_EQ(safety_err, EINC_EPL_ERRCODE_CRC_VERIFY_FAIL | (TARGET_NODE_MASTER_MCU << 16 & 0x00ff0000) |  (CHAN_ID_SYSTEM_STATE<< 8 & 0x0000ff00));

    safety_err = EincSafetyHandler::getInstance()->internalToSafetyErr(
        ERR_LINK_LOST, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EXPECT_EQ(safety_err, EINC_EPL_ERRCODE_LINK_LOST | (TARGET_NODE_MASTER_MCU << 16 & 0x00ff0000) |  (CHAN_ID_SYSTEM_STATE<< 8 & 0x0000ff00));

    safety_err = EincSafetyHandler::getInstance()->internalToSafetyErr(
        ERR_SEND_FAIL, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EXPECT_EQ(safety_err, EINC_EPL_ERRCODE_TRX_FAIL | (TARGET_NODE_MASTER_MCU << 16 & 0x00ff0000) |  (CHAN_ID_SYSTEM_STATE<< 8 & 0x0000ff00));

    safety_err = EincSafetyHandler::getInstance()->internalToSafetyErr(
        ERR_SEND_NOT_COMPLETE, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EXPECT_EQ(safety_err, EINC_EPL_ERRCODE_TRX_FAIL | (TARGET_NODE_MASTER_MCU << 16 & 0x00ff0000) |  (CHAN_ID_SYSTEM_STATE<< 8 & 0x0000ff00));

    safety_err = EincSafetyHandler::getInstance()->internalToSafetyErr(
        ERR_RECV_TIMEOUT, TARGET_NODE_SLAVE_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EXPECT_EQ(safety_err, EINC_EPL_ERRCODE_TRX_FAIL | (TARGET_NODE_SLAVE_MCU << 16 & 0x00ff0000) |  (CHAN_ID_SYSTEM_STATE<< 8 & 0x0000ff00));
}

TEST_F(TestSafety, tc2_raiseSafetyError)
{
    EincSafetyHandler::getInstance()->raiseSafetyError(
        0x987, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);

    EincSafetyHandler::getInstance()->raiseSafetyError(
        ERR_RECV_TIMEOUT, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);

    EXPECT_EQ(EincSafetyHandler::getInstance()->_map_safety_debounce.size(), 0);
    EincSafetyHandler::getInstance()->setupSafetyDebounceMap();
    EXPECT_EQ(EincSafetyHandler::getInstance()->_map_safety_debounce.size(), 0);

    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincSafetyHandler::getInstance()->setupSafetyDebounceMap();
    EXPECT_NE(EincSafetyHandler::getInstance()->_map_safety_debounce.size(), 0);

    _nvepl_report_ret = SS_E_OK;
    EincSafetyHandler::getInstance()->raiseSafetyError(
        ERR_E2E_CHECK_COUNTER, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EincSafetyHandler::getInstance()->raiseSafetyError(
        ERR_E2E_CHECK_COUNTER, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EincSafetyHandler::getInstance()->raiseSafetyError(
        ERR_E2E_CHECK_COUNTER, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);

    _nvepl_report_ret = SS_E_NOK;
    EincSafetyHandler::getInstance()->raiseSafetyError(
        ERR_E2E_CHECK_CRC, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EincSafetyHandler::getInstance()->raiseSafetyError(
        ERR_E2E_CHECK_CRC, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);
    EincSafetyHandler::getInstance()->raiseSafetyError(
        ERR_E2E_CHECK_CRC, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);

    _nvepl_report_ret = SS_E_NOK;
    EincSafetyHandler::getInstance()->raiseSafetyError(
        ERR_RECV_TIMEOUT, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);

    EincSafetyHandler::getInstance()->raiseSafetyError(
        ERR_INVALID_MULTI_FRAME, TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, COMM_MODE_ASYNC);

    EincSafetyHandler::getInstance()->_map_safety_debounce.clear();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestSafety, tc3_parseSafetyConfig)
{
    EincSafetyHandler::getInstance()->parseSafetyConfig();
    EXPECT_EQ(EincSafetyHandler::getInstance()->_map_mon_cyclic_msg.size(), 3);
    EincSafetyHandler::getInstance()->_map_mon_cyclic_msg.clear();

    CyclicMsgT msg_config = EincSafetyHandler::_vec_cyclic_msg_config[0];
    std::shared_ptr<MonitorCyclicMsg> ptr_mon_c_msg = std::make_shared<MonitorCyclicMsg>(msg_config);
    uint32_t key = static_cast<uint32_t>((msg_config.origin_node << 16 & 0x00ff0000) | (msg_config.ch_id << 8 & 0x0000ff00) | (msg_config.msg_id & 0x000000ff));
    EincSafetyHandler::getInstance()->_map_mon_cyclic_msg.insert(std::pair<uint32_t, std::shared_ptr<MonitorCyclicMsg>>(key, ptr_mon_c_msg));
    EXPECT_EQ(EincSafetyHandler::getInstance()->_map_mon_cyclic_msg.size(), 1);
    EincSafetyHandler::getInstance()->parseSafetyConfig();
    EXPECT_EQ(EincSafetyHandler::getInstance()->_map_mon_cyclic_msg.size(), 3);

    EincSafetyHandler::getInstance()->_map_mon_cyclic_msg.clear();
    EincSafetyHandler::_vec_cyclic_msg_config[0].monitored = false;
    EincSafetyHandler::getInstance()->parseSafetyConfig();
    EXPECT_EQ(EincSafetyHandler::getInstance()->_map_mon_cyclic_msg.size(), 2);
    EincSafetyHandler::_vec_cyclic_msg_config[0].monitored = true;

    EincSafetyHandler::getInstance()->setRecvCyclicMsg(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, 0x01);
    EincSafetyHandler::getInstance()->setRecvCyclicMsg(TARGET_NODE_MASTER_MCU, CHAN_ID_FM, 0x03);

    EincSafetyHandler::getInstance()->_map_mon_cyclic_msg.clear();
}

TEST_F(TestSafety, tc4_startCyclicMsgMonitor)
{
    EincSafetyHandler::getInstance()->init();
    EXPECT_EQ(EincSafetyHandler::getInstance()->_map_mon_cyclic_msg.size(), 3);

    EincSafetyHandler::getInstance()->start();

    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    EincSafetyHandler::getInstance()->stop();
}

TEST_F(TestSafety, tc4_2_raiseTimeoutError)
{
    CyclicMsgT msg_config = EincSafetyHandler::_vec_cyclic_msg_config[0];
    std::shared_ptr<MonitorCyclicMsg> ptr_mon_c_msg = std::make_shared<MonitorCyclicMsg>(msg_config);
    _nvepl_report_ret = SS_E_OK;
    ptr_mon_c_msg->raiseTimeoutError(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, 0x02);

    _nvepl_report_ret = SS_E_NOK;
    ptr_mon_c_msg->raiseTimeoutError(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, 0x02);

    _nvepl_report_ret = SS_E_OK;
}

TEST_F(TestSafety, tc5_EincMonitorInit)
{
    EincMonitor::getInstance()->init();//make sure semphore exist
    EincMonitor::getInstance()->init(); 

    sem_unlink(MON_SEM_NAME.c_str());
    shm_unlink(MON_SHM_NAME.c_str());
    EincMonitor::getInstance()->init();

    EincMonitor::getInstance()->_do_monitor_loop = true;
    EincMonitor::getInstance()->start();
    std::this_thread::sleep_for(std::chrono::seconds(2));
    EincMonitor::getInstance()->_do_monitor_loop = false;
    std::this_thread::sleep_for(std::chrono::seconds(2));
}

TEST_F(TestSafety, tc6_monitorLoop)
{
    EincMonitor::monitorLoop(nullptr);
    sem_unlink(MON_SEM_NAME.c_str());
    shm_unlink(MON_SHM_NAME.c_str());
    EincMonitor::getInstance()->init();
    EincMonitor::getInstance()->start();

    std::this_thread::sleep_for(std::chrono::seconds(3));

    EincMonitor::getInstance()->_do_monitor_loop = false;
    std::this_thread::sleep_for(std::chrono::seconds(2));
}

TEST_F(TestSafety, tc6_2_monitorShmLoop)
{
    EincMonitor::monitorShmLoop(nullptr);

    sem_unlink(MON_SEM_NAME.c_str());
    shm_unlink(MON_SHM_NAME.c_str());
    EincMonitor::getInstance()->init();
    EincMonitor::getInstance()->_do_monitor_shm_loop = true;

    EincMonitor::getInstance()->_monitor_shm->monitor_cmd.cmd = MON_CMD_QRY_TRANS_STATUS;

    std::thread th([](){
        std::this_thread::sleep_for(std::chrono::seconds(2));
        EincMonitor::getInstance()->_do_monitor_shm_loop = false;
    });
    th.detach();
    
    sem_post(EincMonitor::getInstance()->_monitor_sem);
    EincMonitor::monitorShmLoop(EincMonitor::getInstance()->_instance);
}

TEST_F(TestSafety, tc6_3_monitorShmLoop)
{
    EincMonitor::monitorShmLoop(nullptr);

    sem_unlink(MON_SEM_NAME.c_str());
    shm_unlink(MON_SHM_NAME.c_str());
    EincMonitor::getInstance()->init();
    EincMonitor::getInstance()->_do_monitor_shm_loop = true;

    std::thread th([](){
        std::this_thread::sleep_for(std::chrono::seconds(2));
        EincMonitor::getInstance()->_do_monitor_shm_loop = false;
    });
    th.detach();

    EincMonitor::getInstance()->_monitor_shm->monitor_cmd.cmd = MON_CMD_QRY_TRANS_DELAY;

    sem_post(EincMonitor::getInstance()->_monitor_sem);
    EincMonitor::monitorShmLoop(EincMonitor::getInstance()->_instance);
}

TEST_F(TestSafety, tc6_4_monitorShmLoop)
{
    EincMonitor::monitorShmLoop(nullptr);

    sem_unlink(MON_SEM_NAME.c_str());
    shm_unlink(MON_SHM_NAME.c_str());
    EincMonitor::getInstance()->init();
    EincMonitor::getInstance()->_do_monitor_shm_loop = true;

    std::thread th([](){
        std::this_thread::sleep_for(std::chrono::seconds(2));
        EincMonitor::getInstance()->_do_monitor_shm_loop = false;
    });
    th.detach();
    
    EincMonitor::getInstance()->_monitor_shm->monitor_cmd.cmd = 5;

    sem_post(EincMonitor::getInstance()->_monitor_sem);
    EincMonitor::monitorShmLoop(EincMonitor::getInstance()->_instance);
}

TEST_F(TestSafety, tc6_5_monitorShmLoop)
{
    EincMonitor::monitorShmLoop(nullptr);

    sem_unlink(MON_SEM_NAME.c_str());
    shm_unlink(MON_SHM_NAME.c_str());
    EincMonitor::getInstance()->init();
    EincMonitor::getInstance()->_do_monitor_shm_loop = true;

    std::thread th([](){
        std::this_thread::sleep_for(std::chrono::seconds(2));
        EincMonitor::getInstance()->_do_monitor_shm_loop = false;
    });
    
    th.detach();

    EincMonitor::getInstance()->_monitor_shm->monitor_cmd.cmd = MON_CMD_QRY_EINC_ERR;

    sem_post(EincMonitor::getInstance()->_monitor_sem);
    EincMonitor::monitorShmLoop(EincMonitor::getInstance()->_instance);
}

TEST_F(TestSafety, tc7_testDelay)
{
    EincMonitor::getInstance()->markTimestampT2();

    uint8_t log_out[100] = {0x0a};
    EincMonitor::getInstance()->recordEincLog(TARGET_NODE_MASTER_MCU, log_out, 80);
    uint8_t log_out2[EINC_LOG_MAX_LEN + 1] = {0x0a};
    EincMonitor::getInstance()->recordEincLog(TARGET_NODE_MASTER_MCU, log_out2, EINC_LOG_MAX_LEN + 1);

    EincMonitor::getInstance()->_in_delay_test = true;
    EincMonitor::getInstance()->endDelayTest(TARGET_NODE_MASTER_MCU);
    EincMonitor::getInstance()->_in_delay_test = false;
    EincMonitor::getInstance()->endDelayTest(TARGET_NODE_MASTER_MCU);

    EXPECT_EQ(EincMonitor::getInstance()->inDelayTest(), false);

    EincMonitor::getInstance()->_in_delay_test = true;
    EincMonitor::getInstance()->recordDelay(TARGET_NODE_SLAVE_MCU, 20, 20);

    EincMonitor::getInstance()->_delay_set_master_mcu.max_delay.roundtrip_delay = 0;
    EincMonitor::getInstance()->_delay_set_master_mcu.min_delay.roundtrip_delay = 0;
    EincMonitor::getInstance()->recordDelay(TARGET_NODE_MASTER_MCU, 20, 19);
    EXPECT_EQ(EincMonitor::getInstance()->_delay_set_master_mcu.max_delay.roundtrip_delay, 0);
    EXPECT_EQ(EincMonitor::getInstance()->_delay_set_master_mcu.min_delay.roundtrip_delay, 0);
    
    EincMonitor::getInstance()->recordDelay(TARGET_NODE_MASTER_MCU, 18, 20);
    EXPECT_EQ(EincMonitor::getInstance()->_delay_set_master_mcu.max_delay.roundtrip_delay, 2);
    EXPECT_EQ(EincMonitor::getInstance()->_delay_set_master_mcu.min_delay.roundtrip_delay, 2);

    EincMonitor::getInstance()->recordDelay(TARGET_NODE_MASTER_MCU, 17, 20);
    EXPECT_EQ(EincMonitor::getInstance()->_delay_set_master_mcu.max_delay.roundtrip_delay, 3);
    EXPECT_EQ(EincMonitor::getInstance()->_delay_set_master_mcu.min_delay.roundtrip_delay, 2);

    EincMonitor::getInstance()->recordDelay(TARGET_NODE_MASTER_MCU, 20, 21);
    EXPECT_EQ(EincMonitor::getInstance()->_delay_set_master_mcu.max_delay.roundtrip_delay, 3);
    EXPECT_EQ(EincMonitor::getInstance()->_delay_set_master_mcu.min_delay.roundtrip_delay, 1);

    EincMonitor::getInstance()->recordDelay(7, 20, 21); //wrong node id
    EXPECT_EQ(EincMonitor::getInstance()->_delay_set_master_mcu.max_delay.roundtrip_delay, 3);
    EXPECT_EQ(EincMonitor::getInstance()->_delay_set_master_mcu.min_delay.roundtrip_delay, 1);
}

TEST_F(TestSafety, tc8_raiseError)
{
    auto old_size = EincMonitor::getInstance()->_err_history.size;
    EincMonitor::getInstance()->raiseError(0x08, 0x02, CHAN_ID_SYSTEM_STATE, ERR_LINK_LOST); //invalid node
    if(old_size == 10)
    {
        EXPECT_EQ(old_size, EincMonitor::getInstance()->_err_history.size);
    }
    else
    {
        EXPECT_EQ(old_size + 1, EincMonitor::getInstance()->_err_history.size);
    }

    EincMonitor::getInstance()->_err_history.head = 0;
    EincMonitor::getInstance()->_err_history.rear = 1;
    EincMonitor::getInstance()->_err_history.size = 3; //read-head != size

    EincMonitor::getInstance()->raiseError(TARGET_NODE_SLAVE_MCU, 0x02, CHAN_ID_SYSTEM_STATE, ERR_LINK_LOST);

    EincMonitor::getInstance()->_err_history.head = 1;
    EincMonitor::getInstance()->_err_history.rear = 1;
    EincMonitor::getInstance()->_err_history.size = ERR_HISTORY_MAX_NUM;
    EincMonitor::getInstance()->raiseError(TARGET_NODE_SLAVE_MCU, 0x02, CHAN_ID_SYSTEM_STATE, ERR_LINK_LOST);

    EincMonitor::getInstance()->_err_history.head = 1;
    EincMonitor::getInstance()->_err_history.rear = 1;
    EincMonitor::getInstance()->_err_history.size = 2;
    EincMonitor::getInstance()->raiseError(TARGET_NODE_SLAVE_MCU, 0x02, CHAN_ID_SYSTEM_STATE, ERR_LINK_LOST);

    EXPECT_EQ(EincMonitor::getInstance()->_err_history.head, 0);
    EXPECT_EQ(EincMonitor::getInstance()->_err_history.rear, 1);
    EXPECT_EQ(EincMonitor::getInstance()->_err_history.size, 1);
}

#include "stub.h"

int ftruncate_stub(int fd, off_t length)
{
    return -1;
}

int ftruncate_stub2(int fd, off_t length)
{
    return 0;
}

int shm_open_stub(const char *name, int oflag, mode_t mode)
{
    return -1;
}

int shm_open_stub2(const char *name, int oflag, mode_t mode)
{
    return 1;
}

// static int _mmap_count = 0;

void* mmap_stub(void *addr, size_t length, int prot, int flags,
                  int fd, off_t offset)
{
    // if(_mmap_count == 1)
    // {
    //     _mmap_count = 0;
    //     return mmap(addr, length, prot, flags, fd, offset);
    // }
    // else
    // {
        return MAP_FAILED;
    // }
}

TEST_F(TestSafety, tc9_EincMonitor_init_err)
{
    Stub stub;

    sem_unlink(MON_SEM_NAME.c_str());
    shm_unlink(MON_SHM_NAME.c_str());
    stub.set(shm_open, shm_open_stub);
    EincMonitor::getInstance()->init();
    stub.reset(shm_open);

    sem_unlink(MON_SEM_NAME.c_str());
    shm_unlink(MON_SHM_NAME.c_str());
    stub.set(ftruncate, ftruncate_stub);
    EincMonitor::getInstance()->init();
    stub.reset(ftruncate);
}

TEST_F(TestSafety, tc10_EincMonitor_init_err)
{
    Stub stub;

    sem_unlink(MON_SEM_NAME.c_str());
    shm_unlink(MON_SHM_NAME.c_str());

    stub.set(mmap, mmap_stub);   
    EincMonitor::getInstance()->initShm();
    stub.reset(mmap);
}

TEST_F(TestSafety, tc11_EincMonitor_fillShmEincErr)
{
    auto old_size = EincMonitor::getInstance()->_err_history.size;
    EincMonitor::getInstance()->_err_history.size = MON_SHM_LEN_ERR_LIST + 1;
    EincMonitor::getInstance()->fillShmEincErr();

    EincMonitor::getInstance()->_err_history.size = old_size;
}

TEST_F(TestSafety, tc12_EincMonitor_fillShmEincErr)
{
    EincMonitor::getInstance()->_statistics[TARGET_NODE_MASTER_MCU].clear();
    TransceiveStatT stat = {20, 20};
    for(uint16_t i = 0; i < 101; i ++)
    {
        EincMonitor::getInstance()->_statistics[TARGET_NODE_MASTER_MCU][i] = stat;
    }

    EincMonitor::getInstance()->_statistics[TARGET_NODE_SLAVE_MCU].clear();
    for(uint16_t i = 0; i < 101; i ++)
    {
        EincMonitor::getInstance()->_statistics[TARGET_NODE_SLAVE_MCU][i] = stat;
    }

    EincMonitor::getInstance()->fillShmTransStat();
}

TEST_F(TestSafety, tc13_MonitorCyclicMsg_startMonitor_no_loop)
{
    CyclicMsgT c_msg;
    c_msg.origin_node = TARGET_NODE_MASTER_MCU;
    c_msg.ch_id = CHAN_ID_SYSTEM_STATE;
    c_msg.msg_id = 0x01;
    c_msg.timeout = 500;
    c_msg.monitored = true;

    std::shared_ptr<MonitorCyclicMsg> ptr_mon_c_msg = std::make_shared<MonitorCyclicMsg>(c_msg);
    ptr_mon_c_msg->_left_time = 500;
    ptr_mon_c_msg->_expiry_max_times = 5;
    ptr_mon_c_msg->_in_monitor = false;
    ptr_mon_c_msg->startMonitor();

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
}

TEST_F(TestSafety, tc13_2_MonitorCyclicMsg_startMonitor)
{
    CyclicMsgT c_msg;
    c_msg.origin_node = TARGET_NODE_MASTER_MCU;
    c_msg.ch_id = CHAN_ID_SYSTEM_STATE;
    c_msg.msg_id = 0x01;
    c_msg.timeout = 500;
    c_msg.monitored = true;

    std::shared_ptr<MonitorCyclicMsg> ptr_mon_c_msg = std::make_shared<MonitorCyclicMsg>(c_msg);
    ptr_mon_c_msg->_left_time = 500;
    ptr_mon_c_msg->_expiry_max_times = 5;
    ptr_mon_c_msg->_in_monitor = true;
    ptr_mon_c_msg->startMonitor();

    std::this_thread::sleep_for(std::chrono::milliseconds(5000));
    ptr_mon_c_msg->_in_monitor = false;
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
}

