#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <fstream>
#include <thread>
#include <google/stub.h>
#include <arpa/inet.h>

#include "transceiver/udp_transceiver.h"
#include "error/error_code.h"


namespace platform {
namespace inc {
namespace test {


const uint8_t TEST_NODE_ID = 1;

class UdpTransceiverTest : public ::testing::Test {
protected:
    void SetUp() override {
        
        // Create mock receive handler
        recv_handler = [this](uint8_t node_id, uint8_t* data, uint32_t size) {
            handleReceivedData(node_id, data, size);
        };
    }

    void TearDown() override {
        // Remove test config file
        std::remove("test_config.json");
    }

    std::string test_config = R"({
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
    MOCK_METHOD(void, handleReceivedData, (uint8_t, uint8_t*, uint32_t));

    TransRecvHandler recv_handler;
};

// Test constructor and destructor
TEST_F(UdpTransceiverTest, ConstructorDestructor) {
    {
        UdpTransceiver trx(TEST_NODE_ID, TransceiverType::ASYNC, test_config, recv_handler);
        EXPECT_EQ(trx._type, TransceiverType::ASYNC);
        EXPECT_EQ(trx._udp_sockfd, Invalid_FD);
    }
    // Destructor will be called automatically
}

static int socket_stub(int __domain, int __type, int __protocol)
{
    return -1;
}

static int setsockopt_stub(int __fd, int __level, int __optname, const void *__optval, socklen_t __optlen)
{
    return -1;
}

// Test initialization
TEST_F(UdpTransceiverTest, Initialization) {
    // Test normal config file
    UdpTransceiver trx(TEST_NODE_ID, TransceiverType::ASYNC, test_config, recv_handler);
    EXPECT_EQ(trx.init(), ERR_NONE);

    // Test setsockopt error
    Stub stub;
    stub.set(setsockopt, setsockopt_stub);
    EXPECT_EQ(trx.init(), ERR_INIT_UDP_ERROR);
    stub.reset(setsockopt);

    // Test socket error
    stub.set(socket, socket_stub);
    EXPECT_EQ(trx.init(), ERR_INIT_UDP_ERROR);
    stub.reset(socket);

    // Test invalid config file
    UdpTransceiver trx_invalid(TEST_NODE_ID, TransceiverType::ASYNC, "invalid_config.json", recv_handler);
    EXPECT_EQ(trx_invalid.init(), ERR_FILE_CFG_INVALIDATE);
}

// Test config file parsing
TEST_F(UdpTransceiverTest, ConfigParsing) {
    UdpTransceiver async_trx(TEST_NODE_ID, TransceiverType::ASYNC, test_config, recv_handler);
    EXPECT_EQ(async_trx.parseConfigFile(test_config), ERR_NONE);
    
    UdpTransceiver sync_trx(TEST_NODE_ID, TransceiverType::SYNC, test_config, recv_handler);
    EXPECT_EQ(sync_trx.parseConfigFile(test_config), ERR_NONE);

    // Test validateConfig
    std::string Invalid_MASTER_SOC_IP_config = R"({
            "MASTER_SOC": {
                "IP": "1270.0.1",
                "AsyncPort": 8888,
                "SyncPort": 8889
            },
            "MASTER_MCU": {
                "IP": "127.0.0.1",
                "AsyncPort": 9999,
                "SyncPort": 9998
            }
        })";

    UdpTransceiver async_trx_invaild_ip(TEST_NODE_ID, TransceiverType::ASYNC, Invalid_MASTER_SOC_IP_config, recv_handler);
    EXPECT_EQ(async_trx_invaild_ip.parseConfigFile(Invalid_MASTER_SOC_IP_config), ERR_FILE_CFG_INVALIDATE);
}

// Test invalid IP validation
TEST_F(UdpTransceiverTest, IPValidation) {
    UDP_Node node;
    
    // Test valid IP
    node.ip = "192.168.1.1";
    EXPECT_TRUE(node.isValidIPv4Address(node.ip));
    
    // Test invalid IPs
    node.ip = "256.1.2.3";
    EXPECT_FALSE(node.isValidIPv4Address(node.ip));
    
    node.ip = "1.2.3";
    EXPECT_FALSE(node.isValidIPv4Address(node.ip));
    
    node.ip = "1.2.3.4.5";
    EXPECT_FALSE(node.isValidIPv4Address(node.ip));
    
    node.ip = "abc.def.ghi.jkl";
    EXPECT_FALSE(node.isValidIPv4Address(node.ip));
}

// Test UDP node validation
TEST_F(UdpTransceiverTest, NodeValidation) {
    UDP_Node valid_node("127.0.0.1", 8888);
    EXPECT_TRUE(valid_node.isValidate());
    
    UDP_Node invalid_node1(Invalid_IP, 8888);
    EXPECT_FALSE(invalid_node1.isValidate());
    
    UDP_Node invalid_node2("127.0.0.1", Invalid_Port);
    EXPECT_FALSE(invalid_node2.isValidate());
}

// Test send data
TEST_F(UdpTransceiverTest, SendData) {
    UdpTransceiver trx(TEST_NODE_ID, TransceiverType::ASYNC, test_config, recv_handler);
    trx.init();
    
    uint8_t data[] = {0x01, 0x02, 0x03};
    
    // Test normal send
    EXPECT_GE(trx.sendData(data, sizeof(data)), 0);

    // Test send with expired socket
    close(trx._udp_sockfd);
    EXPECT_EQ(trx.sendData(data, sizeof(data)), ERR_SEND_FAIL);
    
    // Test send with invalid socket
    trx._udp_sockfd = Invalid_FD;
    EXPECT_EQ(trx.sendData(data, sizeof(data)), ERR_INIT_UDP_ERROR);
}

// Test receive functionality
TEST_F(UdpTransceiverTest, ReceiveData) {
    UdpTransceiver trx(TEST_NODE_ID, TransceiverType::ASYNC, test_config, recv_handler);
    trx.init();

    // Start receive thread
    trx.start();

    // Wait for receive thread to start
    std::this_thread::sleep_for(std::chrono::milliseconds(UDP_BIND_RETRY_PERIOD * 2));
}

// Test source validation
TEST_F(UdpTransceiverTest, SourceValidation) {
    UdpTransceiver trx(TEST_NODE_ID, TransceiverType::ASYNC, test_config, recv_handler);
    trx.init();
    
    // Test valid source IP
    EXPECT_TRUE(trx.validateSource("127.0.0.1"));
    
    // Test invalid source IP
    EXPECT_FALSE(trx.validateSource("192.168.1.1"));
}

// Test bind retry mechanism
TEST_F(UdpTransceiverTest, BindRetry) {
    UdpTransceiver trx1(TEST_NODE_ID, TransceiverType::ASYNC, test_config, recv_handler);
    UdpTransceiver trx2(TEST_NODE_ID, TransceiverType::ASYNC, test_config, recv_handler);

    trx1.init();
    trx1.start();

    // Try to bind to same port (should fail and retry)
    trx2.init();
    trx2.start();

    // Wait for bind retries
    std::this_thread::sleep_for(std::chrono::milliseconds(UDP_BIND_RETRY_PERIOD * 2));
}

static int bind_stub (int __fd, __CONST_SOCKADDR_ARG __addr, socklen_t __len)
{
    return -1;
}

static int select_stub(int nfds, fd_set *readfds, fd_set *writefds, fd_set *exceptfds, struct timeval *timeout)
{
    static int32_t counter = -1;
    return counter++;
}

static ssize_t recvfrom_stub (int __fd, void *__restrict __buf, size_t __n,
			 int __flags, __SOCKADDR_ARG __addr, socklen_t *__restrict __addr_len)
{
    static int32_t counter = -1;
    struct sockaddr_in* client_addr = reinterpret_cast<struct sockaddr_in *>(__addr);
    if (counter == 0)
    {
        client_addr->sin_addr.s_addr = inet_addr("127.0.0.2");
    }
    else
    {
        client_addr->sin_addr.s_addr = inet_addr("127.0.0.1");
    }
    return counter++;
}

// Test error handling
TEST_F(UdpTransceiverTest, ErrorHandling) {
    UdpTransceiver trx(TEST_NODE_ID, TransceiverType::ASYNC, test_config, recv_handler);

    // Test bind failure
    trx.init();
    trx._udp_sockfd = -1;  // Invalid socket
    trx.recv();  // Should handle bind failure gracefully

    // Test socket creation failure
    // Note: This might be difficult to test directly
    // Test bind error
    Stub stub;
    stub.set(bind, bind_stub);
    TransRecvHandler recv_handler_mock = [this](uint8_t node_id, uint8_t* data, uint32_t size) {
            throw std::invalid_argument("Mock recv_handler throw exception");
        };
    UdpTransceiver trx1(TEST_NODE_ID, TransceiverType::ASYNC, test_config, recv_handler_mock);
    trx1.init();
    stub.reset(bind);


    // Test select error,  Test recvfrom error
    stub.set(select, select_stub);
    stub.set(recvfrom, recvfrom_stub);
    trx1.init();
    trx1.start();

    // Wait for receive thread to start
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    stub.reset(select);
    stub.reset(recvfrom);
}

// Test error handling
TEST_F(UdpTransceiverTest, ErrorHandling_1) {
    // Test socket creation failure
    // Note: This might be difficult to test directly
    // Test bind error
    EXPECT_CALL(*this, handleReceivedData(testing::_, testing::_, testing::_))
        .Times(testing::AnyNumber());

    Stub stub;
    UdpTransceiver trx1(TEST_NODE_ID, TransceiverType::ASYNC, test_config, recv_handler);
    trx1.init();

    // Test select error,  Test recvfrom error
    stub.set(select, select_stub);
    stub.set(recvfrom, recvfrom_stub);
    trx1.start();

    // Wait for receive thread to start
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    stub.reset(select);
    stub.reset(recvfrom);
}

TEST_F(UdpTransceiverTest, to_string) {
    // INC_Type tostring
    EXPECT_EQ(toString(INC_Type::INVALID), "INVALID");
    EXPECT_EQ(toString(INC_Type::UDP), "UDP");
    EXPECT_EQ(toString(INC_Type::IPC), "IPC");

    // TransceiverType tostring
    EXPECT_EQ(toString(TransceiverType::ASYNC), "ASYNC");
    EXPECT_EQ(toString(TransceiverType::SYNC), "SYNC");
    EXPECT_EQ(toString(TransceiverType::INVALID), "INVALID");
}

// Test error deconstruct
TEST_F(UdpTransceiverTest, ErrorDeconstruct) {
    UdpTransceiver trx(TEST_NODE_ID, TransceiverType::ASYNC, test_config, recv_handler);
    trx._udp_sockfd = -2;
}

}  // namespace test
}  // namespace inc
}  // namespace platform 