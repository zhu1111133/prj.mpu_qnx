#include <iostream>
#include <memory>

#include "einc_log.h"
#include "einc_config.h"
#include "einc_data_handler.h"
#include "einc_err.h"
#include "einc_heartbeat.h"
#include "gtest/gtest.h"

using namespace wave3::einc;

class TestHeartbeat: public ::testing::Test
{
protected:
    void SetUp() override {
        EincLoggerContext::getInstance().createLogger(std::make_shared<EincAraLogger>("EINC", "EINC Server Log"),
                                                  LOG_LEVEL_DEBUG);
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
    }

    int _sock_fd = -1;
    std::string _basic_config_file = "einc/einc_basic_config_ut.json";

};

TEST_F(TestHeartbeat, tc1_normal)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._do_loop, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._do_loop, true);

    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._send_hb_msg, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._send_hb_msg, false);

    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._timer_work, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._timer_work, false);

    //recv heartbeat from MCU, construct uplink heartbeat from MCU
    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    frame->fillEincHead(FRAME_TYPE_HEART_BEAT, CHAN_ID_EINC_INTERNAL);
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[4] = {0};
    int counter = 1;
    payload[0] = (uint8_t)((counter & 0xff000000) >> 24);
    payload[1] = (uint8_t)((counter & 0x00ff0000) >> 16); 
    payload[2] = (uint8_t)((counter & 0x0000ff00) >> 8); 
    payload[3] = (uint8_t)((counter & 0x000000ff) >> 0);

    frame->fillPayload(payload, 4);
    frame->fillE2eHead(TARGET_NODE_MASTER_SOC, EincDataHandler::getInstance()->_map_e2e_handler[CHAN_ID_EINC_INTERNAL]);

    uint32_t _payload_offset;
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;
    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    int ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);

    EXPECT_EQ(ch_id, CHAN_ID_EINC_INTERNAL);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._send_hb_msg, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._timer_work, true);

    ch_id = CHAN_ID_INVALID;
    msg_id = 0xaa;
    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_SLAVE_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ch_id, CHAN_ID_EINC_INTERNAL);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._send_hb_msg, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._timer_work, true);

    std::cout << "\nwait 3 sec ..." << std::endl;
    //TODO, problem, ubuntu sleep not equal to QNX
    //sleep(1); //before 5 sec timeout, heartbeat can send again 
    //use same sleep function as in EINC code
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    //still in sending heartbeat
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._send_hb_msg, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._timer_work, true);

    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._send_hb_msg, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._timer_work, true);

    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ch_id, CHAN_ID_EINC_INTERNAL);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._send_hb_msg, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._timer_work, true);

    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_SLAVE_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ch_id, CHAN_ID_EINC_INTERNAL);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._send_hb_msg, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._timer_work, true);

    EincDataHandler::getInstance()->_hb_unit_m_mcu.stopSendHeartbeat();
    EincDataHandler::getInstance()->_hb_unit_m_mcu.stopTimer();
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._send_hb_msg, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._timer_work, false);

    EincDataHandler::getInstance()->_hb_unit_s_mcu.stopSendHeartbeat();
    EincDataHandler::getInstance()->_hb_unit_s_mcu.stopTimer();
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._send_hb_msg, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._timer_work, false);

    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestHeartbeat, tc2_recv_heartbeat_timeout)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._do_loop, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._do_loop, true);

    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._send_hb_msg, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._send_hb_msg, false);

    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._timer_work, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._timer_work, false);

    //recv heartbeat from MCU, construct uplink heartbeat from MCU
    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    frame->fillEincHead(FRAME_TYPE_HEART_BEAT, CHAN_ID_EINC_INTERNAL);
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[4] = {0};
    int counter = 1;
    payload[0] = (uint8_t)((counter & 0xff000000) >> 24);
    payload[1] = (uint8_t)((counter & 0x00ff0000) >> 16); 
    payload[2] = (uint8_t)((counter & 0x0000ff00) >> 8); 
    payload[3] = (uint8_t)((counter & 0x000000ff) >> 0);

    frame->fillPayload(payload, 4);
    frame->fillE2eHead(TARGET_NODE_MASTER_SOC, EincDataHandler::getInstance()->_map_e2e_handler[CHAN_ID_EINC_INTERNAL]);

    //1st hearbeat recv
    uint32_t _payload_offset;
    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;
    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    int ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);

    EXPECT_EQ(ch_id, CHAN_ID_EINC_INTERNAL);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._send_hb_msg, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._timer_work, true);

    //2nd hearbeat recv
    ch_id = CHAN_ID_INVALID;
    msg_id = 0xaa;
    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_SLAVE_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ch_id, CHAN_ID_EINC_INTERNAL);
    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._send_hb_msg, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._timer_work, true);

    std::cout << "\nwait 11 sec until heartbeat timeout ..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(11000));//wait until heartbeat timeout
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._send_hb_msg, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._timer_work, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._send_hb_msg, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._timer_work, true);

    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._do_loop, true);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._do_loop, true);

    EincDataHandler::getInstance()->_hb_unit_m_mcu.stop();
    EincDataHandler::getInstance()->_hb_unit_s_mcu.stop();
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_m_mcu._do_loop, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_hb_unit_s_mcu._do_loop, false);

    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestHeartbeat, tc3_test_func_loopHeartbeat)
{
    HeartbeatUnit::loopHeartbeat(nullptr);

    HeartbeatUnit hb_unit(5);
    hb_unit._do_loop = true;
    hb_unit._send_hb_msg = true;

    std::thread t1([&](){
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        hb_unit._do_loop = false;
    });
    t1.detach();

    HeartbeatUnit::loopHeartbeat((void*)&hb_unit);
}

TEST_F(TestHeartbeat, tc4_startSendHeartbeat)
{
    HeartbeatUnit hb(1);

    hb._send_hb_msg  = true;
    hb.startSendHeartbeat();
    EXPECT_EQ(hb._send_hb_msg, true);

    hb._timer_work  = true;
    hb.startTimer();
    EXPECT_EQ(hb._timer_work, true);
}
