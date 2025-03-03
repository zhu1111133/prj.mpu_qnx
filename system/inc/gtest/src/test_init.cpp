#include <iostream>
#include <memory>

#include "einc_log.h"
#include "einc_config.h"
#include "einc_data_handler.h"
#include "einc_err.h"
#include "gtest/gtest.h"
#include "einc_task.h"

using namespace wave3::einc;

class TestInit: public ::testing::Test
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

    void deinitEincDataHandlerUdptrxPtrFirst()
    {
        //UDP transceiver uses block function recvfrom which can't be return without reception of data,
        //so make recvfrom return by free socket fd
        EincDataHandler::getInstance()->_aa_trx.reset();
        EincDataHandler::getInstance()->_aa_trx = nullptr;
        EincDataHandler::getInstance()->_ss_trx.reset();
        EincDataHandler::getInstance()->_ss_trx = nullptr;
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    std::string _basic_config_file = "einc/einc_basic_config_ut.json";
};


TEST_F(TestInit, tc1_node_config)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EXPECT_EQ(EincConfig::getInstance()->getSelfNode(), self_node);
    EXPECT_EQ(EincConfig::getInstance()->getSelfNodeId(), TARGET_NODE_MASTER_SOC);

    EXPECT_EQ(EincConfig::getInstance()->getNodeIdByName("MasterMcu"), TARGET_NODE_MASTER_MCU);
    EXPECT_EQ(EincConfig::getInstance()->getNodeIdByName("SlaveMcu"), TARGET_NODE_SLAVE_MCU);
    
    deinitEincDataHandlerUdptrxPtrFirst();
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestInit, tc2_channel_config)
{
    std::string self_node = "SlaveSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EXPECT_EQ(EincConfig::getInstance()->getSelfNode(), self_node);
    EXPECT_EQ(EincConfig::getInstance()->getSelfNodeId(), TARGET_NODE_SLAVE_SOC);

    EXPECT_EQ(EincConfig::getInstance()->isChannelOn(CHAN_ID_SYSTEM_STATE), true);
    EXPECT_EQ(EincConfig::getInstance()->isChannelOn(CHAN_ID_MAP_LOC), false);

    deinitEincDataHandlerUdptrxPtrFirst();
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestInit, tc3_eth_config)
{

    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EXPECT_EQ(EincConfig::getInstance()->getNodeUdpAsyncPort(TARGET_NODE_MASTER_SOC), 34501);
    EXPECT_EQ(EincConfig::getInstance()->getNodeUdpAsyncPort(TARGET_NODE_MASTER_MCU), 34502);

    std::string ip1 = EincConfig::getInstance()->getNodeIp(TARGET_NODE_MASTER_SOC);
    std::string ip2 = "127.0.0.1";
    EXPECT_EQ(ip1, ip2);

    ip1 = EincConfig::getInstance()->getNodeIp(TARGET_NODE_SLAVE_SOC);
    ip2 = "127.0.0.1";
    EXPECT_EQ(ip1, ip2);

    EXPECT_NE(EincDataHandler::getInstance()->_aa_trx, nullptr);

    deinitEincDataHandlerUdptrxPtrFirst();
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestInit, tc4_handshake_default_protocol)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EXPECT_EQ(EincDataHandler::getInstance()->_handshake_timeout, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_protocol_decided, false);

    EincTask::getInstance()->init();
    EincTask::getInstance()->start();

    std::this_thread::sleep_for(std::chrono::milliseconds(5000));

    EXPECT_EQ(EincDataHandler::getInstance()->_protocol_version, "10");
    //EXPECT_EQ(EincDataHandler::getInstance()->_handshake_timeout, true);
    //EXPECT_EQ(EincDataHandler::getInstance()->_protocol_decided, true);

    deinitEincDataHandlerUdptrxPtrFirst();
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
    EincTask::getInstance()->stop();
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));
}

TEST_F(TestInit, tc5_handshake_decide_protocol_00)
{
    std::string self_node = "MasterSoc";
    
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EXPECT_EQ(EincDataHandler::getInstance()->_handshake_timeout, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_protocol_decided, false);
    
    EincTask::getInstance()->init();
    EincTask::getInstance()->start();

    //recv heartbeat from MCU, construct uplink heartbeat from MCU
    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    frame->fillEincHead(FRAME_TYPE_HANDSHAKE, CHAN_ID_EINC_INTERNAL);
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[8] = {0};
    memcpy(payload, "EINCV00", 7);
    frame->fillPayload(payload, 7);
    frame->fillE2eHead(TARGET_NODE_MASTER_SOC, EincDataHandler::getInstance()->_map_e2e_handler[CHAN_ID_EINC_INTERNAL]);

    uint32_t _payload_offset;
    uint8_t ch_id = CHAN_ID_EINC_INTERNAL;
    uint8_t msg_id = 0xaa;
    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    int ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_PROTOCOL_NOT_DECIDED);
    msg_id = 0xaa;
    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_SLAVE_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_PROTOCOL_NOT_DECIDED);

    EXPECT_EQ(EincDataHandler::getInstance()->_protocol_version, "00");
    EXPECT_EQ(EincDataHandler::getInstance()->_handshake_timeout, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_protocol_decided, true);

    deinitEincDataHandlerUdptrxPtrFirst();
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
    EincTask::getInstance()->stop();
}

TEST_F(TestInit, tc6_handshake_only_recv_handshake_from_mmcu)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EXPECT_EQ(EincDataHandler::getInstance()->_handshake_timeout, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_protocol_decided, false);

    EincTask::getInstance()->init();
    EincTask::getInstance()->start();

    //recv heartbeat from MCU, construct uplink heartbeat from MCU
    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    frame->fillEincHead(FRAME_TYPE_HANDSHAKE, CHAN_ID_EINC_INTERNAL);
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[8] = {0};
    memcpy(payload, "EINCV10", 7);
    frame->fillPayload(payload, 7);
    frame->fillE2eHead(TARGET_NODE_MASTER_SOC, EincDataHandler::getInstance()->_map_e2e_handler[CHAN_ID_EINC_INTERNAL]);

    uint32_t _payload_offset;
    uint8_t ch_id = CHAN_ID_EINC_INTERNAL;
    uint8_t msg_id = 0xaa;
    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    int ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_PROTOCOL_NOT_DECIDED);

    std::this_thread::sleep_for(std::chrono::milliseconds(5000));

    EXPECT_EQ(EincDataHandler::getInstance()->_protocol_version, "10");
    //EXPECT_EQ(EincDataHandler::getInstance()->_handshake_timeout, true);
    //EXPECT_EQ(EincDataHandler::getInstance()->_protocol_decided, true);

    deinitEincDataHandlerUdptrxPtrFirst();
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
    EincTask::getInstance()->stop();
}

TEST_F(TestInit, tc7_handshake_recv_before_send)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EXPECT_EQ(EincDataHandler::getInstance()->_handshake_timeout, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_protocol_decided, false);

    //recv heartbeat from MCU, construct uplink heartbeat from MCU
    std::shared_ptr<EincFrameV10> frame = std::make_shared<EincFrameV10>();
    frame->fillEincHead(FRAME_TYPE_HANDSHAKE, CHAN_ID_EINC_INTERNAL);
    frame->fillMultiFrameField(1, 0, 0);
    uint8_t payload[8] = {0};
    memcpy(payload, "EINCV10", 7);
    frame->fillPayload(payload, 7);
    frame->fillE2eHead(TARGET_NODE_MASTER_SOC, EincDataHandler::getInstance()->_map_e2e_handler[CHAN_ID_EINC_INTERNAL]);

    uint32_t _payload_offset;
    uint8_t ch_id = CHAN_ID_EINC_INTERNAL;
    uint8_t msg_id = 0xaa;
    void* obj = (void*)EincDataHandler::getInstance()->_instance;
    int ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_MASTER_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_PROTOCOL_NOT_DECIDED);
    EXPECT_EQ(EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_MASTER_MCU], true);

    msg_id = 0xaa;
    ret = EincDataHandler::handleUplinkFrame(TARGET_NODE_SLAVE_MCU, frame->_frame_data, frame->_frame_size , obj, ch_id, msg_id);
    EXPECT_EQ(ret, ERR_PROTOCOL_NOT_DECIDED);
    EXPECT_EQ(EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_SLAVE_MCU], true);

    EincTask::getInstance()->init();
    EincTask::getInstance()->start();

    EXPECT_EQ(EincDataHandler::getInstance()->_protocol_version, "10");
    EXPECT_EQ(EincDataHandler::getInstance()->_handshake_timeout, false);
    EXPECT_EQ(EincDataHandler::getInstance()->_protocol_decided, true);
    
    deinitEincDataHandlerUdptrxPtrFirst();
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
    EincTask::getInstance()->stop();
}

TEST_F(TestInit, tc8_test_func_taskLoop)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    
    EincTask::getInstance()->init();
    EincTask::taskLoop(nullptr);

    EincTask::getInstance()->_do_loop = true;
    std::thread th([&](){
        std::this_thread::sleep_for(std::chrono::milliseconds(4000));
        EincTask::getInstance()->_do_loop = false;
    });
    th.detach();
    
    int ret = EincTask::taskLoop(EincTask::getInstance()->_instance);
    EXPECT_EQ(ret, 0);

    EincConfig::getInstance()->deinit();
}

TEST_F(TestInit, tc8_2_sendEventCyclicMsgTimeoutInd)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincTask::getInstance()->init();
    EincTask::getInstance()->start();
    EincTask::getInstance()->sendEventCyclicMsgTimeoutInd(0x02, CHAN_ID_SYSTEM_STATE, TARGET_NODE_MASTER_MCU);
    EincTask::getInstance()->stop();
    EincConfig::getInstance()->deinit();
    EincTask::getInstance()->sendEventCyclicMsgTimeoutInd(0x02, CHAN_ID_SYSTEM_STATE, TARGET_NODE_MASTER_MCU);
}

TEST_F(TestInit, tc9_test_func_config_init)
{
    std::string self_node = "MasterSoc";
    bool ret = EincConfig::getInstance()->init(self_node);
    EXPECT_EQ(ret, true);

    EincConfig::getInstance()->deinit();
}

TEST_F(TestInit, tc10_test_func_parseBasicConfig)
{
    ChannelConfigT channel_config;
    channel_config.ch_id = 0x02;
    EincConfig::getInstance()->_map_ch_id_config.insert(std::pair<uint8_t, ChannelConfigT>(0x02, channel_config));  
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config.size(), 1);

    EincConfig::getInstance()->parseBasicConfig();
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config.size(), EincConfig::getInstance()->_vec_basic_channel_set.size());

    EincConfig::getInstance()->deinit();
}

TEST_F(TestInit, tc11_test_func_getSelfNodeUdpAsyncSrvPort)
{
    EXPECT_EQ(EincConfig::getInstance()->_map_node_id_config.size(), 0);
    int ret = EincConfig::getInstance()->getSelfNodeUdpAsyncSrvPort();
    EXPECT_EQ(ret, 0);

    std::string ip = EincConfig::getInstance()->getNodeIp(0x00);
    EXPECT_EQ(ip.size(), 0);

    uint16_t port = EincConfig::getInstance()->getNodeUdpAsyncPort(0x00);
    EXPECT_EQ(port , 0);

    port = EincConfig::getInstance()->getNodeUdpAsyncPort(0x07);
    EXPECT_EQ(port , 0);

    port = EincConfig::getInstance()->getNodeUdpSyncPort(0x07);
    EXPECT_EQ(port , 0);

    port = EincConfig::getInstance()->getSelfNodeUdpSyncSrvPort();
    EXPECT_EQ(port , 0);
}

TEST_F(TestInit, tc12_test_func_getNodeId)
{
    std::string ip = "127.0.0.1";
    uint8_t node = EincConfig::getInstance()->getNodeId(ip);
    EXPECT_EQ(node, TARGET_NODE_INVALID);

    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);

    ip = "127.0.0.1";
    node = EincConfig::getInstance()->getNodeId(ip);

    node = EincConfig::getInstance()->getNodeId("192.168.0.1");
    EXPECT_EQ(node, TARGET_NODE_INVALID);

    EincConfig::getInstance()->deinit();
}

TEST_F(TestInit, tc13_test_func_getChannelInstance)
{
    std::string instance = "tt";
    EincConfig::getInstance()->getChannelInstance(0x02, instance);
    EXPECT_EQ(instance, "tt");

    std::string ch_name = "SystemState";
    uint8_t ch_id = EincConfig::getInstance()->getChannelId(ch_name);
    EXPECT_EQ(ch_id, CHAN_ID_INVALID);

    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    ch_id = EincConfig::getInstance()->getChannelId(ch_name);
    EXPECT_EQ(ch_id, 0x01);

    EincConfig::getInstance()->deinit();
}

TEST_F(TestInit, tc14_test_func_setChannelStatus)
{
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config.size(), 0);
    EincConfig::getInstance()->setChannelStatus(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, -1);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config.size(), 0);

    ChannelConfigT ch_config;
    ch_config.ch_id = CHAN_ID_SYSTEM_STATE;
    ch_config.ch_onoff = true;
    ch_config.ch_status = 0;
    ch_config.ch_status_master_mcu = 0;
    ch_config.ch_restore_cnt_master_mcu = 0;
    ch_config.ch_status_slave_mcu = 0;
    ch_config.ch_restore_cnt_slave_mcu = 0;
    EincConfig::getInstance()->_map_ch_id_config.insert(std::pair<uint8_t, ChannelConfigT>(ch_config.ch_id, ch_config));
    EincConfig::getInstance()->setChannelStatus(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, 0);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_restore_cnt_master_mcu, 0);
    EincConfig::getInstance()->setChannelStatus(TARGET_NODE_SLAVE_MCU, CHAN_ID_SYSTEM_STATE, 0);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_restore_cnt_slave_mcu, 0);
    EincConfig::getInstance()->_map_ch_id_config.clear();

    uint32_t ext_err = EincConfig::getInstance()->getChannelStatus(0x0a);
    EXPECT_EQ(ext_err, EINC_EXT_ERR_NONE);

    bool ret = EincConfig::getInstance()->isChannelOn(0x0a);
    EXPECT_EQ(ret, false);
}

TEST_F(TestInit, tc14_2_test_func_getChannelStatus)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);

    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[0x01].ch_status_slave_mcu, 0);
    EincConfig::getInstance()->setChannelStatus(100, 0x01, 15);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[0x01].ch_status_slave_mcu, 0);

    int ret = EincConfig::getInstance()->getChannelStatus(30, 0x01);
    EXPECT_EQ(ret, EINC_EXT_ERR_NONE);
    
    EincConfig::getInstance()->_map_ch_id_config.clear();
    ChannelConfigT ch_config;
    ch_config.ch_id = CHAN_ID_SYSTEM_STATE;
    ch_config.ch_onoff = true;
    ch_config.ch_status = -2;
    ch_config.ch_status_master_mcu = -1;
    ch_config.ch_restore_cnt_master_mcu = 0;
    ch_config.ch_status_slave_mcu = -2;
    ch_config.ch_restore_cnt_slave_mcu = 0;
    EincConfig::getInstance()->_map_ch_id_config.insert(std::pair<uint8_t, ChannelConfigT>(ch_config.ch_id, ch_config));

    ret = EincConfig::getInstance()->getChannelStatus(TARGET_NODE_MASTER_MCU, 0x01);
    EXPECT_EQ(ret, -1);
    ret = EincConfig::getInstance()->getChannelStatus(TARGET_NODE_SLAVE_MCU, 0x01);
    EXPECT_EQ(ret, -2);

    ret = EincConfig::getInstance()->getChannelStatus(0x01);
    EXPECT_EQ(ret, -2);

    ret = EincConfig::getInstance()->getChannelStatus(TARGET_NODE_MASTER_MCU, 0x99); //invalid channel id
    EXPECT_EQ(ret, EINC_EXT_ERR_NONE);

    EincConfig::getInstance()->deinit();
    EincConfig::getInstance()->_map_ch_id_config.clear();
}

TEST_F(TestInit, tc16_test_recordEincProtocolVersion)
{
    std::string ver = "10";
    EincDataHandler::getInstance()->_recv_protocol_version[TARGET_NODE_MASTER_MCU].clear();
    EincDataHandler::getInstance()->recordEincProtocolVersion(TARGET_NODE_MASTER_MCU, (uint8_t*)ver.c_str());
    EXPECT_EQ(EincDataHandler::getInstance()->_recv_protocol_version[TARGET_NODE_MASTER_MCU], "");
    EincDataHandler::getInstance()->_recv_protocol_version[TARGET_NODE_MASTER_MCU].clear();
}

TEST_F(TestInit, tc17_test_decideEincProtocolVersion)
{
    EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_MASTER_MCU] = true;
    EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_SLAVE_MCU] = true;

    EincDataHandler::getInstance()->_recv_protocol_version[TARGET_NODE_MASTER_MCU] = "10";
    EincDataHandler::getInstance()->_recv_protocol_version[TARGET_NODE_SLAVE_MCU] = "00";
    EincDataHandler::getInstance()->decideEincProtocolVersion();

    std::string ver = "10";
    EXPECT_EQ(EincDataHandler::getInstance()->_protocol_version, ver);

    EincDataHandler::getInstance()->_recv_protocol_version[TARGET_NODE_SLAVE_MCU] = "20";
    ver = "20";
    EincDataHandler::getInstance()->decideEincProtocolVersion();
    EXPECT_EQ(EincDataHandler::getInstance()->_protocol_version, ver);

    EincDataHandler::getInstance()->_recv_protocol_version[TARGET_NODE_MASTER_MCU].clear();
    EincDataHandler::getInstance()->_recv_protocol_version[TARGET_NODE_SLAVE_MCU].clear();
    EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_MASTER_MCU] = false;
    EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_SLAVE_MCU] = false;
}

TEST_F(TestInit, tc18_test_setHandshakeTimeout)
{
    EincDataHandler::getInstance()->_recv_protocol_version[TARGET_NODE_SLAVE_MCU] = "00";
    EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_MASTER_MCU] = false;
    EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_SLAVE_MCU] = true;
    EincDataHandler::getInstance()->setHandshakeTimeout();
    EXPECT_NE(EincDataHandler::getInstance()->_protocol_version,  EincDataHandler::getInstance()->_recv_protocol_version[TARGET_NODE_SLAVE_MCU]);

    EincDataHandler::getInstance()->_recv_protocol_version[TARGET_NODE_SLAVE_MCU].clear();
    EincDataHandler::getInstance()->_protocol_version.clear();
}

TEST_F(TestInit, tc18_2_test_setHandshakeTimeout)
{
    EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_MASTER_MCU] = true;
    EincDataHandler::getInstance()->setHandshakeTimeout();

    EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_MASTER_MCU] = false;
    EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_SLAVE_MCU] = false;
    EincDataHandler::getInstance()->setHandshakeTimeout();
}

TEST_F(TestInit, tc19_test_replySyncAck)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init();
    
    EincDataHandler::getInstance()->replySyncAck(6, 0x01, 01, 0);
    EincDataHandler::getInstance()->replySyncAck(6, 0x01, 01, 1);

    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->replySyncAck(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, 01, 0);


    EincDataHandler::getInstance()->_protocol_version = "00";
    EincDataHandler::getInstance()->replySyncAck(TARGET_NODE_SLAVE_MCU, CHAN_ID_SYSTEM_STATE, 01, 0);

    deinitEincDataHandlerUdptrxPtrFirst();
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestInit, tc20_EincDataHandler_deinit)
{
    EXPECT_EQ(EincDataHandler::getInstance()->_aa_trx, nullptr);
    EincDataHandler::getInstance()->deinit();
    EXPECT_EQ(EincDataHandler::getInstance()->_aa_trx, nullptr);
}

TEST_F(TestInit, tc21_EincConfig_restoreChannelStatus)
{
    ChannelConfigT ch_config;
    ch_config.ch_id = CHAN_ID_SYSTEM_STATE;
    ch_config.ch_onoff = true;
    ch_config.ch_status = -2;
    ch_config.ch_status_master_mcu = -2;
    ch_config.ch_restore_cnt_master_mcu = 3;
    ch_config.ch_status_slave_mcu = -3;
    ch_config.ch_restore_cnt_slave_mcu = 2;
    EincConfig::getInstance()->_map_ch_id_config.insert(std::pair<uint8_t, ChannelConfigT>(ch_config.ch_id, ch_config));
    
    EincConfig::getInstance()->restoreChannelStatus(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_restore_cnt_master_mcu, 2);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_status_master_mcu, -2);
    EincConfig::getInstance()->restoreChannelStatus(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE);
    EincConfig::getInstance()->restoreChannelStatus(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_status_master_mcu, 0);
    EXPECT_NE(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_status, 0);

    EincConfig::getInstance()->restoreChannelStatus(TARGET_NODE_SLAVE_MCU, CHAN_ID_SYSTEM_STATE);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_restore_cnt_slave_mcu, 1);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_status_slave_mcu, -3);
    EincConfig::getInstance()->restoreChannelStatus(TARGET_NODE_SLAVE_MCU, CHAN_ID_SYSTEM_STATE);
    EincConfig::getInstance()->restoreChannelStatus(TARGET_NODE_SLAVE_MCU, CHAN_ID_SYSTEM_STATE);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_status_slave_mcu, 0);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_status, 0);

    EincConfig::getInstance()->_map_ch_id_config.clear();
}

TEST_F(TestInit, tc21_2_EincConfig_restoreChannelStatus)
{
    ChannelConfigT ch_config;
    ch_config.ch_id = CHAN_ID_SYSTEM_STATE;
    ch_config.ch_onoff = true;
    ch_config.ch_status = -2;
    ch_config.ch_status_master_mcu = -3;
    ch_config.ch_restore_cnt_master_mcu = 2;
    ch_config.ch_status_slave_mcu = -3;
    ch_config.ch_restore_cnt_slave_mcu = 3;
    EincConfig::getInstance()->_map_ch_id_config.insert(std::pair<uint8_t, ChannelConfigT>(ch_config.ch_id, ch_config));
    
    EincConfig::getInstance()->restoreChannelStatus(TARGET_NODE_SLAVE_MCU, CHAN_ID_SYSTEM_STATE);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_restore_cnt_slave_mcu, 2);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_status_slave_mcu, -3);
    EincConfig::getInstance()->restoreChannelStatus(TARGET_NODE_SLAVE_MCU, CHAN_ID_SYSTEM_STATE);
    EincConfig::getInstance()->restoreChannelStatus(TARGET_NODE_SLAVE_MCU, CHAN_ID_SYSTEM_STATE);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_status_slave_mcu, 0);
    EXPECT_NE(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_status, 0);

    EincConfig::getInstance()->restoreChannelStatus(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_restore_cnt_master_mcu, 1);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_status_master_mcu, -3);
    EincConfig::getInstance()->restoreChannelStatus(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE);
    EincConfig::getInstance()->restoreChannelStatus(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE); // cnt = -1
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_status_master_mcu, 0);
    EXPECT_EQ(EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].ch_status, 0);

    EincConfig::getInstance()->_map_ch_id_config.clear();
}