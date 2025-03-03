#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <fstream>
#include <error/error_code.h>
#include "inc_protocol/inc_protocol.h"
#include "inc_protocol/inc_logger.h"
#include "config/inc_config.h"

namespace platform {
namespace inc {
namespace test {

class MockIncLogger : public inc_logger {
public:
    MockIncLogger() = default;
    ~MockIncLogger() override = default;
    MOCK_METHOD(void, logout, (LogLevel, std::string), (override));
};

class MockIncReceiver : public inc_receiver {
public:
    MockIncReceiver() {}
    ~MockIncReceiver() = default;
    MOCK_METHOD(void, onReceive, (uint8_t, int32_t, const void*, uint32_t), (override));
    MOCK_METHOD(void, onReceive, (uint8_t, uint8_t, int32_t, const void*, uint32_t), (override));
};

class IncProtocolTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create test config file
        createTestConfigFile();
        mock_logger = std::make_shared<MockIncLogger>();
        mock_receiver = std::make_shared<MockIncReceiver>();
    }

    void TearDown() override {
        inc_protocol::getInstance().deinit();
        // Remove test config file
        std::remove("test_config.json");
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

    std::shared_ptr<MockIncLogger> mock_logger;
    std::shared_ptr<MockIncReceiver> mock_receiver;
};

TEST_F(IncProtocolTest, InitWithNullLogger) {
    std::string config_path = "test_config.json";
    int32_t ret = inc_protocol::getInstance().init(config_path, nullptr);
    EXPECT_EQ(ret, ERR_INVALID_PARAM);
}

TEST_F(IncProtocolTest, InitWithValidLogger) {
    std::string config_path = "test_config.json";
    EXPECT_CALL(*mock_logger, logout(testing::_, testing::_))
        .Times(testing::AnyNumber());
    int32_t ret = inc_protocol::getInstance().init(config_path, mock_logger, mock_receiver);
    EXPECT_EQ(ret, ERR_NONE);
}

TEST_F(IncProtocolTest, InitWithNullReceiver) {
    std::string config_path = "test_config.json";
    EXPECT_CALL(*mock_logger, logout(testing::_, testing::_))
        .Times(testing::AnyNumber());
    int32_t ret = inc_protocol::getInstance().init(config_path, mock_logger);
    EXPECT_EQ(ret, ERR_NONE);
}

TEST_F(IncProtocolTest, SendAsyncWithNullBuffer) {
    std::string config_path = "test_config.json";
    EXPECT_CALL(*mock_logger, logout(testing::_, testing::_))
        .Times(testing::AnyNumber());
    int32_t ret = inc_protocol::getInstance().init(config_path, mock_logger, mock_receiver);
    EXPECT_EQ(ret, ERR_NONE);
    ret = inc_protocol::getInstance().sendAsync(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, nullptr, 0);
    EXPECT_EQ(ret, ERR_INVALID_PARAM);
}

TEST_F(IncProtocolTest, SendAsyncWithValidData) {
    std::string config_path = "test_config.json";
    EXPECT_CALL(*mock_logger, logout(testing::_, testing::_))
        .Times(testing::AnyNumber());
    int32_t ret = inc_protocol::getInstance().init(config_path, mock_logger, mock_receiver);
    EXPECT_EQ(ret, ERR_NONE);
    uint8_t data[] = {0x01, 0x02, 0x03};
    ret = inc_protocol::getInstance().sendAsync(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, data, sizeof(data));
    EXPECT_EQ(ret, sizeof(data));
}

TEST_F(IncProtocolTest, SendSyncWithNullBuffer) {
    std::string config_path = "test_config.json";
    EXPECT_CALL(*mock_logger, logout(testing::_, testing::_))
        .Times(testing::AnyNumber());
    int32_t ret = inc_protocol::getInstance().init(config_path, mock_logger, mock_receiver);
    EXPECT_EQ(ret, ERR_NONE);
    ret = inc_protocol::getInstance().sendSync(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, nullptr, 0);
    EXPECT_EQ(ret, ERR_INVALID_PARAM);
}

TEST_F(IncProtocolTest, SendSyncWithValidData) {
    std::string config_path = "test_config.json";
    EXPECT_CALL(*mock_logger, logout(testing::_, testing::_))
        .Times(testing::AnyNumber());
    int32_t ret = inc_protocol::getInstance().init(config_path, mock_logger, mock_receiver);
    EXPECT_EQ(ret, ERR_NONE);
    uint8_t data[] = {0x01, 0x02, 0x03};
    ret = inc_protocol::getInstance().sendSync(TARGET_NODE_MASTER_MCU, CHAN_ID_SYSTEM_STATE, data, sizeof(data));
    EXPECT_EQ(ret, ERR_SEND_FAIL);
}

}  // namespace test
}  // namespace inc
}  // namespace platform 