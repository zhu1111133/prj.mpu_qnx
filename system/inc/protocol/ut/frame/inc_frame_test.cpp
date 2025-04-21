#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "google/stub.h"
#include "frame/inc_frame.h"
#include "config/inc_config.h"

namespace platform {
namespace inc {
namespace test {

class IncFrameTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create a mock E2E handler
        e2e_handler = std::make_shared<E2eHandler>(1, E2E_ASYNC_DATA_ID);
    }

    void TearDown() override {
    }

    std::shared_ptr<E2eHandler> e2e_handler;
};

// Test single frame payload filling
TEST_F(IncFrameTest, SingleFrameFillPayload) {
    IncFrameV10 frame(e2e_handler);

    // Prepare test data
    std::vector<uint8_t> test_data(100, 0x55);
    
    // Test payload filling
    int32_t ret = frame.fillPayload(1, test_data.data(), test_data.size());
    EXPECT_EQ(ret, ERR_NONE);
    
    // Verify frame type
    EXPECT_EQ(frame.getIncType(), static_cast<uint8_t>(platform::inc::IncFrameTypeT::FRAME_TYPE_SINGLE_DATA));
    
    // Verify channel ID
    EXPECT_EQ(frame.getChannelId(), 1);
    
    // Verify total frame count
    EXPECT_EQ(frame.getMultiTotalNum(), 1);

    // Test oversize payload filling for FRAME_TYPE_SINGLE_DATA
    test_data.resize(FRAME_LEN_MAX_PAYLOAD + 1);
    ret = frame.fillPayload(1, test_data.data(), test_data.size(), platform::inc::IncFrameTypeT::FRAME_TYPE_SINGLE_DATA);
    EXPECT_EQ(ret, ERR_MSG_OVERSIZE);
}

// Test multi-frame payload filling
TEST_F(IncFrameTest, MultiFrameFillPayload) {
    IncFrameV10 frame(e2e_handler);
    
    // Prepare test data larger than single frame size
    std::vector<uint8_t> test_data(FRAME_LEN_MAX_PAYLOAD + 100, 0x55);
    
    // Test payload filling
    int32_t ret = frame.fillPayload(1, test_data.data(), test_data.size(), platform::inc::IncFrameTypeT::FRAME_TYPE_MULTI_DATA);
    EXPECT_EQ(ret, ERR_NONE);
    
    // Verify frame type
    EXPECT_EQ(frame.getIncType(),  static_cast<uint8_t>(platform::inc::IncFrameTypeT::FRAME_TYPE_MULTI_DATA));
    
    // Verify total frame count should be 2
    EXPECT_EQ(frame.getMultiTotalNum(), 2);

    // Verify sub frame count should be 1
    EXPECT_EQ(frame.getMultiSubNum(0), 0);
    EXPECT_EQ(frame.getMultiSubNum(1), 1);

    // Verify PayloadByte[0] should be 0x55
    EXPECT_EQ(frame.getPayloadByte(0), 0x55);

    // Test oversize payload filling for FRAME_TYPE_MULTI_DATA
    test_data.resize(FRAME_LEN_MULTI_MAX_PAYLOAD_V10 + 1);
    ret = frame.fillPayload(1, test_data.data(), test_data.size(), platform::inc::IncFrameTypeT::FRAME_TYPE_MULTI_DATA);
    EXPECT_EQ(ret, ERR_MSG_OVERSIZE);
}

static Std_ReturnType E2E_P04Protect_Stub(const E2E_P04ConfigType *ConfigPtr, E2E_P04ProtectStateType *StatePtr,
                                     uint8 *DataPtr, uint16 Length)
{
    return E2E_E_INPUTERR_WRONG;
}

// Test Frame generateE2EField error, multi-frame payload filling
TEST_F(IncFrameTest, MultiFrameFillPayloadGenE2Eerr) {
    Stub stub;
    stub.set(E2E_P04Protect, E2E_P04Protect_Stub);
    IncFrameV10 frame(e2e_handler);

    // Prepare test data larger than single frame size
    std::vector<uint8_t> test_data(FRAME_LEN_MAX_PAYLOAD + 100, 0x55);

    // Test payload filling
    int32_t ret = frame.fillPayload(1, test_data.data(), test_data.size(), platform::inc::IncFrameTypeT::FRAME_TYPE_MULTI_DATA);
    EXPECT_EQ(ret, E2E_E_INPUTERR_WRONG);
    stub.reset(E2E_P04Protect);
}

// Test handshake frame
TEST_F(IncFrameTest, HandshakeFrame) {
    IncFrameV10 frame(e2e_handler);
    
    // Test handshake frame filling
    int32_t ret = frame.fillPayload(CHAN_ID_INC_INTERNAL, 
                                   FRAME_V10_HANDSHAKE_PAYLOAD,
                                   FRAME_V10_HANDSHAKE_PAYLOAD_SIZE, 
                                   platform::inc::IncFrameTypeT::FRAME_TYPE_HANDSHAKE);
    EXPECT_EQ(ret, ERR_NONE);
    
    // Verify frame type
    EXPECT_EQ(frame.getIncType(), static_cast<uint8_t>(platform::inc::IncFrameTypeT::FRAME_TYPE_HANDSHAKE));
    
    // Verify channel ID
    EXPECT_EQ(frame.getChannelId(), CHAN_ID_INC_INTERNAL);
}

// Test heartbeat frame
TEST_F(IncFrameTest, HeartbeatFrame) {
    IncFrameV10 frame(e2e_handler);
    
    std::vector<uint8_t> heartbeat_data(4, 0);
    
    // Test heartbeat frame filling
    int32_t ret = frame.fillPayload(1, heartbeat_data.data(), 
                                   heartbeat_data.size(), 
                                   platform::inc::IncFrameTypeT::FRAME_TYPE_HEART_BEAT);
    EXPECT_EQ(ret, ERR_NONE);
    
    // Verify frame type
    EXPECT_EQ(frame.getIncType(), static_cast<uint8_t>(platform::inc::IncFrameTypeT::FRAME_TYPE_HEART_BEAT));
}

// Test ACK frame
TEST_F(IncFrameTest, AckFrame) {
    IncFrameV10 frame(e2e_handler);

    std::vector<uint8_t> ack_data(4, 0);

    // Test ack frame filling
    int32_t ret = frame.fillPayload(1, ack_data.data(),
                                   ack_data.size(),
                                   platform::inc::IncFrameTypeT::FRAME_TYPE_ACK);
    EXPECT_EQ(ret, ERR_NONE);

    // Verify frame type
    EXPECT_EQ(frame.getIncType(), static_cast<uint8_t>(platform::inc::IncFrameTypeT::FRAME_TYPE_ACK));
}

// Test loopback frame
TEST_F(IncFrameTest, LoopbackFrame) {
    IncFrameV10 frame(e2e_handler);
    
    std::vector<uint8_t> loopback_data(4, 0);
    
    // Test heartbeat frame filling
    int32_t ret = frame.fillPayload(1, loopback_data.data(),
                                   loopback_data.size(),
                                   platform::inc::IncFrameTypeT::FRAME_TYPE_LOOPBACK);
    EXPECT_EQ(ret, ERR_INVALID_PARAM);
}

// Test fillPayload (const uint8_t *msg_data, uint32_t msg_size)
TEST_F(IncFrameTest, fillPayload) {
    IncFrameV10 frame(e2e_handler);
    
    std::vector<uint8_t> paylaod(FRAME_LEN_MAX_PAYLOAD, 0);
    int32_t ret = frame.fillPayload(paylaod.data(),paylaod.size());
    EXPECT_EQ(ret, ERR_NONE);

    // Test fill Payload OVERFLOW
    paylaod.resize(FRAME_LEN_MAX_PAYLOAD + 1);
    ret = frame.fillPayload(paylaod.data(),paylaod.size());
    EXPECT_EQ(ret, ERR_MSG_OVERSIZE);
}

// IncFrameV10 construct
TEST_F(IncFrameTest, IncFrameV10Construct) {
    std::vector<uint8_t> payload(FRAME_LEN_MAX_PAYLOAD, 0);
    GetE2EFunc testFunc = [&](uint8_t chanid){
        std::cout << "Mock GetE2EFunc channel id : " << static_cast<int32_t>(chanid);
        return this->e2e_handler;
        };
    IncFrameV10 frame(payload.data(),payload.size(), testFunc);
    EXPECT_EQ(frame._E2E_Handler , e2e_handler);
}

// Test E2E verification
TEST_F(IncFrameTest, E2ECheck) {
    IncFrameV10 frame(e2e_handler);
    
    // Prepare test data
    std::vector<uint8_t> test_data(100, 0x55);
    
    // Fill payload
    int32_t ret = frame.fillPayload(1, test_data.data(), test_data.size());
    EXPECT_EQ(ret, ERR_NONE);
    
    // Test E2E verification
    ret = frame.checkE2eHead();
    EXPECT_EQ(ret, ERR_NONE);

    // Test _E2E_Handler is nullptr
    frame._E2E_Handler = nullptr;
    ret = frame.checkE2eHead();
    EXPECT_EQ(ret, ERR_INVALID_HANDLE);
}

// Test multi-frame merging
TEST_F(IncFrameTest, MultiFrameMerge) {
    std::shared_ptr<IncFrameBase> frame1 = std::make_shared<IncFrameV10>(e2e_handler);
    std::shared_ptr<IncFrameBase> frame2 = std::make_shared<IncFrameV10>(e2e_handler);

    // Prepare test data
    std::vector<uint8_t> test_data(FRAME_LEN_MAX_PAYLOAD + 100, 0x55);
    
    // Fill first frame
    int32_t ret = frame1->fillPayload(1, test_data.data(), test_data.size(), platform::inc::IncFrameTypeT::FRAME_TYPE_MULTI_DATA);
    EXPECT_EQ(ret, ERR_NONE);
    
    // Fill second frame
    ret = frame2->fillPayload(1, test_data.data(), test_data.size(), platform::inc::IncFrameTypeT::FRAME_TYPE_MULTI_DATA);
    EXPECT_EQ(ret, ERR_NONE);
    
    // Test frame checking
    ret = frame1->checkSameFrame(frame2);
    EXPECT_EQ(ret, DIFF_FRAME);


    // Test same frame
    GetE2EFunc testFunc = [&](uint8_t chanid){
        std::cout << "Mock GetE2EFunc channel id : " << static_cast<int32_t>(chanid);
        return this->e2e_handler;
        };
    std::shared_ptr<IncFrameBase> sameFrame_0_sub =
        std::make_shared<IncFrameV10>(frame1->_frame_data[0].data(), frame1->_frame_data[0].size(), testFunc);
    std::shared_ptr<IncFrameBase> sameFrame_1_sub =
        std::make_shared<IncFrameV10>(frame1->_frame_data[1].data(), frame1->_frame_data[1].size(), testFunc);

    ret = sameFrame_0_sub->checkSameFrame(sameFrame_1_sub);
    EXPECT_EQ(ret, SAME_FRAME);

    // Test REPEAT_FRAME
    std::shared_ptr<IncFrameBase> repeatFrame =
        std::make_shared<IncFrameV10>(frame1->_frame_data[0].data(), frame1->_frame_data[0].size(), testFunc);

    ret = sameFrame_0_sub->checkSameFrame(repeatFrame);
    EXPECT_EQ(ret, REPEAT_FRAME);

}

// Test frame data completeness check
TEST_F(IncFrameTest, FrameDataComplete) {
    IncFrameV10 frame(e2e_handler);
    
    // Prepare test data
    std::vector<uint8_t> test_data(100, 0x55);
    
    // Fill single frame data
    int32_t ret = frame.fillPayload(1, test_data.data(), test_data.size());
    EXPECT_EQ(ret, ERR_NONE);
    
    // Verify data completeness
    EXPECT_TRUE(frame.isFrameDataComplete());
}

// Test multi-frame complete scenario
TEST_F(IncFrameTest, MultiFrameComplete) {
    std::shared_ptr<IncFrameBase> frame1 = std::make_shared<IncFrameV10>(e2e_handler);
    // Create large test data that requires multiple frames
    std::vector<uint8_t> test_data(FRAME_LEN_MAX_PAYLOAD * 2, 0x55);

    int32_t ret = frame1->fillPayload(1, test_data.data(), test_data.size());
    EXPECT_EQ(ret, ERR_NONE);

    EXPECT_EQ(FRAME_LEN_MAX_PAYLOAD * 2, frame1->getPayloadSize());

    // verify payload Data

    uint8_t* payload = frame1->getPayloadData();
    for(size_t i = 0; i < test_data.size(); i++) {
        EXPECT_EQ(payload[i], test_data[i]);
    }

    // Fill first frame
    GetE2EFunc testFunc = [&](uint8_t chanid){
        std::cout << "Mock GetE2EFunc channel id : " << static_cast<int32_t>(chanid);
        return this->e2e_handler;
    };
    std::shared_ptr<IncFrameBase> subframe_0 =
        std::make_shared<IncFrameV10>(frame1->_frame_data[0].data(), frame1->_frame_data[0].size(), testFunc);

    // Fill second frame
    std::shared_ptr<IncFrameBase> subframe_1 =
        std::make_shared<IncFrameV10>(frame1->_frame_data[1].data(), frame1->_frame_data[1].size(), testFunc);

    // Merge frames
    subframe_0->mergeFrameData(subframe_1);

    // Verify complete data
    EXPECT_TRUE(subframe_0->isFrameDataComplete());

    // Test Frame Complete
    subframe_0->mergeFrameData(subframe_1);
    EXPECT_FALSE(subframe_0->isFrameDataComplete());
}

// Test boundary conditions
TEST_F(IncFrameTest, BoundaryConditions) {
    IncFrameV10 frame(e2e_handler);
    
    // Test empty payload
    std::vector<uint8_t> empty_data;
    int32_t ret = frame.fillPayload(1, empty_data.data(), empty_data.size());
    frame.printFrameData();
    EXPECT_EQ(ret, ERR_NONE);
    
    // Test maximum size payload
    std::vector<uint8_t> max_data(FRAME_LEN_MAX_PAYLOAD, 0x55);
    ret = frame.fillPayload(1, max_data.data(), max_data.size());
    EXPECT_EQ(ret, ERR_NONE);
    
    // Test oversized payload
    std::vector<uint8_t> oversize_data(FRAME_LEN_MULTI_MAX_PAYLOAD_V10 + 1, 0x55);
    ret = frame.fillPayload(1, oversize_data.data(), oversize_data.size());
    EXPECT_EQ(ret, ERR_MSG_OVERSIZE);
}

// Test e2eCheckErrToIntl
TEST_F(IncFrameTest, e2eCheckErrToIntl) {
    // Check E2E_P04STATUS_OK
    int32_t ret = e2e_handler->e2eCheckErrToIntl(E2E_PROFILE_P04, static_cast<uint8_t>(platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_OK));
    EXPECT_EQ(ret, ERR_NONE);

    // Check E2E_P04STATUS_ERROR
    ret = e2e_handler->e2eCheckErrToIntl(E2E_PROFILE_P04, static_cast<uint8_t>(platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_ERROR));
    EXPECT_EQ(ret, ERR_E2E_CHECK_CRC);

    // Check E2E_P04STATUS_REPEATED
    ret = e2e_handler->e2eCheckErrToIntl(E2E_PROFILE_P04, static_cast<uint8_t>(platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_REPEATED));
    EXPECT_EQ(ret, ERR_E2E_CHECK_COUNTER);

    // Check E2E_P04STATUS_OKSOMELOST
    ret = e2e_handler->e2eCheckErrToIntl(E2E_PROFILE_P04, static_cast<uint8_t>(platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_OKSOMELOST));
    EXPECT_EQ(ret, ERR_E2E_CHECK_COUNTER);

    // Check E2E_P04STATUS_OKSOMELOST
    ret = e2e_handler->e2eCheckErrToIntl(E2E_PROFILE_P04, static_cast<uint8_t>(platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_WRONGSEQUENCE));
    EXPECT_EQ(ret, ERR_E2E_CHECK_COUNTER);

    // Check E2E_P04STATUS_NONEWDATA
    ret = e2e_handler->e2eCheckErrToIntl(E2E_PROFILE_P04, static_cast<uint8_t>(platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_NONEWDATA));
    EXPECT_EQ(ret, ERR_E2E_CHECK);

    // Check E2E_PROFILE_P07
    ret = e2e_handler->e2eCheckErrToIntl(E2E_PROFILE_P07, static_cast<uint8_t>(platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_OK));
    EXPECT_EQ(ret, ERR_NONE);
}


// Test generateE2EField
TEST_F(IncFrameTest, generateE2EField)
{
    uint8_t test_buffer[100] = {0};
    // Check E2E_PROFILE_P07
    int32_t ret = e2e_handler->generateE2EField(test_buffer, 100, E2E_PROFILE_P07);
    EXPECT_EQ(ret, ERR_INVALID_PARAM);

    // Check crc = false
    e2e_handler->_crc = false;
    ret = e2e_handler->generateE2EField(test_buffer, 100, E2E_PROFILE_P04);
    EXPECT_EQ(ret, ERR_NONE);
}


static Std_ReturnType E2E_P04Check_Stub(const E2E_P04ConfigType *ConfigPtr, E2E_P04CheckStateType *StatePtr,
                                   const uint8 *DataPtr, uint16 Length)
{
    StatePtr->Status = platform::inc::E2E_P04CheckStatusType::E2E_P04STATUS_REPEATED;
    return E2E_E_INTERR;
}

// Test resolveE2EField
TEST_F(IncFrameTest, resolveE2EField)
{
    uint8_t test_buffer[100] = {0};
    e2e_handler->_crc = false;

    // Check E2E_PROFILE_P04
    int32_t ret = e2e_handler->generateE2EField(test_buffer, 100, E2E_PROFILE_P04);
    ret = e2e_handler->resolveE2EField(test_buffer, 100, E2E_PROFILE_P04);
    EXPECT_EQ(ret, ERR_NONE);


    // Check E2E_PROFILE_P07
    ret = e2e_handler->generateE2EField(test_buffer, 100, E2E_PROFILE_P07); 
    ret = e2e_handler->resolveE2EField(test_buffer, 100, E2E_PROFILE_P07);
    EXPECT_EQ(ret, ERR_INVALID_PARAM);

    // Check first uplink frame
    Stub stub;
    e2e_handler->_crc = false;
    e2e_handler->_first_uplink_frame = true;
    stub.set(E2E_P04Check, E2E_P04Check_Stub);
    ret = e2e_handler->resolveE2EField(test_buffer, 100, E2E_PROFILE_P04);
    EXPECT_EQ(ret, ERR_NONE);

    // Check second uplink error frame
    e2e_handler->_first_uplink_frame = false;
    ret = e2e_handler->resolveE2EField(test_buffer, 100, E2E_PROFILE_P04);
    EXPECT_EQ(ret, ERR_E2E_CHECK_COUNTER);
    stub.reset(E2E_P04Check);
}

// Test printFrameData method
TEST_F(IncFrameTest, PrintFrameData) {
    IncFrameV10 frame(e2e_handler);

    // Prepare test data
    std::vector<uint8_t> test_data(10, 0x55);
    frame.fillPayload(1, test_data.data(), test_data.size());

    // Call the printFrameData method
    frame.printFrameData();

    // getE2eCounter
    EXPECT_EQ(0, frame.getE2eCounter());

    IncFrameV10 frame1(e2e_handler);
    frame1.fillPayload(1, test_data.data(), test_data.size());
    frame1.printFrameData();
    EXPECT_EQ(1, frame1.getE2eCounter());
}

// Test checkFrameData method
TEST_F(IncFrameTest, checkFrameData) {
    IncFrameV10 frame(e2e_handler);

    // Prepare test data
    std::vector<uint8_t> test_data(10, 0x55);
    frame.fillPayload(1, test_data.data(), test_data.size());
    EXPECT_EQ(true, frame.checkFrameData());

    // manufacture failure
    frame._frame_data[0].resize(frame._frame_data[0].size()+2);
    // Call the checkFrameData method
    EXPECT_EQ(false, frame.checkFrameData());
}


}  // namespace test
}  // namespace inc
}  // namespace platform