#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "persist_handle.hpp"

#include <chrono>
#include <thread>

#include "hb_mock.h"

using namespace testing;
extern int mock_psis_flag;
extern int mock_result_value;


class PersistHandleUnitTest : public ::testing::Test {

 protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {

        std::cout << "TearDown runs after each case." << std::endl;
    }

 public:
    std::unique_ptr<SecManager::PersistHandle> persist_handle =
        std::make_unique<SecManager::PersistHandle>();
};

TEST_F(PersistHandleUnitTest, SetSecureFlagFailure) {
    mock_result_value = 10;
    bool ret = persist_handle->SetSecureFlag(1);
    EXPECT_EQ(ret, false);
    mock_result_value = 0;
}

TEST_F(PersistHandleUnitTest, SetSecureFlagSuccess) {
    bool ret = persist_handle->SetSecureFlag(1);
    EXPECT_EQ(ret, true);
}

TEST_F(PersistHandleUnitTest, WriteToDBNullFileHandle) {
    string key = "rpmb";
    uint8_t value = 12;
    mock_result_value = 10;
    bool ret = persist_handle->WriteToDB(key, value);
    mock_result_value = 0;
    EXPECT_EQ(ret, false);
}

TEST_F(PersistHandleUnitTest, WriteToDBNullStorageHandle) {
    string key = "rpmb";
    uint8_t value = 12;
    mock_key_exist = 1;
    bool ret = persist_handle->WriteToDB(key, value);

    EXPECT_EQ(ret, false);
    mock_key_exist = 0;
}

TEST_F(PersistHandleUnitTest, WriteToDBSetValueFailure) {
    string key = "rpmb";
    uint8_t value = 12;

    mock_value_error = 1;
    bool ret = persist_handle->WriteToDB(key, value);

    EXPECT_EQ(ret, false);
    mock_value_error = 0;
}

TEST_F(PersistHandleUnitTest, WriteToDBSyncToStorageFailure) {
    string key = "rpmb";
    uint8_t value = 12;

    mock_value_error = 2;
    bool ret = persist_handle->WriteToDB(key, value);

    EXPECT_EQ(ret, false);
    mock_value_error = 0;
}

TEST_F(PersistHandleUnitTest, WriteToDBSuccess) {
    string key = "rpmb";
    uint8_t value = 12;

    bool ret = persist_handle->WriteToDB(key, value);

    EXPECT_EQ(ret, true);
}

TEST_F(PersistHandleUnitTest, ReadFromDBNullFileHandle) {
    string key = "rpmb";
    uint8_t value = 12;
    mock_result_value = 10;
    bool ret = persist_handle->ReadFromDB(key, value);
    mock_result_value = 0;
    EXPECT_EQ(ret, false);
}

TEST_F(PersistHandleUnitTest, ReadFromDBNullStorageHandle) {
    string key = "rpmb";
    uint8_t value = 12;
    mock_key_exist = 1;
    bool ret = persist_handle->ReadFromDB(key, value);

    EXPECT_EQ(ret, false);
    mock_key_exist = 0;
}

TEST_F(PersistHandleUnitTest, ReadFromDBGetValueFailure) {
    string key = "rpmb";
    uint8_t value = 12;

    mock_result_value = 2;
    bool ret = persist_handle->ReadFromDB(key, value);

    EXPECT_EQ(ret, false);
    mock_result_value = 0;
}
