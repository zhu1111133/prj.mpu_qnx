#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "qnx/crypto_handle.hpp"

#include "hb_mock.h"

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

uint8_t data[32] = {0};
size_t data_len;
uint8_t sig[32] = {0};
size_t sig_len;
key_serial_t kms_key_id = 0;
unsigned char message[] = "CryptoUnitTest";
size_t message_len = 14;
unsigned char *mac = NULL;
size_t mac_len = 0;

TEST_F(CryptoUnitTest, RsaVerify_hb_akcipher_init_Fail) {
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_akcipher_init(_, _))
        .WillOnce(Return(1));
    EXPECT_EQ(SecManager::hsm_crypto_pkey_rsa_pss_verify(
                  kms_key_id, data, data_len, sig, sig_len),
              -1);
}

TEST_F(CryptoUnitTest, RsaVerify_hb_hb_akcipher_verify_Fail) {
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_akcipher_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()),
                hb_akcipher_verify(_, _, _, _, _, _))
        .WillOnce(Return(1));
    EXPECT_EQ(SecManager::hsm_crypto_pkey_rsa_pss_verify(
                  kms_key_id, data, data_len, sig, sig_len),
              -2);
}

TEST_F(CryptoUnitTest, GenerateCMAC_hb_md_init_Fail) {
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_md_init(_, _))
        .WillOnce(Return(1));
    EXPECT_EQ(SecManager::GenerateCMAC(kms_key_id, message, message_len, mac,
                                       &mac_len),
              -1);
}

TEST_F(CryptoUnitTest, GenerateCMAC_hb_md_update_Fail) {
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_md_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_md_update(_, _, _))
        .WillOnce(Return(1));
    EXPECT_EQ(SecManager::GenerateCMAC(kms_key_id, message, message_len, mac,
                                       &mac_len),
              -2);
}

TEST_F(CryptoUnitTest, GenerateCMAC_hb_md_final_Fail) {
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_md_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_md_update(_, _, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_md_final(_, _, _, _, _))
        .WillOnce(Return(1));
    EXPECT_EQ(SecManager::GenerateCMAC(kms_key_id, message, message_len, mac,
                                       &mac_len),
              -3);
}
