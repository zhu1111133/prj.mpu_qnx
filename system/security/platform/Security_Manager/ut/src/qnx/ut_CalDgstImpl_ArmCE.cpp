#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "qnx/CalDgstImpl_ArmCE.hpp"
#include <chrono>
#include <thread>

#include "mock_fstream.hpp"
#include "hb_mock.h"
using namespace testing;
class CalDgstArmCETest : public ::testing::Test {

 protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
        test_file_fd = mkstemp(temp_filename);
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
        std::remove(temp_filename);
    }

 public:
    std::unique_ptr<SecManager::CalDgstImplArmCE> cal_dgst_imp_armce =
        std::make_unique<SecManager::CalDgstImplArmCE>();
    char temp_filename[32] = "/tmp/sec_ut_XXXXXX";
    int test_file_fd;
};

TEST_F(CalDgstArmCETest, get_hash_sha256_success) {
    ftruncate(test_file_fd, FILE_BUFFER_SIZE + 1);
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_init(_))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_starts(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_update(_, _, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_final(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_free(_))
        .WillOnce(Return(0));
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(true));
    // EXPECT_CALL(*(FstreamMock::getInstance()), eof()).WillOnce(Return(true));
    EXPECT_EQ(cal_dgst_imp_armce
                  ->get_hash_arm_ce(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::SUCCESS);
}

TEST_F(CalDgstArmCETest, get_hash_sha256_fail) {
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_init(_))
        .WillOnce(Return(-1));
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(true));
    EXPECT_EQ(cal_dgst_imp_armce
                  ->get_hash_arm_ce(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::FAILURE);
}

TEST_F(CalDgstArmCETest, get_hash_sha512) {
    EXPECT_EQ(cal_dgst_imp_armce
                  ->get_hash_arm_ce(hashalgorithm::SHA_512, temp_filename)
                  .result,
              crypresult::FAILURE);
}

TEST_F(CalDgstArmCETest, get_hash_other) {
    EXPECT_EQ(cal_dgst_imp_armce
                  ->get_hash_arm_ce(hashalgorithm::RESERVED, temp_filename)
                  .result,
              crypresult::FAILURE);
}

TEST_F(CalDgstArmCETest, get_hash_sha256_file_not_exists) {
    EXPECT_EQ(cal_dgst_imp_armce
                  ->get_hash_arm_ce(hashalgorithm::SHA_256, "wrongfilename")
                  .result,
              crypresult::FAILURE);
}

TEST_F(CalDgstArmCETest, get_hash_sha256_armce_sha256_starts_fail) {
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_init(_))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_starts(_, _))
        .WillOnce(Return(-1));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_free(_))
        .WillOnce(Return(0));
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(true));
    EXPECT_EQ(cal_dgst_imp_armce
                  ->get_hash_arm_ce(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::FAILURE);
}

TEST_F(CalDgstArmCETest, get_hash_sha256_armce_sha256_update_fail) {
    ftruncate(test_file_fd, FILE_BUFFER_SIZE + 1);
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_init(_))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_starts(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_update(_, _, _))
        .WillOnce(Return(-1))
        .WillOnce(Return(0))
        .WillOnce(Return(-1));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_free(_))
        .WillOnce(Return(0))
        .WillOnce(Return(-1));  // free failed
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    // EXPECT_CALL(*(FstreamMock::getInstance()), eof()).WillOnce(Return(true));
    EXPECT_EQ(cal_dgst_imp_armce
                  ->get_hash_arm_ce(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::FAILURE);
    EXPECT_EQ(cal_dgst_imp_armce
                  ->get_hash_arm_ce(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::FAILURE);
}

TEST_F(CalDgstArmCETest, get_hash_sha256_armce_sha256_final_fail) {
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_init(_))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_starts(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_update(_, _, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_final(_, _))
        .WillOnce(Return(-1));
    EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_free(_))
        .WillOnce(Return(0));
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(true));
    // EXPECT_CALL(*(FstreamMock::getInstance()), eof()).WillOnce(Return(true));
    EXPECT_EQ(cal_dgst_imp_armce
                  ->get_hash_arm_ce(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::FAILURE);
}

TEST_F(CalDgstArmCETest, get_hash_sha256_isopen_fail) {
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(false));
    EXPECT_EQ(cal_dgst_imp_armce
                  ->get_hash_arm_ce(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::FAILURE);
}

// TEST_F(CalDgstArmCETest, get_hash_sha256_eof_fail) {
//     EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_init(_))
//         .WillOnce(Return(0));
//     EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_starts(_, _))
//         .WillOnce(Return(0));
//     EXPECT_CALL(*(HorizonMock::getInstance()), armce_sha256_free(_))
//         .WillOnce(Return(0));
//     EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
//         .WillOnce(Return(true));
//     EXPECT_CALL(*(FstreamMock::getInstance()),
//     eof()).WillOnce(Return(false)); EXPECT_EQ(cal_dgst_imp_armce
//                   ->get_hash_arm_ce(hashalgorithm::SHA_256, temp_filename)
//                   .result,
//               crypresult::FAILURE);
// }
