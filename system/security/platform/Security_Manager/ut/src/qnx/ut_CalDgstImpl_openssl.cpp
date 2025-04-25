#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "qnx/CalDgstImpl_Openssl.hpp"
#include <chrono>
#include <thread>

#include "mock_fstream.hpp"
#include "openssl/openssl_mock.h"
using namespace testing;
class CalDgstOpensslTest : public ::testing::Test {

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
    std::unique_ptr<SecManager::CalDgstImplOpenssl> cal_dgst_imp_openssl =
        std::make_unique<SecManager::CalDgstImplOpenssl>();
    char temp_filename[32] = "/tmp/sec_ut_XXXXXX";
    int test_file_fd;
};

TEST_F(CalDgstOpensslTest, get_hash_sha256_success) {
    ftruncate(test_file_fd, FILE_BUFFER_SIZE + 1);
    EVP_MD_CTX *ctx = reinterpret_cast<EVP_MD_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestInit_ex(_, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestUpdate(_, _, _))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestFinal_ex(_, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(true));
    // EXPECT_CALL(*(FstreamMock::getInstance()), eof()).WillOnce(Return(true));
    EXPECT_EQ(cal_dgst_imp_openssl
                  ->get_hash_openssl(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::SUCCESS);
}

TEST_F(CalDgstOpensslTest, get_hash_sha512_success) {
    EVP_MD_CTX *ctx = reinterpret_cast<EVP_MD_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestInit_ex(_, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestUpdate(_, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestFinal_ex(_, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(true));
    // EXPECT_CALL(*(FstreamMock::getInstance()), eof()).WillOnce(Return(true));
    EXPECT_EQ(cal_dgst_imp_openssl
                  ->get_hash_openssl(hashalgorithm::SHA_512, temp_filename)
                  .result,
              crypresult::SUCCESS);
}

TEST_F(CalDgstOpensslTest, get_hash_other) {
    EXPECT_EQ(cal_dgst_imp_openssl
                  ->get_hash_openssl(hashalgorithm::RESERVED, temp_filename)
                  .result,
              crypresult::FAILURE);
}

TEST_F(CalDgstOpensslTest, get_hash_file_not_exists) {
    EXPECT_EQ(cal_dgst_imp_openssl
                  ->get_hash_openssl(hashalgorithm::SHA_256, "wrongfilename")
                  .result,
              crypresult::FAILURE);
    EXPECT_EQ(cal_dgst_imp_openssl
                  ->get_hash_openssl(hashalgorithm::SHA_512, "wrongfilename")
                  .result,
              crypresult::FAILURE);
}

TEST_F(CalDgstOpensslTest, get_hash_sha256_isopen_fail) {
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(false));
    EXPECT_EQ(cal_dgst_imp_openssl
                  ->get_hash_openssl(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::FAILURE);
}

// TEST_F(CalDgstOpensslTest, get_hash_sha256_eof_fail) {
//     EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
//         .WillOnce(Return(true));
//     EXPECT_CALL(*(FstreamMock::getInstance()),
//     eof()).WillOnce(Return(false)); EVP_MD_CTX *ctx =
//     reinterpret_cast<EVP_MD_CTX *>(0x12345678);
//     EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
//         .WillOnce(Return(ctx));
//     EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestInit_ex(_, _, _))
//         .WillOnce(Return(1));
//     EXPECT_EQ(cal_dgst_imp_openssl
//                   ->get_hash_openssl(hashalgorithm::SHA_256, temp_filename)
//                   .result,
//               crypresult::FAILURE);
// }

TEST_F(CalDgstOpensslTest, get_hash_EVP_MD_CTX_new_fail) {
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(true));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(nullptr));
    EXPECT_EQ(cal_dgst_imp_openssl
                  ->get_hash_openssl(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::FAILURE);
}

TEST_F(CalDgstOpensslTest, get_hash_EVP_EVP_DigestInit_ex_fail) {
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(true));
    EVP_MD_CTX *ctx = reinterpret_cast<EVP_MD_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestInit_ex(_, _, _))
        .WillOnce(Return(0));
    EXPECT_EQ(cal_dgst_imp_openssl
                  ->get_hash_openssl(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::FAILURE);
}

TEST_F(CalDgstOpensslTest, get_hash_EVP_DigestUpdate_fail) {
    ftruncate(test_file_fd, FILE_BUFFER_SIZE + 1);
    EVP_MD_CTX *ctx = reinterpret_cast<EVP_MD_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(ctx))
        .WillOnce(Return(ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestInit_ex(_, _, _))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestUpdate(_, _, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(0));
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    // EXPECT_CALL(*(FstreamMock::getInstance()), eof()).WillOnce(Return(true));
    EXPECT_EQ(cal_dgst_imp_openssl
                  ->get_hash_openssl(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::FAILURE);
    EXPECT_EQ(cal_dgst_imp_openssl
                  ->get_hash_openssl(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::FAILURE);
}

TEST_F(CalDgstOpensslTest, get_hash_EVP_DigestFinal_ex_fail) {
    EXPECT_CALL(*(FstreamMock::getInstance()), is_open())
        .WillOnce(Return(true));
    // EXPECT_CALL(*(FstreamMock::getInstance()), eof()).WillOnce(Return(true));
    EVP_MD_CTX *ctx = reinterpret_cast<EVP_MD_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestInit_ex(_, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestUpdate(_, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestFinal_ex(_, _, _))
        .WillOnce(Return(0));
    EXPECT_EQ(cal_dgst_imp_openssl
                  ->get_hash_openssl(hashalgorithm::SHA_256, temp_filename)
                  .result,
              crypresult::FAILURE);
}
