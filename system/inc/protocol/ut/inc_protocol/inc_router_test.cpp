#include <fstream>
#include <sys/socket.h>
#include <arpa/inet.h>

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <google/stub.h>
#include <vector>
#include <thread>
#include <chrono>

#include "inc_protocol/inc_router.h"
#include "config/inc_config.h"
#include "frame/inc_frame.h"
#include "inc_protocol/inc_receiver.h"
#include "monitor/inc_monitor.h"

namespace platform {
namespace inc {
namespace test {

const uint8_t TEST_NODE_ID = 1;

class MockTransceiver : public IncTransceiver {
public:
    MockTransceiver(uint8_t node_id, TransceiverType type, const std::string config, TransRecvHandler func)
        : IncTransceiver(node_id, type, config, func) {}
    ~MockTransceiver() override = default;
    MOCK_METHOD(int32_t, init, (), (override));
    MOCK_METHOD(void, start, (), (override));
    MOCK_METHOD(int32_t, parseConfigFile, (const std::string), (override));
    MOCK_METHOD(int32_t, sendData, (uint8_t*, uint32_t), (override));
    MOCK_METHOD(void, recv, (), (override));
};

class IncRouterTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create test config file
        TransRecvHandler recv_handler_mock = [this](uint8_t node_id, uint8_t* data, uint32_t size) {};
        createTestConfigFile();
        router = std::make_shared<IncRouter>();
        mock_transceiver = std::make_shared<MockTransceiver>(TEST_NODE_ID, TransceiverType::ASYNC, "", recv_handler_mock);
    }

    void TearDown() override {
        // Remove test config file
        std::remove("test_config.json");
        router->deinit();
    }

    void createTestConfigFile() {
        std::ofstream config_file("test_config.json");
        config_file << R"({
          "UserName": "INC",
          "Nodes" : 
          [
            {
              "Node_id"    : 2,
              "TargetNode" : "MASTER_MCU",
              "INC_TYPE"   : "UDP",

              "Config"     : 
              {
                "SouceIP": "127.0.0.1",
                  "SourceAsyncPort": 8888,
                  "SourceSyncPort": 8889,
            
                  "TargetIP": "127.0.0.1",
                  "TargetAsyncPort": 9999,
                  "TargetSyncPort": 9998
              }

            }
          ]
        })";
        config_file.close();
    }

    std::shared_ptr<IncRouter> router;
    std::shared_ptr<MockTransceiver> mock_transceiver;
};

static int setsockopt_stub(int __fd, int __level, int __optname, const void *__optval, socklen_t __optlen)
{
    static int32_t counter = 0;
    counter++;
    if (counter == 2)
    {
        return -1;
    }
    else
    {
        return counter;
    }
}

static int setsockopt_stub1(int __fd, int __level, int __optname, const void *__optval, socklen_t __optlen)
{
    return -1;
}

TEST_F(IncRouterTest, parseConfigFileTest)
{
    // ERR_FILE_CAN_NOT_OPEN
    std::shared_ptr<IncRouter> testRouter = std::make_shared<IncRouter>();
    std::string config_path = "not_exist_config_file.json";
    EXPECT_EQ(testRouter->parseConfigFile(config_path), ERR_FILE_CAN_NOT_OPEN);

    // ERR_FILE_CFG_INVALIDATE
    config_path = "ERR_FILE_CFG_INVALIDATE.json";
    std::ofstream config_file(config_path.c_str());
    config_file << R"({
        "INC_TYPE" : "IC"
        "MASTER_SOC": {
            "IP": "127.0.0.1",
            "AsyncPort": 8888,
            "SyncPort": 8889
        }
    })";
    config_file.close();
    EXPECT_EQ(testRouter->parseConfigFile(config_path), ERR_FILE_CFG_INVALIDATE);

    // ERR_INVALID_INC_TYPE
    config_path = "ERR_INVALID_INC_TYPE.json";
    std::ofstream config_file_1(config_path.c_str());
    config_file_1 << R"({
          "UserName": "INC",
          "Nodes" : 
          [
            {
              "Node_id"    : 2,
              "TargetNode" : "MASTER_MCU",
              "INC_TYPE"   : "error",

              "Config"     : 
              {
                "SouceIP": "127.0.0.1",
                  "SourceAsyncPort": 8888,
                  "SourceSyncPort": 8889,
            
                  "TargetIP": "127.0.0.1",
                  "TargetAsyncPort": 9999,
                  "TargetSyncPort": 9998
              }

            }
          ]
        })";
    config_file_1.close();
    EXPECT_EQ(testRouter->parseConfigFile(config_path), ERR_INVALID_INC_TYPE);
}

TEST_F(IncRouterTest, CreateTransceiverTest) {
    std::string config_path = "test_config.json";
    std::shared_ptr<IncRouter> testRouter = std::make_shared<IncRouter>();

    // Sync trx init error
    Stub stub;
    stub.set(setsockopt, setsockopt_stub);

    testRouter->parseConfigFile(config_path);
    EXPECT_EQ(testRouter->createTransceiver(testRouter->_node_map), ERR_INIT_UDP_ERROR);
    stub.reset(setsockopt);

    // Async trx init error
    stub.set(setsockopt ,setsockopt_stub1);
    EXPECT_EQ(testRouter->createTransceiver(testRouter->_node_map), ERR_INIT_UDP_ERROR);
    stub.reset(setsockopt);
}

static ssize_t sendto_stub (int __fd, const void *__buf, size_t __n,
		       int __flags, __CONST_SOCKADDR_ARG __addr,
		       socklen_t __addr_len)
{
    return -1;
}

TEST_F(IncRouterTest, init) {
    std::string config_path = "test_config.json";
    Stub stub;
    stub.set(sendto, sendto_stub);
    EXPECT_EQ(router->init(config_path), ERR_SEND_FAIL);
    stub.reset(sendto);

    config_path = "Invalid_config.json";
    EXPECT_EQ(router->init(config_path), ERR_FILE_CAN_NOT_OPEN);
}


static Std_ReturnType E2E_P04Protect_Stub(const E2E_P04ConfigType *ConfigPtr, E2E_P04ProtectStateType *StatePtr,
                                     uint8 *DataPtr, uint16 Length)
{
    return E2E_E_INPUTERR_WRONG;
}

TEST_F(IncRouterTest, handshake) {
    std::string config_path = "test_config.json";
    router->_node_map[TARGET_NODE_MASTER_MCU]._recv_handshake = true;
    EXPECT_EQ(router->init(config_path), ERR_NONE);
    
    // SendData error
    router->_node_map[TARGET_NODE_MASTER_MCU]._aa_trx = mock_transceiver;
    EXPECT_CALL(*mock_transceiver, sendData(testing::_, testing::_))
        .WillOnce(testing::Return(1));
    EXPECT_EQ(router->handshake(TARGET_NODE_MASTER_MCU), ERR_SEND_FAIL);
}

TEST_F(IncRouterTest, createIncFrame) {
    router->initChannelDataPassageMap(router->_node_map[TARGET_NODE_MASTER_MCU]._map);
    // INC_VER_V00
    router->_node_map[TARGET_NODE_MASTER_MCU]._protocol_version = IncProtoVersion::V00;
    EXPECT_EQ(router->createIncFrame(TARGET_NODE_MASTER_MCU, nullptr, 0, true), nullptr);
    EXPECT_EQ(router->createIncFrame(TARGET_NODE_MASTER_MCU, CHAN_ID_INC_INTERNAL, true), nullptr);

    router->_node_map[TARGET_NODE_MASTER_MCU]._protocol_version = IncProtoVersion::V10;
    router->createIncFrame(TARGET_NODE_MASTER_MCU, CHAN_ID_INC_INTERNAL, true);
    std::vector<uint8_t> test_frame(24, 0xa);
    router->createIncFrame(TARGET_NODE_MASTER_MCU, test_frame.data(), test_frame.size(), true);
}

TEST_F(IncRouterTest, recordIncProtocolVersion) {
    uint8_t version[] = "EINXV10";
    router->recordIncProtocolVersion(TARGET_NODE_MASTER_MCU, version);
}

TEST_F(IncRouterTest, checkChannel) {
    EXPECT_EQ(router->checkChannel(CHAN_ID_INVALID), false);
}

TEST_F(IncRouterTest, getE2Ehandler) {
    router->initChannelDataPassageMap(router->_node_map[TARGET_NODE_MASTER_MCU]._map);
    router->getE2Ehandler(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, false);
    router->getE2Ehandler(TARGET_NODE_MASTER_MCU, CHAN_ID_INVALID, false);
}

// handleHandshake
TEST_F(IncRouterTest, handleHandshake) {
    // wrong length frame
    std::vector<uint8_t> test_data_single_frame(10, 0xa);
    router->handleHandshake(TARGET_NODE_MASTER_MCU, test_data_single_frame.data(), test_data_single_frame.size());

    // correct handshake frame
    std::shared_ptr<E2eHandler> e2e_handler = std::make_shared<E2eHandler>(CHAN_ID_INC_INTERNAL, E2E_ASYNC_DATA_ID);
    std::shared_ptr<IncFrameV10> handshake_frame = std::make_shared<IncFrameV10>(e2e_handler);
    handshake_frame->fillPayload(CHAN_ID_INC_INTERNAL, nullptr, 0, IncFrameTypeT::FRAME_TYPE_HANDSHAKE);
    router->handleHandshake(TARGET_NODE_MASTER_MCU, handshake_frame->_frame_data[0].data(), handshake_frame->_frame_data[0].size());

    // wrong handshake frame
    std::vector<uint8_t> test_wrong_handshake_frame(27, 0x0);
    router->handleHandshake(TARGET_NODE_MASTER_MCU, test_wrong_handshake_frame.data(), test_wrong_handshake_frame.size());
}

TEST_F(IncRouterTest, sendHeartbeat) {
    // sendHeartbeat
    EXPECT_EQ(router->sendHeartbeat(0, 0), ERR_CREATE_FRAME_FAILED);
    TransRecvHandler recv_handler_mock = [this](uint8_t node_id, uint8_t* data, uint32_t size) {};
    std::shared_ptr<MockTransceiver> mock_transceiver = std::make_shared<MockTransceiver>(TARGET_NODE_MASTER_MCU, TransceiverType::ASYNC, "", recv_handler_mock);
    router->_node_map[TARGET_NODE_MASTER_MCU]._aa_trx = mock_transceiver;
    EXPECT_CALL(*mock_transceiver, sendData(testing::_, testing::_))
        .WillOnce(testing::Return(1))
        .WillOnce(testing::Return(24));

    router->initChannelDataPassageMap(router->_node_map[TARGET_NODE_MASTER_MCU]._map);
    EXPECT_EQ(router->sendHeartbeat(TARGET_NODE_MASTER_MCU, 0), ERR_SEND_NOT_COMPLETE);
    EXPECT_EQ(router->sendHeartbeat(TARGET_NODE_MASTER_MCU, 0), ERR_NONE);

    Stub stub;
    stub.set(E2E_P04Protect, E2E_P04Protect_Stub);
    EXPECT_EQ(router->sendHeartbeat(TARGET_NODE_MASTER_MCU, 0), E2E_E_INPUTERR_WRONG);
    stub.reset(E2E_P04Protect);
    
    router->_node_map[TARGET_NODE_MASTER_MCU]._protocol_version = IncProtoVersion::V00;
    EXPECT_EQ(router->sendHeartbeat(TARGET_NODE_MASTER_MCU, 0), ERR_CREATE_FRAME_FAILED);
}

TEST_F(IncRouterTest, checkFrameValidation) {
    // Prepare test data
    std::vector<uint8_t> test_data_single_frame(10, 0x0);
    std::shared_ptr<E2eHandler> e2e_handler = std::make_shared<E2eHandler>(CHAN_ID_INC_INTERNAL, E2E_ASYNC_DATA_ID);
    std::shared_ptr<IncFrameBase> test_frame = std::make_shared<IncFrameV10>(e2e_handler);
    test_frame->fillPayload(CHAN_ID_INVALID, test_data_single_frame.data(), test_data_single_frame.size());
    uint8_t ch_id = 0;
    uint8_t msg_id = 0;
    // ERR_INVALID_CH_ID
    EXPECT_EQ(router->checkFrameValidation(false, true, test_frame, ch_id, msg_id), ERR_INVALID_CH_ID);

    std::shared_ptr<IncFrameBase> test_frame_1 = std::make_shared<IncFrameV10>(e2e_handler);
    test_frame_1->fillPayload(CHAN_ID_INC_INTERNAL, test_data_single_frame.data(), test_data_single_frame.size());
    EXPECT_EQ(router->checkFrameValidation(false, true, test_frame_1, ch_id, msg_id), ERR_NONE);
    EXPECT_EQ(router->checkFrameValidation(false, true, test_frame_1, ch_id, msg_id), ERR_E2E_CHECK_COUNTER);
    EXPECT_EQ(router->checkFrameValidation(false, false, test_frame_1, ch_id, msg_id), ERR_NONE);

    // Tamper with data and create errors
    test_frame_1->_frame_data[0][0] = 0;
    test_frame_1->_frame_data[0][1] = 0;
    EXPECT_EQ(router->checkFrameValidation(false, false, test_frame_1, ch_id, msg_id), ERR_FRAME_LEN);
}

TEST_F(IncRouterTest, handleDownlinkMsg) {
    router->_node_map[TARGET_NODE_MASTER_MCU]._protocol_version = IncProtoVersion::V10;
    uint8_t test_data [] = "TEST";
    router->handleDownlinkMsg(TARGET_NODE_MASTER_MCU, true, CHAN_ID_INVALID, test_data, 4);
    router->initChannelDataPassageMap(router->_node_map[TARGET_NODE_MASTER_MCU]._map);
    router->_node_map[TARGET_NODE_MASTER_MCU]._aa_trx = mock_transceiver;
    EXPECT_CALL(*mock_transceiver, sendData(testing::_, testing::_))
        .WillOnce(testing::Return(22));

    EXPECT_EQ(router->handleDownlinkMsg(TARGET_NODE_MASTER_MCU, false, CHAN_ID_INC_INTERNAL, test_data, 4), ERR_SEND_NOT_COMPLETE);

    Stub stub;
    stub.set(E2E_P04Protect, E2E_P04Protect_Stub);
    EXPECT_EQ(router->handleDownlinkMsg(TARGET_NODE_MASTER_MCU, false, CHAN_ID_INC_INTERNAL, test_data, 4), ERR_FILL_FRAME_FAILED);
    stub.reset(E2E_P04Protect);

    router->_node_map[TARGET_NODE_MASTER_MCU]._protocol_version = IncProtoVersion::V00;
    EXPECT_EQ(router->handleDownlinkMsg(TARGET_NODE_MASTER_MCU, false, CHAN_ID_INC_INTERNAL, test_data, 4), ERR_CREATE_FRAME_FAILED);
}

TEST_F(IncRouterTest, handleUplinkFrame) {
    router->initChannelDataPassageMap(router->_node_map[TARGET_NODE_MASTER_MCU]._map);

    // upload data before handshake decided
    uint8_t test_data[] = "TEST";
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, test_data, sizeof(test_data));

    // upload handshake frame
    std::shared_ptr<E2eHandler> e2e_handler = std::make_shared<E2eHandler>(CHAN_ID_INC_INTERNAL, E2E_ASYNC_DATA_ID);
    std::shared_ptr<IncFrameBase> handshakeFrame = std::make_shared<IncFrameV10>(e2e_handler);
    static_cast<void>(handshakeFrame->fillPayload(CHAN_ID_INC_INTERNAL, nullptr, 0, IncFrameTypeT::FRAME_TYPE_HANDSHAKE));
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, handshakeFrame->_frame_data[0].data(), handshakeFrame->_frame_data[0].size());

    // ERR_PROTOCOL_VERSION
    router->_node_map[TARGET_NODE_MASTER_MCU]._protocol_version = IncProtoVersion::V00;
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, test_data, sizeof(test_data));

    // CHAN_ID_LOOPBACK_TEST
    router->_node_map[TARGET_NODE_MASTER_MCU]._protocol_version = IncProtoVersion::V10;
    std::vector<uint8_t> test_loopback_data(10, 0xAA);
    std::shared_ptr<E2eHandler> loopback_e2e_handler = std::make_shared<E2eHandler>(CHAN_ID_LOOPBACK_TEST, E2E_ASYNC_DATA_ID);
    std::shared_ptr<IncFrameBase> test_loopback_frame = std::make_shared<IncFrameV10>(loopback_e2e_handler);
    test_loopback_frame->fillPayload(CHAN_ID_LOOPBACK_TEST, test_loopback_data.data(), test_loopback_data.size());
    test_loopback_frame->fillPayload(CHAN_ID_SYSTEM_STATE, test_loopback_data.data(), test_loopback_data.size());
    test_loopback_frame->fillPayload(CHAN_ID_INC_INTERNAL, test_loopback_data.data(), test_loopback_data.size());
    test_loopback_frame->fillPayload(CHAN_ID_INVALID, test_loopback_data.data(), test_loopback_data.size());
    IncMonitor::getInstance()->_delay_status_map[TARGET_NODE_MASTER_MCU].start_time = 0;
    IncMonitor::getInstance()->_delay_status_map[TARGET_NODE_MASTER_MCU].inDelayTest = true;
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, test_loopback_frame->_frame_data[0].data(), test_loopback_frame->_frame_data[0].size());
    IncMonitor::getInstance()->_delay_status_map[TARGET_NODE_MASTER_MCU].inDelayTest = false;
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, test_loopback_frame->_frame_data[0].data(), test_loopback_frame->_frame_data[0].size());

    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, test_loopback_frame->_frame_data[1].data(), test_loopback_frame->_frame_data[1].size());
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, test_loopback_frame->_frame_data[2].data(), test_loopback_frame->_frame_data[2].size());
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, test_loopback_frame->_frame_data[3].data(), test_loopback_frame->_frame_data[3].size());

    // FRAME_TYPE_MULTI_DATA
    std::vector<uint8_t> multi_loopback_data(FRAME_LEN_MULTI_MAX_PAYLOAD_V10, 0xBB);
    std::shared_ptr<E2eHandler> multi_e2e_handler = std::make_shared<E2eHandler>(CHAN_ID_LOOPBACK_TEST, E2E_ASYNC_DATA_ID);
    std::shared_ptr<IncFrameBase> multi_frame = std::make_shared<IncFrameV10>(multi_e2e_handler);
    multi_frame->fillPayload(CHAN_ID_LOOPBACK_TEST, multi_loopback_data.data(), multi_loopback_data.size());

    std::shared_ptr<inc_receiver> receiver = std::make_unique<inc_receiver>();
    DataPassage::setIncReceiver(receiver);
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, multi_frame->_frame_data[0].data(), multi_frame->_frame_data[0].size());
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, multi_frame->_frame_data[1].data(), multi_frame->_frame_data[1].size());
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, multi_frame->_frame_data[2].data(), multi_frame->_frame_data[2].size());

    std::shared_ptr<E2eHandler> multi_invalid_channel_e2e_handler = std::make_shared<E2eHandler>(CHAN_ID_INVALID, E2E_ASYNC_DATA_ID);
    std::shared_ptr<IncFrameBase> multi_invalid_channel_frame = std::make_shared<IncFrameV10>(multi_invalid_channel_e2e_handler);
    multi_invalid_channel_frame->fillPayload(CHAN_ID_INVALID, multi_loopback_data.data(), multi_loopback_data.size());
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, multi_invalid_channel_frame->_frame_data[0].data(), multi_invalid_channel_frame->_frame_data[0].size());
    
    // Heartbeat
    std::vector<uint8_t> heartbeat_data(4, 0x0);
    std::shared_ptr<E2eHandler> hearatbeat_e2e_handler = std::make_shared<E2eHandler>(CHAN_ID_INC_INTERNAL, E2E_ASYNC_DATA_ID);
    std::shared_ptr<IncFrameBase> heartbeat_frame = std::make_shared<IncFrameV10>(hearatbeat_e2e_handler);
    heartbeat_frame->fillPayload(CHAN_ID_INC_INTERNAL, heartbeat_data.data(), heartbeat_data.size(), IncFrameTypeT::FRAME_TYPE_HEART_BEAT);
    // _HeartbeatHandleFunc == nullptr
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, heartbeat_frame->_frame_data[0].data(), heartbeat_frame->_frame_data[0].size());
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, heartbeat_frame->_frame_data[0].data(), heartbeat_frame->_frame_data[0].size());

    // unsupported frame type
    std::vector<uint8_t> unknow_frame_type_data(24, 0x0);
    unknow_frame_type_data[FRAME_OFFSET_INC_CH_ID] = CHAN_ID_INC_INTERNAL;
    router->handleUplinkFrame(TARGET_NODE_MASTER_MCU, unknow_frame_type_data.data(), unknow_frame_type_data.size());
}

TEST_F(IncRouterTest, handleUplinkFrameSync) {
    router->initChannelDataPassageMap(router->_node_map[TARGET_NODE_MASTER_MCU]._map);
    // upload data before handshake decided
    uint8_t test_data[] = "TEST";
    router->_node_map[TARGET_NODE_MASTER_MCU]._protocol_version = IncProtoVersion::V_UNKNOWN;
    router->handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, test_data, sizeof(test_data));

    // ERR_PROTOCOL_VERSION
    router->_node_map[TARGET_NODE_MASTER_MCU]._protocol_version = IncProtoVersion::V10;
    router->handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, test_data, sizeof(test_data));

    // FRAME_TYPE_SINGLE_DATA
    router->_node_map[TARGET_NODE_MASTER_MCU]._protocol_version = IncProtoVersion::V10;
    std::vector<uint8_t> test_loopback_data(30, 0xAA);
    std::shared_ptr<E2eHandler> loopback_e2e_handler = std::make_shared<E2eHandler>(CHAN_ID_LOOPBACK_TEST, E2E_SYNC_DATA_ID);
    std::shared_ptr<IncFrameBase> test_loopback_frame = std::make_shared<IncFrameV10>(loopback_e2e_handler);
    test_loopback_frame->fillPayload(CHAN_ID_LOOPBACK_TEST, test_loopback_data.data(), test_loopback_data.size());
    test_loopback_frame->fillPayload(CHAN_ID_INC_INTERNAL, test_loopback_data.data(), test_loopback_data.size());
    test_loopback_frame->fillPayload(CHAN_ID_INVALID, test_loopback_data.data(), test_loopback_data.size());
    router->handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, test_loopback_frame->_frame_data[0].data(), test_loopback_frame->_frame_data[0].size());
    router->handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, test_loopback_frame->_frame_data[1].data(), test_loopback_frame->_frame_data[1].size());
    router->handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, test_loopback_frame->_frame_data[2].data(), test_loopback_frame->_frame_data[2].size());

    // FRAME_TYPE_ACK
    std::vector<uint8_t> test_ack_data(FRAME_OFFSET_PAYLOAD + PAYLOAD_LEN_ACK_FRAME, 0x0);
    test_ack_data[FRAME_OFFSET_INC_TYPE]  = static_cast<uint8_t>(platform::inc::IncFrameTypeT::FRAME_TYPE_ACK);
    test_ack_data[FRAME_OFFSET_INC_CH_ID] = CHAN_ID_LOOPBACK_TEST;
    test_ack_data[FRAME_OFFSET_E2E_LEN_LOW_BYTE_P04] = FRAME_OFFSET_PAYLOAD + PAYLOAD_LEN_ACK_FRAME;
    router->handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, test_ack_data.data(), test_ack_data.size());

    // FRAME_TYPE_ACK error_package_size
    std::vector<uint8_t> test_ack_err_pack_size_data(FRAME_OFFSET_PAYLOAD + PAYLOAD_LEN_ACK_FRAME + 1, 0x0);
    test_ack_err_pack_size_data[FRAME_OFFSET_INC_TYPE]  = static_cast<uint8_t>(platform::inc::IncFrameTypeT::FRAME_TYPE_ACK);
    test_ack_err_pack_size_data[FRAME_OFFSET_INC_CH_ID] = CHAN_ID_LOOPBACK_TEST;
    test_ack_err_pack_size_data[FRAME_OFFSET_E2E_LEN_LOW_BYTE_P04] = FRAME_OFFSET_PAYLOAD + PAYLOAD_LEN_ACK_FRAME + 1;
    router->handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, test_ack_err_pack_size_data.data(), test_ack_err_pack_size_data.size());

    test_ack_err_pack_size_data[FRAME_OFFSET_E2E_LEN_LOW_BYTE_P04] = FRAME_OFFSET_PAYLOAD + PAYLOAD_LEN_ACK_FRAME;
    router->handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, test_ack_err_pack_size_data.data(), test_ack_err_pack_size_data.size());

    // unknow frame type
    std::vector<uint8_t> invalid_test_data(FRAME_OFFSET_PAYLOAD + 1, 0x0);
    invalid_test_data[FRAME_OFFSET_INC_TYPE]  = static_cast<uint8_t>(platform::inc::IncFrameTypeT::FRAME_TYPE_FLOW_CTRL);
    invalid_test_data[FRAME_OFFSET_INC_CH_ID] = CHAN_ID_LOOPBACK_TEST;
    invalid_test_data[FRAME_OFFSET_E2E_LEN_LOW_BYTE_P04] = FRAME_OFFSET_PAYLOAD;
    router->handleUplinkFrameSync(TARGET_NODE_MASTER_MCU, invalid_test_data.data(), invalid_test_data.size());
}

TEST_F(IncRouterTest, replySyncAck) {
    router->initChannelDataPassageMap(router->_node_map[TARGET_NODE_MASTER_MCU]._map);

    Stub stub;
    stub.set(E2E_P04Protect, E2E_P04Protect_Stub);
    router->replySyncAck(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, 0, 0);
    stub.reset(E2E_P04Protect);
    
    router->_node_map[TARGET_NODE_MASTER_MCU]._ss_trx = mock_transceiver;

    EXPECT_CALL(*mock_transceiver, sendData(testing::_, testing::_))
        .WillOnce(testing::Return(FRAME_OFFSET_PAYLOAD + PAYLOAD_LEN_ACK_FRAME))
        .WillOnce(testing::Return(FRAME_OFFSET_PAYLOAD));
    router->replySyncAck(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, 0, 0);
    router->replySyncAck(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, 0, 0);
}

class IncDataPassageTest : public ::testing::Test {
protected:
    void SetUp() override {
        DataPassageptr = std::make_shared<DataPassage>(CHAN_ID_INC_INTERNAL);
        TransRecvHandler recv_handler_mock = [this](uint8_t node_id, uint8_t* data, uint32_t size) {};
        mock_transceiver = std::make_shared<MockTransceiver>(TARGET_NODE_MASTER_MCU, TransceiverType::ASYNC, "", recv_handler_mock);
        e2e_handler = std::make_shared<E2eHandler>(CHAN_ID_INC_INTERNAL, E2E_ASYNC_DATA_ID);
    }

    void TearDown() override {
    }

    std::shared_ptr<DataPassage> DataPassageptr;
    std::shared_ptr<MockTransceiver> mock_transceiver;
    std::shared_ptr<E2eHandler> e2e_handler;
};

TEST_F(IncDataPassageTest, sendData) {
    EXPECT_EQ(DataPassageptr->sendData(nullptr, nullptr), ERR_INVALID_HANDLE);
}


TEST_F(IncDataPassageTest, sendDataSync) {
    EXPECT_EQ(DataPassageptr->sendDataSync(nullptr, nullptr), ERR_INVALID_HANDLE);

    // Test ERR_INVALID_FRAME_TYPE
    std::shared_ptr<IncFrameBase> test_frame = std::make_shared<IncFrameV10>(e2e_handler);
    EXPECT_EQ(DataPassageptr->sendDataSync(mock_transceiver, test_frame), ERR_INVALID_FRAME_TYPE);

    // Send Failed
    EXPECT_CALL(*mock_transceiver, sendData(testing::_, testing::_))
        .WillOnce(testing::Return(-1))
        .WillOnce(testing::Return(FRAME_LEN_MAX_SIZE_V10))
        .WillOnce(testing::Return(FRAME_LEN_MAX_SIZE_V10));

    std::vector<uint8_t> test_data_single_frame(FRAME_LEN_MAX_PAYLOAD, 0xa);
    test_frame->fillPayload(CHAN_ID_INC_INTERNAL, test_data_single_frame.data(), test_data_single_frame.size());
    EXPECT_EQ(DataPassageptr->sendDataSync(mock_transceiver, test_frame), ERR_SEND_FAIL);
    

    // SendSync successful
    std::thread sendSyncThread ([=]() {EXPECT_EQ(DataPassageptr->sendDataSync(mock_transceiver, test_frame), FRAME_LEN_MAX_SIZE_V10);});

    // sleep is must
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    std::thread mock_waitsync_ack_thread(
        [=]()
        {
            DataPassageptr->_recv_sync_ack = true;
            DataPassageptr->_cond_sync.notify_one();
        }
    );

    if (mock_waitsync_ack_thread.joinable())
    {
        mock_waitsync_ack_thread.join();
    }

    if (sendSyncThread.joinable())
    {
        sendSyncThread.join();
    }


    std::thread sendSyncThread_negtive_ack ([=]() {EXPECT_EQ(DataPassageptr->sendDataSync(mock_transceiver, test_frame), ERR_SEND_FAIL_NO_ACK);});
    // sleep is must
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    std::thread mock_waitsync_ack_thread_negtive_ack(
        [=]()
        {
            DataPassageptr->_recv_sync_ack = true;
            DataPassageptr->_recv_negtive_ack = true;
            DataPassageptr->_cond_sync.notify_one();
        }
    );
    if (mock_waitsync_ack_thread_negtive_ack.joinable())
    {
        mock_waitsync_ack_thread_negtive_ack.join();
    }

    if (sendSyncThread_negtive_ack.joinable())
    {
        sendSyncThread_negtive_ack.join();
    }
}


TEST_F(IncDataPassageTest, recvSyncAck) {
    DataPassageptr->recvSyncAck(0, 0, 0);
    EXPECT_EQ(DataPassageptr->_recv_sync_ack , true);

    DataPassageptr->_recv_sync_ack = false;
    DataPassageptr->recvSyncAck(0, 0, 1);
    EXPECT_EQ(DataPassageptr->_recv_sync_ack, true);
    EXPECT_EQ(DataPassageptr->_recv_negtive_ack, true);

    DataPassageptr->_recv_sync_ack = false;
    DataPassageptr->_recv_negtive_ack = false;
    DataPassageptr->recvSyncAck(0, 1, 0);
    EXPECT_EQ(DataPassageptr->_recv_sync_ack, false);
    EXPECT_EQ(DataPassageptr->_recv_negtive_ack, false);
}

TEST_F(IncDataPassageTest, recvData) {
    // inc_frame is nullptr
    DataPassageptr->recvData(TARGET_NODE_MASTER_MCU, nullptr, 0);

    std::shared_ptr<inc_receiver> receiver = std::make_unique<inc_receiver>();
    DataPassage::setIncReceiver(receiver);
    std::vector<uint8_t> test_data_single_frame(100, 0xa);
    std::shared_ptr<IncFrameBase> test_frame = std::make_shared<IncFrameV10>(e2e_handler);
    test_frame->fillPayload(CHAN_ID_INC_INTERNAL, test_data_single_frame.data(), test_data_single_frame.size());
    DataPassageptr->recvData(TARGET_NODE_MASTER_MCU, test_frame, 0);
}

TEST_F(IncDataPassageTest, handleMultiframePayload) {
    std::vector<uint8_t> test_data_single_frame(100, 0xa);
    std::shared_ptr<IncFrameBase> test_frame = std::make_shared<IncFrameV10>(e2e_handler);
    test_frame->fillPayload(CHAN_ID_INC_INTERNAL, test_data_single_frame.data(), test_data_single_frame.size());

    // _stored_incFrame not exist
    DataPassageptr->handleMultiframePayload(TARGET_NODE_MASTER_MCU, test_frame, 0);

    // REPEAT_FRAME 
    DataPassageptr->handleMultiframePayload(TARGET_NODE_MASTER_MCU, test_frame, 0);

    // Same Frame
    std::vector<uint8_t> test_data_multi_frame(3000, 0xa);
    std::shared_ptr<IncFrameBase> test_multi_frame = std::make_shared<IncFrameV10>(e2e_handler);
    test_multi_frame->fillPayload(CHAN_ID_INC_INTERNAL, test_data_multi_frame.data(), test_data_multi_frame.size());

    GetE2EFunc testFunc = [&](uint8_t chanid) {
        std::cout << "Mock GetE2EFunc channel id : " << static_cast<int32_t>(chanid) << std::endl;
        return this->e2e_handler;};

    std::shared_ptr<IncFrameBase> first_frame = std::make_shared<IncFrameV10>(test_multi_frame->_frame_data[0].data(), test_multi_frame->_frame_data[0].size(), testFunc);
    std::shared_ptr<IncFrameBase> second_frame = std::make_shared<IncFrameV10>(test_multi_frame->_frame_data[1].data(), test_multi_frame->_frame_data[1].size(), testFunc);
    std::shared_ptr<IncFrameBase> third_frame = std::make_shared<IncFrameV10>(test_multi_frame->_frame_data[2].data(), test_multi_frame->_frame_data[2].size(), testFunc);

    std::shared_ptr<inc_receiver> receiver = std::make_unique<inc_receiver>();
    DataPassage::setIncReceiver(receiver);
    DataPassageptr->handleMultiframePayload(TARGET_NODE_MASTER_MCU, first_frame, 0);
    DataPassageptr->handleMultiframePayload(TARGET_NODE_MASTER_MCU, second_frame, 0);
    DataPassageptr->handleMultiframePayload(TARGET_NODE_MASTER_MCU, third_frame, 0);

    DataPassageptr->handleMultiframePayload(TARGET_NODE_MASTER_MCU, third_frame, 0);
    std::this_thread::sleep_for(std::chrono::milliseconds(INC_MULTI_TIMEOUT * 2));

}


}  // namespace test
}  // namespace inc
}  // namespace platform 
