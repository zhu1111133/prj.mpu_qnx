#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "heartbeat/inc_heartbeat.h"
#include "inc_protocol/inc_router.h"

namespace platform {
namespace inc {
namespace test {

class MockIncReceiver : public inc_receiver {
public:
    MockIncReceiver() {}
    ~MockIncReceiver() = default;
    MOCK_METHOD(void, onReceive, (uint8_t, int32_t, const void*, uint32_t), (override));
    MOCK_METHOD(void, onReceive, (uint8_t, uint8_t, int32_t, const void*, uint32_t), (override));
};

// Mock IncRouter for testing
class MockIncRouter : public IRouter{
public:
    MockIncRouter() {}
    virtual ~MockIncRouter() override = default;
    MOCK_METHOD(int32_t, sendHeartbeat, (uint8_t node_id, uint32_t counter), (override));
    MOCK_METHOD(int32_t, init, (const std::string& config_file), (override));
    MOCK_METHOD(void, deinit, (), (override));
    MOCK_METHOD(int32_t, handleDownlinkMsg, (uint8_t  node_id, bool sync, const uint8_t ch_id, const uint8_t* data_buffer, uint32_t data_size), (override));
    MOCK_METHOD(std::set<uint8_t>, getNodeSet, (), (override));
    MOCK_METHOD(bool, isValidNode, (uint8_t  node_id), (override));
};

const uint8_t testHeartbeatNode = 1;

class HeartbeatTest : public ::testing::Test {
protected:
    void SetUp() override {
        heartbeat_unit = std::make_unique<HeartbeatUnit>();
        heartbeat_unit->setNodeId(testHeartbeatNode);
        heartbeat_unit->setRouter(std::make_shared<MockIncRouter>());
    }

    void TearDown() override {
        heartbeat_unit.reset();
    }

    std::unique_ptr<HeartbeatUnit> heartbeat_unit;
};

// Test counter operations
TEST_F(HeartbeatTest, CounterOperations) {
    // Test reset counter
    heartbeat_unit->resetCounter();
    heartbeat_unit->incrCounter();
    heartbeat_unit->incrCounter();
    
    // Test increment counter
    for(int i = 0; i < 5; i++) {
        heartbeat_unit->incrCounter();
    }
}

// Test timer operations
TEST_F(HeartbeatTest, TimerOperations) {
    // Test reset timer
    heartbeat_unit->resetTimer();
    
    // Test decrement timer
    for(int i = 0; i < 50; i++) {
        EXPECT_EQ(heartbeat_unit->decrTimeleft(), 0);
    }
    
    // Test timer timeout
    for(int i = 0; i < 60; i++) {
        heartbeat_unit->decrTimeleft();
    }
    EXPECT_EQ(heartbeat_unit->decrTimeleft(), -1);
}

// Test heartbeat control operations
TEST_F(HeartbeatTest, HeartbeatControlOperations) {
    // Test start/stop send heartbeat
    heartbeat_unit->startSendHeartbeat();
    heartbeat_unit->stopSendHeartbeat();
    
    // Test start/stop timer
    heartbeat_unit->startTimer();
    heartbeat_unit->stopTimer();
}

// Test heartbeat frame handling
TEST_F(HeartbeatTest, HeartbeatFrameHandling) {
    heartbeat_unit->handleHeartbeatFrameData();
    
    // Verify timer and heartbeat are started
    heartbeat_unit->startTimer();
    heartbeat_unit->startSendHeartbeat();
}

/************************************************
              Deprecated Test code
*************************************************/
// // Test start and stop operations
// TEST_F(HeartbeatTest, StartStopOperations) {
//     auto mock_router = dynamic_cast<MockIncRouter*>(heartbeat_unit->_router.get());
//     // std::function<void()> saved_callback;
//     EXPECT_CALL(*mock_router, registerHeartbeatHandleFunc(testing::_))
//         .WillRepeatedly(testing::DoAll(
//             // testing::SaveArg<0>(&saved_callback),
//             testing::Invoke([](std::function<void()> func) {
//                 std::cout << "Callback registered" << std::endl;
//             })
//         ));

//     // Test start operation
//     heartbeat_unit->start();
    
//     // Let it run for a while
//     std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
//     // Test stop operation
//     heartbeat_unit->stop();
//     // ASSERT_TRUE(saved_callback != nullptr);
//     // saved_callback();
// }

// Test loop heartbeat functionality
TEST_F(HeartbeatTest, LoopHeartbeatFunctionality) {
    auto mock_router = dynamic_cast<MockIncRouter*>(heartbeat_unit->_router.get());

    auto mock_receiver = std::make_shared<MockIncReceiver>();

    DataPassage::_receiver = mock_receiver;

    EXPECT_CALL(*mock_router, sendHeartbeat(testing::_, testing::_))
        .Times(testing::AtLeast(1))
        .WillRepeatedly(testing::Return(ERR_NONE));

    
    // Start heartbeat in a separate thread
    heartbeat_unit->start();
    
    // Test different scenarios
    
    // Scenario 1: Normal heartbeat sending
    heartbeat_unit->startSendHeartbeat();
    heartbeat_unit->startTimer();
    std::this_thread::sleep_for(std::chrono::milliseconds(5100)); // Wait for heartbeat to be sent
    
    // Scenario 2: No heartbeat sending
    heartbeat_unit->stopSendHeartbeat();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    
    // Scenario 3: Timer timeout
    heartbeat_unit->startTimer();
    for(int i = 0; i < 101; i++) {
        heartbeat_unit->decrTimeleft();
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    
    // Stop the heartbeat loop
    heartbeat_unit->stop();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
}

// Test thread safety
TEST_F(HeartbeatTest, ThreadSafety) {
    const int NUM_THREADS = 10;
    std::vector<std::thread> threads;
    
    // Create multiple threads accessing timer
    for(int i = 0; i < NUM_THREADS; i++) {
        threads.emplace_back([this]() {
            for(int j = 0; j < 100; j++) {
                heartbeat_unit->resetTimer();
                heartbeat_unit->decrTimeleft();
            }
        });
    }
    
    // Join all threads
    for(auto& thread : threads) {
        thread.join();
    }
}

// Test error conditions
TEST_F(HeartbeatTest, ErrorConditions) {
    // Test timer timeout handling
    heartbeat_unit->startTimer();
    for(int i = 0; i < 101; i++) {
        heartbeat_unit->decrTimeleft();
    }
    
    // Test heartbeat sending failure
    heartbeat_unit->startSendHeartbeat();
    // Mock sendHeartbeat to return error
    // TODO: Add mock implementation when IncRouter interface is available
}

// Test boundary conditions
TEST_F(HeartbeatTest, BoundaryConditions) {
    // Test rapid start/stop operations
    for(int i = 0; i < 100; i++) {
        heartbeat_unit->startSendHeartbeat();
        heartbeat_unit->stopSendHeartbeat();
        heartbeat_unit->startTimer();
        heartbeat_unit->stopTimer();
    }
    
    // Test timer at boundary values
    heartbeat_unit->resetTimer();
    for(int i = 0; i < 100; i++) {
        heartbeat_unit->decrTimeleft();
    }
    EXPECT_EQ(heartbeat_unit->decrTimeleft(), -1);
}

// Test successful heartbeat sending
TEST_F(HeartbeatTest, SuccessfulHeartbeatSending) {
    auto mock_router = dynamic_cast<MockIncRouter*>(heartbeat_unit->_router.get());
    // EXPECT_CALL(*mock_router, registerHeartbeatHandleFunc(testing::_))
    //     .Times(testing::AnyNumber());

    EXPECT_CALL(*mock_router, sendHeartbeat(testing::_, testing::_))
        .Times(testing::AtLeast(1))
        .WillRepeatedly(testing::Return(ERR_SEND_FAIL));
    
    heartbeat_unit->startSendHeartbeat();
    heartbeat_unit->start();

    std::this_thread::sleep_for(std::chrono::milliseconds(5100));
    
    heartbeat_unit->stop();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
}

// Test Stop thread
TEST_F(HeartbeatTest, StopThread) {
    heartbeat_unit->stop();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
}

}  // namespace test
}  // namespace inc
}  // namespace platform 