#include <gtest/gtest.h>
#include "inc_protocol/inc_receiver.h"
#include "config/inc_config.h"

namespace platform {
namespace inc {
namespace test {

class IncReceiverTest : public ::testing::Test {
protected:
    void SetUp() override {
        receiver = std::make_unique<inc_receiver>();
    }

    std::unique_ptr<inc_receiver> receiver;
};

TEST_F(IncReceiverTest, OnReceiveTest) {
    uint8_t node_id = TARGET_NODE_MASTER_MCU;
    uint8_t ch_id = 1;
    int32_t data_status = 0;
    uint8_t data[] = {0x01, 0x02, 0x03};
    uint32_t data_size = sizeof(data);
    
    // Test default implementation
    receiver->onReceive(ch_id, data_status, data, data_size);

    receiver->onReceive(node_id, ch_id, data_status, data, data_size);
}

}  // namespace test
}  // namespace inc
}  // namespace platform 