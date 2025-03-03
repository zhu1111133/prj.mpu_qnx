#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <google/stub.h>

#include "E2E_P04.h"
#include "frame/inc_frame.h"

namespace platform {
namespace inc {
namespace test {

class IncE2ETest : public ::testing::Test {
protected:
    void SetUp() override {
    }

    void TearDown() override {

    }
};


TEST_F(IncE2ETest, E2E_P04ProtectInit) {
    EXPECT_EQ(E2E_P04ProtectInit(nullptr), E2E_E_INPUTERR_NULL);
}

TEST_F(IncE2ETest, E2E_P04Protect) {
    E2E_P04ConfigType  config;
    config.MinDataLength = 1;
    config.MaxDataLength = 10;
    E2E_P04ProtectStateType counter;
    uint8 test_data[] = "inc_so_ut_over_size";
    EXPECT_EQ(E2E_P04Protect(nullptr, nullptr, nullptr, 0), E2E_E_INPUTERR_NULL);

    EXPECT_EQ(E2E_P04Protect(&config, &counter, test_data, sizeof(test_data)), E2E_E_INPUTERR_WRONG);

    // E2E_P04ProtectNoCRC
    EXPECT_EQ(E2E_P04ProtectNoCRC(nullptr, nullptr, nullptr, 0), E2E_E_INPUTERR_NULL);

    EXPECT_EQ(E2E_P04ProtectNoCRC(&config, &counter, test_data, sizeof(test_data)), E2E_E_INPUTERR_WRONG);
}

TEST_F(IncE2ETest, E2E_P04CheckInit) {
    EXPECT_EQ(E2E_P04CheckInit(nullptr), E2E_E_INPUTERR_NULL);
}

TEST_F(IncE2ETest, E2E_P04Check) {
    EXPECT_EQ(E2E_P04Check(nullptr, nullptr, nullptr, 0), E2E_E_INPUTERR_NULL);

    EXPECT_EQ(E2E_P04CheckNoCRC(nullptr, nullptr, nullptr, 0), E2E_E_INPUTERR_NULL);

    E2E_P04ConfigType  config;

    config.DataID = 0;
    config.Offset = 0;
    config.MinDataLength = (FRAME_LEN_E2E_HEAD_P04 + FRAME_LEN_INC_HEAD) * 8;
    config.MaxDataLength = (FRAME_LEN_E2E_HEAD_P04 + FRAME_LEN_INC_HEAD + FRAME_LEN_MAX_PAYLOAD) * 8;
    config.MaxDeltaCounter = 2;
    E2E_P04ProtectStateType protect_counter;
    E2E_P04CheckStateType  check_counter;
    uint8 test_data[FRAME_OFFSET_PAYLOAD + 1] = {0};

    EXPECT_EQ(E2E_P04Protect(&config, &protect_counter, test_data, sizeof(test_data)), E2E_E_OK);

    E2E_P04ConfigType config_error;
    config_error.Offset = 7;
    EXPECT_EQ(E2E_P04Check(&config_error, &check_counter, test_data, sizeof(test_data)), E2E_E_INPUTERR_WRONG);

    EXPECT_EQ(E2E_P04Check(&config, &check_counter, nullptr, 0), E2E_E_OK);

    test_data[E2E_P04_DATAID_OFFSET] = 2;
    EXPECT_EQ(E2E_P04Check(&config, &check_counter, test_data, sizeof(test_data)), E2E_E_OK);
}


TEST_F(IncE2ETest, E2E_P04CheckNoCRC) {
    E2E_P04CheckStateType  check_counter;
    E2E_P04ConfigType  config;
    config.DataID = 0;
    config.Offset = 0;
    config.MinDataLength = 0;
    config.MaxDataLength = (FRAME_LEN_E2E_HEAD_P04 + FRAME_LEN_INC_HEAD + FRAME_LEN_MAX_PAYLOAD) * 8;
    config.MaxDeltaCounter = 2;

    uint8 test_data[FRAME_OFFSET_PAYLOAD + 1] = {0};
    EXPECT_EQ(E2E_P04CheckNoCRC(&config, &check_counter, test_data, sizeof(test_data)), E2E_E_INPUTERR_WRONG);

    config.MinDataLength = (FRAME_LEN_E2E_HEAD_P04 + FRAME_LEN_INC_HEAD) * 8;
    EXPECT_EQ(E2E_P04CheckNoCRC(&config, &check_counter, test_data, sizeof(test_data)), E2E_E_OK);

    EXPECT_EQ(E2E_P04CheckNoCRC(&config, &check_counter, nullptr, 0), E2E_E_OK);


    E2E_P04ProtectStateType protect_counter;
    protect_counter.Counter = 3;
    check_counter.Counter = 2;
    EXPECT_EQ(E2E_P04ProtectNoCRC(&config, &protect_counter, test_data, sizeof(test_data)), E2E_E_OK);
    INC_LOGI << "counter : " << static_cast<uint16>((static_cast<uint16>(static_cast<uint16>(test_data[2]) << 8U)) | 
            (static_cast<uint16>(test_data[2 + 1U])));
    // first
    EXPECT_EQ(E2E_P04CheckNoCRC(&config, &check_counter, test_data, sizeof(test_data)), E2E_E_OK);
    // REPEATED
    EXPECT_EQ(E2E_P04CheckNoCRC(&config, &check_counter, test_data, sizeof(test_data)), E2E_E_OK);
    check_counter.Counter = 1;
    EXPECT_EQ(E2E_P04CheckNoCRC(&config, &check_counter, test_data, sizeof(test_data)), E2E_E_OK);

    check_counter.Counter = 0;
    EXPECT_EQ(E2E_P04CheckNoCRC(&config, &check_counter, test_data, sizeof(test_data)), E2E_E_OK);
}


TEST_F(IncE2ETest, E2E_Prv_P04CalcCRC32P4) {
    E2E_P04ConfigType config;
    config.Offset = 8 * 100;
    uint8 test_data[4] = {0};
    E2E_Prv_P04CalcCRC32P4(&config, test_data, sizeof(test_data));
}

}
}
}
