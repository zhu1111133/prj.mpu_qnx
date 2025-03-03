#include <iostream>
#include <memory>

#include "einc_log.h"
#include "einc_config.h"
#include "einc_data_handler.h"
#include "einc_err.h"
#include "einc_skeleton_impl.h"
#include "gtest/gtest.h"
#include "stub.h"

using namespace wave3::einc;

class TestDownlinkData: public ::testing::Test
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

    std::string _basic_config_file = "einc/einc_basic_config_ut.json";

};

TEST_F(TestDownlinkData, SendDownlinkAsync_tc1_msoc_to_mmcu_no_protocol)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    uint8_t ch_id = CHAN_ID_LOOPBACK_TEST;
    uint8_t msg_id = 0xaa;
    std::vector<uint8_t> msg_data = {0xbb};
    uint32_t sent_num = 0;
    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(false, TARGET_NODE_MASTER_MCU, ch_id, msg_id, msg_data, sent_num);

    EXPECT_EQ(ret, ERR_LINK_NOT_SETUP);
    
    usleep(200000);
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestDownlinkData, SendDownlinkAsync_tc2_msoc_to_mmcu_ok)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided

    uint8_t ch_id = CHAN_ID_LOOPBACK_TEST;
    uint8_t msg_id = 0xaa;
    std::vector<uint8_t> msg_data = {0xbb};
    uint32_t sent_num = 0;
    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(false, TARGET_NODE_MASTER_MCU, ch_id, msg_id, msg_data, sent_num);

    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(sent_num, 2);

    usleep(200000);

    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestDownlinkData, tc2_2_SendDownlinkAsync_msoc_to_mmcu_ok)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided

    ara::com::InstanceIdentifier identi = "test1";
    EincSkeletonImpl skeleton(identi);

    std::string channel = "LoopbackTest";
    std::vector<uint8_t> msg_data = {0xbb};
    skeleton.MethodSendIncDataAsync(TARGET_NODE_MASTER_MCU, channel, 0xaa, msg_data); 

    usleep(200000);

    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestDownlinkData, SendDownlinkAsync_tc3_msoc_to_invalid_node)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided

    uint8_t ch_id =  CHAN_ID_LOOPBACK_TEST;
    uint8_t msg_id = 0xaa;
    std::vector<uint8_t> msg_data = {0xbb};
    uint32_t sent_num = 0;
    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(false, 6, ch_id, msg_id, msg_data, sent_num); //invalid node id = 6

    EXPECT_EQ(ret, ERR_INVALID_NODE);
    EXPECT_EQ(sent_num, 0);

    usleep(200000);
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestDownlinkData, SendDownlinkAsync_tc4_msoc_on_invalid_channel)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided

    uint8_t ch_id = CHAN_ID_INVALID;
    uint8_t msg_id = 0xaa;
    std::vector<uint8_t> msg_data = {0xbb};
    uint32_t sent_num = 0;
    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(false, TARGET_NODE_MASTER_MCU, ch_id, msg_id, msg_data, sent_num); //invalid node id = 6

    EXPECT_EQ(ret, ERR_INVALID_CH_ID);
    EXPECT_EQ(sent_num, 0);

    usleep(200000);
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestDownlinkData, SendDownlinkAsync_tc5_msoc_to_smcu_protocol00_ok)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EincDataHandler::getInstance()->_protocol_version = "00"; //EINC protocol with 00
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided

    uint8_t ch_id = CHAN_ID_SYSTEM_STATE;
    uint8_t msg_id = 0xaa;
    std::vector<uint8_t> msg_data = {0xbb};
    uint32_t sent_num = 0;
    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(false, TARGET_NODE_SLAVE_MCU, ch_id, msg_id, msg_data, sent_num);

    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(sent_num, 2);

    usleep(200000);
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestDownlinkData, SendDownlinkAsync_tc6_ssoc_to_mmcu_ok)
{
    std::string self_node = "SlaveSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    uint8_t ch_id = CHAN_ID_DIAGNOSTIC;
    uint8_t msg_id = 0xaa;
    std::vector<uint8_t> msg_data = {0xbb};
    uint32_t sent_num = 0;
    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(false, TARGET_NODE_MASTER_MCU, ch_id, msg_id, msg_data, sent_num);

    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(sent_num, 2);

    usleep(200000);
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestDownlinkData, SendDownlinkAsync_tc7_ssoc_to_smcu_over_max_msg_size)
{
    std::string self_node = "SlaveSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    uint8_t ch_id = CHAN_ID_DIAGNOSTIC;
    uint8_t msg_id = 0xaa;

    std::vector<uint8_t> msg_data;
    msg_data.resize(4200+1, 0xaa);
    uint32_t sent_num = 0;
    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(false, TARGET_NODE_SLAVE_MCU, ch_id, msg_id, msg_data, sent_num); //invalid node id = 6

    EXPECT_EQ(ret, ERR_MSG_OVERSIZE);
    EXPECT_EQ(sent_num, 0);

    usleep(200000);
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestDownlinkData, SendDownlinkAsync_tc8_msoc_to_mmcu_2_subframe)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided, default v10 protocol

    uint8_t ch_id = CHAN_ID_FM;
    uint8_t msg_id = 0xaa;

    std::vector<uint8_t> msg_data;
    msg_data.resize(1450, 0xaa);
    uint32_t sent_num = 0;
    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(false, TARGET_NODE_SLAVE_MCU, ch_id, msg_id, msg_data, sent_num); //invalid node id = 6

    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(sent_num, 1450 + 1);

    usleep(200000);
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestDownlinkData, SendDownlinkAsync_tc9_msoc_to_mmcu_3_subframe_protocol00)
{;
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);

    EincDataHandler::getInstance()->_protocol_version = "00"; //EINC protocol with 00
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided

    uint8_t ch_id = CHAN_ID_EINC_INTERNAL;
    uint8_t msg_id = 0xaa;

    std::vector<uint8_t> msg_data;
    msg_data.resize(4095, 0xaa);
    uint32_t sent_num = 0;
    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(false, TARGET_NODE_MASTER_MCU, ch_id, msg_id, msg_data, sent_num);

    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(sent_num, 4095 + 1);

    usleep(200000);
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestDownlinkData, SendDownlinkAsync_tc10_msoc_to_mmcu_3_subframe)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided

    uint8_t ch_id = CHAN_ID_EINC_INTERNAL;
    uint8_t msg_id = 0xaa;

    std::vector<uint8_t> msg_data;
    msg_data.resize(4095, 0xaa);
    uint32_t sent_num = 0;
    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(false, TARGET_NODE_MASTER_MCU, ch_id, msg_id, msg_data, sent_num);

    EXPECT_EQ(ret, ERR_NONE);
    EXPECT_EQ(sent_num, 4095 + 1);

    usleep(200000);
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

TEST_F(TestDownlinkData, tc11_MethodSendIncDataSync_normal)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);

    ara::com::InstanceIdentifier identi = "test1";
    EincSkeletonImpl skeleton(identi);

    std::string channel = "SystemState";
    std::vector<uint8_t> msg_data = {0x0a, 0x0b, 0x0c};
    skeleton.MethodSendIncDataAsync(TARGET_NODE_MASTER_MCU, channel, 0x0a, msg_data); 

    ara::core::Future<OutputMethodSendIncDataSync> ret = skeleton.MethodSendIncDataSync(TARGET_NODE_MASTER_MCU, channel, 0x0a, msg_data); 

    EincSkeletonImpl skeleton2(identi, ara::com::MethodCallProcessingMode::kEventSingleThread);

    EincConfig::getInstance()->deinit();
}


TEST_F(TestDownlinkData, tc12_MethodSendIncData_abnormal)
{
    std::string self_node = "MasterSoc";
    EincConfig::getInstance()->init(self_node);

    ara::com::InstanceIdentifier identi = "test1";
    EincSkeletonImpl skeleton(identi);

    std::string channel = "SystemSe";
    std::vector<uint8_t> msg_data = {0x0a, 0x0b, 0x0c};
    skeleton.MethodSendIncDataAsync(TARGET_NODE_MASTER_MCU, channel, 0x0a, msg_data); 

    ara::core::Future<OutputMethodSendIncDataSync> ret = skeleton.MethodSendIncDataSync(TARGET_NODE_MASTER_MCU, channel, 0x0a, msg_data); 

    EincSkeletonImpl skeleton2(identi, ara::com::MethodCallProcessingMode::kEventSingleThread);

    EincConfig::getInstance()->deinit();
}

TEST_F(TestDownlinkData, tc12_1_MethodSendIncData_abnormal)
{
}

TEST_F(TestDownlinkData, tc13_test_CalculateLoopbackDelay)
{
    EincDataHandler::getInstance()->_time_stamp_t1 = 0;
    EincDataHandler::getInstance()->CalculateLoopbackDelay();
}

TEST_F(TestDownlinkData, tc14_test_handleHandshake)
{
    EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_MASTER_MCU] = false;
    uint8_t data[23] = {0x0a};
    uint32_t size = 23;
    EincDataHandler::getInstance()->handleHandshake(TARGET_NODE_MASTER_MCU, data, 23);
    EXPECT_EQ(EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_MASTER_MCU], false);

    uint8_t data2[22] = {0xaa};
    uint32_t size2 = 22;
    EincDataHandler::getInstance()->handleHandshake(TARGET_NODE_MASTER_MCU, data2, size2);
    EXPECT_EQ(EincDataHandler::getInstance()->_recv_handshake[TARGET_NODE_MASTER_MCU], false);
}

TEST_F(TestDownlinkData, tc15_test_e2eCheckErrToIntl)
{
    E2eHandler e2e_h(CHAN_ID_SYSTEM_STATE);
    e2e_h.init(0xaa55aa55);
    int err = e2e_h.e2eCheckErrToIntl(E2E_PROFILE_P04, E2E_P04STATUS_OKSOMELOST);
    EXPECT_EQ(err, ERR_E2E_CHECK_COUNTER);

    err = e2e_h.e2eCheckErrToIntl(E2E_PROFILE_P04, E2E_P04STATUS_NONEWDATA);
    EXPECT_EQ(err, ERR_E2E_CHECK);

    err = e2e_h.e2eCheckErrToIntl(E2E_PROFILE_P04, E2E_P04STATUS_WRONGSEQUENCE);
    EXPECT_EQ(err, ERR_E2E_CHECK_COUNTER);

    err = e2e_h.e2eCheckErrToIntl(E2E_PROFILE_P07, E2E_P07STATUS_ERROR);
    EXPECT_EQ(err, ERR_E2E_CHECK_CRC);

    err = e2e_h.e2eCheckErrToIntl(E2E_PROFILE_P07, E2E_P04STATUS_REPEATED);
    EXPECT_EQ(err, ERR_E2E_CHECK_COUNTER);

    err = e2e_h.e2eCheckErrToIntl(E2E_PROFILE_P07, E2E_P07STATUS_REPEATED);
    EXPECT_EQ(err, ERR_E2E_CHECK_COUNTER);

    err = e2e_h.e2eCheckErrToIntl(E2E_PROFILE_P07, E2E_P07STATUS_OKSOMELOST);
    EXPECT_EQ(err, ERR_E2E_CHECK_COUNTER);

    err = e2e_h.e2eCheckErrToIntl(E2E_PROFILE_P07, E2E_P07STATUS_WRONGSEQUENCE);
    EXPECT_EQ(err, ERR_E2E_CHECK_COUNTER);

    err = e2e_h.e2eCheckErrToIntl(E2E_PROFILE_P07, E2E_P07STATUS_NONEWDATA);
    EXPECT_EQ(err, ERR_E2E_CHECK);

    err = e2e_h.e2eCheckErrToIntl(E2E_PROFILE_P07, E2E_P07STATUS_OKSOMELOST + E2E_P07STATUS_WRONGSEQUENCE);
    EXPECT_EQ(err, ERR_NONE);

    err = e2e_h.e2eCheckErrToIntl(9, E2E_P07STATUS_NONEWDATA);
    EXPECT_EQ(err, ERR_NONE);
}

TEST_F(TestDownlinkData, tc16_test_EincFrameV00)
{
    uint8_t frame_data[1] = {0x0a};
    EincFrameV00  frame00(frame_data,1 );
    EXPECT_EQ(frame00._frame_size, 1);
    std::vector<uint8_t> msg_data;
    msg_data.resize(22, 0x0a);
    frame00.fillPayload(0x01, msg_data, 5, 22);
    frame00.fillPayload(0x01, msg_data, 1, 22);
    EXPECT_EQ(frame00._frame_size, 22);

    EincFrameV00  frame00_2;
    uint8_t msg_data_2[22];
    memset(msg_data_2, 0x00, sizeof(msg_data_2));
    frame00_2.fillPayload(msg_data_2, 4500);

    EincFrameV00  frame00_3;
    frame00_3.fillEincHead(FRAME_TYPE_SINGLE_DATA, CHAN_ID_SYSTEM_STATE);
    EXPECT_EQ(frame00_3.getEincType(), FRAME_TYPE_SINGLE_DATA);
    frame00_3._frame_data[frame00_3._payload_offset ] = 0xaa;
    EXPECT_EQ(frame00_3.getPayloadByte(10), 0);
    frame00_3._frame_size = frame00_3._payload_offset + 1;
    EXPECT_EQ(frame00_3.getPayloadByte(0), 0xaa);
    EXPECT_EQ(frame00_3.getPayloadByte(100), 0x00);

    EXPECT_EQ(frame00_3.getMultiTotalNum(), 0x00);
    EXPECT_EQ(frame00_3.getMultiSubNum(), 0x00);
    EXPECT_EQ(frame00_3.getMultiSign(), 0x00);

    bool b_ret = frame00_3.checkFrameData();
    EXPECT_EQ(b_ret, false);

    frame00_3._frame_data[FRAME_OFFSET_E2E_LEN_P07]   = (uint8_t)(23 & 0xff000000);
    frame00_3._frame_data[FRAME_OFFSET_E2E_LEN_P07+1] = (uint8_t)(23 & 0x00ff0000);
    frame00_3._frame_data[FRAME_OFFSET_E2E_LEN_P07+2] = (uint8_t)(23 & 0x0000ff00);
    frame00_3._frame_data[FRAME_OFFSET_E2E_LEN_P07+3] = (uint8_t)(23 & 0x000000ff);

    b_ret = frame00_3.checkFrameData();
    EXPECT_EQ(b_ret, true);

    uint16_t e2e_cnt = frame00_3.getE2eCounter();
    EXPECT_EQ(e2e_cnt, 0);

    std::shared_ptr<E2eHandler> e2e_handler = std::make_shared<E2eHandler>(CHAN_ID_SYSTEM_STATE);
    e2e_handler->init(0xaa55aa55);
    int ret = frame00_3.checkE2eHead(TARGET_NODE_MASTER_MCU, e2e_handler);
    EXPECT_EQ(ret, ERR_E2E_CHECK_CRC);
}

TEST_F(TestDownlinkData, tc17_test_EincFrameV10)
{
    EincFrameV10 fr10_1;
    std::vector<uint8_t> msg_data;
    msg_data.resize(22, 0x0a);
    fr10_1.fillPayload(0x02, msg_data, 0, 30);

    uint8_t msg_data_sz[22];
    memset(msg_data_sz, 0x0a, 22);
    fr10_1.fillPayload(msg_data_sz, 4200);

    uint8_t payload_byte = fr10_1.getPayloadByte(100);
    EXPECT_EQ(payload_byte, 0);

    fr10_1.fillPayload(0x02, msg_data, 0, 22);
    EXPECT_EQ(fr10_1._frame_size, 42);

    payload_byte = fr10_1.getPayloadByte(1);
    EXPECT_EQ(payload_byte, 0x0a);

    payload_byte = fr10_1.getPayloadByte(100);
    EXPECT_EQ(payload_byte, 0x0);

    EXPECT_EQ(fr10_1.checkFrameData(), false);
}

TEST_F(TestDownlinkData, tc18_test_generateE2EField)
{
    E2eHandler e2e_h(CHAN_ID_SYSTEM_STATE);
    e2e_h.init(0xaa55aa55);

    uint8_t frame[22];
    memset(frame, 0xaa, 22);
    int err = ERR_NONE;

    auto iter = e2e_h._map_e2e_p07_protect_state.find(TARGET_NODE_MASTER_MCU);
    e2e_h._map_e2e_p07_protect_state.erase(iter);

    bool ret = e2e_h.generateE2EField(TARGET_NODE_MASTER_MCU, frame, 22, E2E_PROFILE_P07, err);
    EXPECT_EQ(ret, false);

    auto iter2 = e2e_h._map_e2e_p04_protect_state.find(TARGET_NODE_MASTER_MCU);
    e2e_h._map_e2e_p04_protect_state.erase(iter2);
    ret = e2e_h.generateE2EField(TARGET_NODE_MASTER_MCU, frame, 22, E2E_PROFILE_P04, err);
    EXPECT_EQ(ret, false);

    ret = e2e_h.generateE2EField(TARGET_NODE_MASTER_MCU, frame, 22, 9, err);
    EXPECT_EQ(ret, false);

    EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].support_e2e = 1;

    ret = e2e_h.generateE2EField(TARGET_NODE_SLAVE_MCU, frame, 1, E2E_PROFILE_P07, err);
    EXPECT_EQ(ret, false);

    ret = e2e_h.generateE2EField(TARGET_NODE_SLAVE_MCU, frame, 22, E2E_PROFILE_P07, err);
    EXPECT_EQ(ret, true);

    ret = e2e_h.generateE2EField(TARGET_NODE_SLAVE_MCU, frame, 22, E2E_PROFILE_P04, err);
    EXPECT_EQ(ret, true);

    EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].support_e2e = 0;
    ret = e2e_h.generateE2EField(TARGET_NODE_SLAVE_MCU, frame, 22, E2E_PROFILE_P07, err);
    EXPECT_EQ(ret, true);

    EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].support_e2e = 0;
    ret = e2e_h.generateE2EField(TARGET_NODE_SLAVE_MCU, frame, 22, E2E_PROFILE_P04, err);
    EXPECT_EQ(ret, true);

}

TEST_F(TestDownlinkData, tc19_test_resolveE2EField)
{
    E2eHandler e2e_h(CHAN_ID_SYSTEM_STATE);
    e2e_h.init(0xaa55aa55);

    uint8_t frame[22];
    memset(frame, 0xaa, 22);
    int err = ERR_NONE;

    auto iter = e2e_h._map_e2e_p07_check_state.find(TARGET_NODE_MASTER_MCU);
    e2e_h._map_e2e_p07_check_state.erase(iter);
    bool ret = e2e_h.resolveE2EField(TARGET_NODE_MASTER_MCU, frame, 22, E2E_PROFILE_P07, err);
    EXPECT_EQ(ret, false);

    auto iter2 = e2e_h._map_e2e_p04_check_state.find(TARGET_NODE_MASTER_MCU);
    e2e_h._map_e2e_p04_check_state.erase(iter2);
    ret = e2e_h.resolveE2EField(TARGET_NODE_MASTER_MCU, frame, 22, E2E_PROFILE_P04, err);
    EXPECT_EQ(ret, false);

    ret = e2e_h.resolveE2EField(TARGET_NODE_MASTER_MCU, frame, 22, 9, err);
    EXPECT_EQ(ret, false);

    EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].support_e2e = 1;

    ret = e2e_h.resolveE2EField(TARGET_NODE_SLAVE_MCU, nullptr, 22, E2E_PROFILE_P07, err);
    EXPECT_EQ(ret, false);

    ret = e2e_h.resolveE2EField(TARGET_NODE_SLAVE_MCU, frame, 22, E2E_PROFILE_P07, err);
    EXPECT_EQ(ret, true);

    ret = e2e_h.resolveE2EField(TARGET_NODE_SLAVE_MCU, frame, 22, E2E_PROFILE_P04, err);
    EXPECT_EQ(ret, true);

    EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].support_e2e = 0;
    ret = e2e_h.resolveE2EField(TARGET_NODE_SLAVE_MCU, frame, 22, E2E_PROFILE_P07, err);
    EXPECT_EQ(ret, true);

    EincConfig::getInstance()->_map_ch_id_config[CHAN_ID_SYSTEM_STATE].support_e2e = 0;
    ret = e2e_h.resolveE2EField(TARGET_NODE_SLAVE_MCU, frame, 22, E2E_PROFILE_P04, err);
    EXPECT_EQ(ret, true);

}

TEST_F(TestDownlinkData, tc20_handleDownlinkMsg_sync_1)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided

    uint8_t ch_id = CHAN_ID_EINC_INTERNAL;
    uint8_t msg_id = 0xaa;

    std::vector<uint8_t> msg_data;
    msg_data.resize(100, 0xaa);
    uint32_t sent_num = 0;
    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(true, TARGET_NODE_MASTER_MCU, ch_id, msg_id, msg_data, sent_num);

    EXPECT_EQ(ret, ERR_SEND_FAIL);
    EXPECT_EQ(sent_num, 0); //no ACK reply, sent num = 0

    usleep(200000);
    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

ssize_t sendto_stub(int sockfd, const void *buf, size_t len, int flags,
                      const struct sockaddr *dest_addr, socklen_t addrlen)
{
    return 2;
}

TEST_F(TestDownlinkData, tc20_handleDownlinkMsg_sendto_not_complete)
{
    std::string self_node = "MasterSoc";

    EincConfig::getInstance()->init(self_node);
    EincDataHandler::getInstance()->init(false);
    EincDataHandler::getInstance()->_protocol_version = "10";
    EincDataHandler::getInstance()->_protocol_decided = true; //make protocol decided

    uint8_t ch_id = CHAN_ID_EINC_INTERNAL;
    uint8_t msg_id = 0xaa;

    std::vector<uint8_t> msg_data;
    msg_data.resize(100, 0xaa);
    uint32_t sent_num = 0;

    Stub stub;
    stub.set(sendto, sendto_stub);

    int ret = EincDataHandler::getInstance()->handleDownlinkMsg(false, TARGET_NODE_MASTER_MCU, ch_id, msg_id, msg_data, sent_num);

    EXPECT_EQ(ret, ERR_SEND_NOT_COMPLETE);
    EXPECT_EQ(sent_num, 0);
    
    usleep(200000);
    stub.reset(sendto);

    EincDataHandler::getInstance()->deinit();
    EincConfig::getInstance()->deinit();
}

