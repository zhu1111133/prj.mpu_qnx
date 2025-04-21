#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "linux/crypto_handle.hpp"

#include "openssl/openssl_mock.h"

using namespace testing;

class CryptoUnitTest : public ::testing::Test {

 protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {

        std::cout << "TearDown runs after each case." << std::endl;
    }
};

ENGINE *sec_engine = NULL;
EVP_MD_CTX mdctx;
EVP_PKEY pkey;
EVP_PKEY_CTX pkey_ctx;

TEST_F(CryptoUnitTest, DynamicLoadHSMEnginewithNULLEngine) {
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillRepeatedly(Return(nullptr));

    EXPECT_EQ(SecManager::DynamicLoadHSMEngine(&sec_engine), -1);
}

TEST_F(CryptoUnitTest, EngineInitFail) {
    ENGINE engine;
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(nullptr))
        .WillOnce(Return(&engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(0));

    EXPECT_EQ(SecManager::DynamicLoadHSMEngine(&sec_engine), -1);
}

TEST_F(CryptoUnitTest, EVP_PKEY_CTX_new_idFail) {
    key_serial_t kms_key_id = 0;
    unsigned char message[] = "CryptoUnitTest";
    size_t message_len = 14;
    unsigned char *mac = NULL;
    size_t mac_len = 0;
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(&mdctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new_id(_, _))
        .WillOnce(Return(nullptr));

    EXPECT_EQ(SecManager::GenerateCMAC(sec_engine, kms_key_id, message,
                                       message_len, mac, &mac_len),
              -1);
}

TEST_F(CryptoUnitTest, EVP_PKEY_keygen_initFail) {
    key_serial_t kms_key_id = 0;
    unsigned char message[] = "CryptoUnitTest";
    size_t message_len = 14;
    unsigned char *mac = NULL;
    size_t mac_len = 0;
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(&mdctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new_id(_, _))
        .WillOnce(Return(&pkey_ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen_init(_))
        .WillOnce(Return(0));

    EXPECT_EQ(SecManager::GenerateCMAC(sec_engine, kms_key_id, message,
                                       message_len, mac, &mac_len),
              -1);
}

TEST_F(CryptoUnitTest, EVP_PKEY_CTX_ctrlFail) {
    key_serial_t kms_key_id = 0;
    unsigned char message[] = "CryptoUnitTest";
    size_t message_len = 14;
    unsigned char *mac = NULL;
    size_t mac_len = 0;
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(&mdctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new_id(_, _))
        .WillOnce(Return(&pkey_ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen_init(_))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_ctrl(_, _, _, _, _, _))
        .WillOnce(Return(0));

    EXPECT_EQ(SecManager::GenerateCMAC(sec_engine, kms_key_id, message,
                                       message_len, mac, &mac_len),
              -1);
}

TEST_F(CryptoUnitTest, EVP_PKEY_CTX_ctrlFailTwice) {
    key_serial_t kms_key_id = 0;
    unsigned char message[] = "CryptoUnitTest";
    size_t message_len = 14;
    unsigned char *mac = NULL;
    size_t mac_len = 0;
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(&mdctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new_id(_, _))
        .WillOnce(Return(&pkey_ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen_init(_))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_ctrl(_, _, _, _, _, _))
        .WillOnce(Return(1))
        .WillOnce(Return(0));

    EXPECT_EQ(SecManager::GenerateCMAC(sec_engine, kms_key_id, message,
                                       message_len, mac, &mac_len),
              -1);
}

TEST_F(CryptoUnitTest, EVP_PKEY_keygenFail) {
    key_serial_t kms_key_id = 0;
    unsigned char message[] = "CryptoUnitTest";
    size_t message_len = 14;
    unsigned char *mac = NULL;
    size_t mac_len = 0;
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(&mdctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new_id(_, _))
        .WillOnce(Return(&pkey_ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen_init(_))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_ctrl(_, _, _, _, _, _))
        .WillRepeatedly(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen(_, _))
        .WillOnce(Return(0));

    EXPECT_EQ(SecManager::GenerateCMAC(sec_engine, kms_key_id, message,
                                       message_len, mac, &mac_len),
              -1);
}

TEST_F(CryptoUnitTest, EVP_DigestSignInitFail) {
    key_serial_t kms_key_id = 0;
    unsigned char message[] = "CryptoUnitTest";
    size_t message_len = 14;
    unsigned char *mac = NULL;
    size_t mac_len = 0;
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(&mdctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new_id(_, _))
        .WillOnce(Return(&pkey_ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen_init(_))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_ctrl(_, _, _, _, _, _))
        .WillRepeatedly(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen(_, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_DigestSignInit(_, _, _, _, _))
        .WillOnce(Return(0));

    EXPECT_EQ(SecManager::GenerateCMAC(sec_engine, kms_key_id, message,
                                       message_len, mac, &mac_len),
              -1);
}

TEST_F(CryptoUnitTest, EVP_DigestSignUpdate) {
    key_serial_t kms_key_id = 0;
    unsigned char message[] = "CryptoUnitTest";
    size_t message_len = 14;
    unsigned char *mac = NULL;
    size_t mac_len = 0;
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(&mdctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new_id(_, _))
        .WillOnce(Return(&pkey_ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen_init(_))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_ctrl(_, _, _, _, _, _))
        .WillRepeatedly(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen(_, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_DigestSignInit(_, _, _, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestSignUpdate(_, _, _))
        .WillOnce(Return(0));

    EXPECT_EQ(SecManager::GenerateCMAC(sec_engine, kms_key_id, message,
                                       message_len, mac, &mac_len),
              -1);
}

TEST_F(CryptoUnitTest, EVP_DigestSignFinal) {
    key_serial_t kms_key_id = 0;
    unsigned char message[] = "CryptoUnitTest";
    size_t message_len = 14;
    unsigned char *mac = NULL;
    size_t mac_len = 0;
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(&mdctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new_id(_, _))
        .WillOnce(Return(&pkey_ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen_init(_))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_ctrl(_, _, _, _, _, _))
        .WillRepeatedly(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen(_, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_DigestSignInit(_, _, _, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestSignUpdate(_, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_DigestSignFinal(_, _, _))
        .WillOnce(Return(0));

    EXPECT_EQ(SecManager::GenerateCMAC(sec_engine, kms_key_id, message,
                                       message_len, mac, &mac_len),
              -1);
}

TEST_F(CryptoUnitTest, EVP_PKEY_keygenWithRealKey) {
    key_serial_t kms_key_id = 0;
    unsigned char message[] = "CryptoUnitTest";
    size_t message_len = 14;
    unsigned char *mac = NULL;
    size_t mac_len = 0;
    EVP_PKEY pkey;
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(&mdctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new_id(_, _))
        .WillOnce(Return(&pkey_ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen_init(_))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_ctrl(_, _, _, _, _, _))
        .WillRepeatedly(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_keygen(_, _))
        .WillOnce(DoAll(SetArgPointee<1>(&pkey), Return(0)));

    EXPECT_EQ(SecManager::GenerateCMAC(sec_engine, kms_key_id, message,
                                       message_len, mac, &mac_len),
              -1);
}