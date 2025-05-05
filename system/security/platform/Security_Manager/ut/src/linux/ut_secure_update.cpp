#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "CalDgstClient.hpp"
#include "linux/CalDgstImpl_ArmCE.hpp"
#include "linux/rsa_signature_verify_handle.hpp"

#include <chrono>
#include <thread>

#include "hb_mock.h"

using namespace testing;
extern int mock_key_exist;
class SecureUpdateTest : public ::testing::Test {

 protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
        mkstemp(temp_filename);
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
        std::remove(temp_filename);
    }

 public:
    std::unique_ptr<SecManager::CalDgstClient> cal_dgst_client =
        std::make_unique<SecManager::CalDgstClient>();
    std::unique_ptr<SecManager::RsaSignatureVerifyHandle>
        rsa_signature_verify_client =
            std::make_unique<SecManager::RsaSignatureVerifyHandle>();
    char temp_filename[32] = "/tmp/sec_ut_XXXXXX";
};

TEST_F(SecureUpdateTest, GetHash) {
    EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_init(_, _, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_update(_, _, _))
        .WillRepeatedly(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_final(_, _, _))
        .WillOnce(Return(SHA256_DIGEST_SIZE))
        .WillOnce(Return(0));
    EXPECT_EQ(
        cal_dgst_client->GetHash(hashalgorithm::SHA_256, temp_filename).result,
        crypresult::SUCCESS);
    EXPECT_EQ(
        cal_dgst_client->GetHash(hashalgorithm::SHA_512, temp_filename).result,
        crypresult::FAILURE);
    EXPECT_EQ(cal_dgst_client->GetHash((hashalgorithm)3, temp_filename).result,
              crypresult::FAILURE);  // hash value not defined
    EXPECT_EQ(cal_dgst_client->GetHash(hashalgorithm::SHA_256, "wrongfilepath")
                  .result,
              crypresult::FAILURE);
    EXPECT_EQ(
        cal_dgst_client->GetHash(hashalgorithm::SHA_256, temp_filename).result,
        crypresult::FAILURE);  // kcapi_md_init failed
    EXPECT_EQ(
        cal_dgst_client->GetHash(hashalgorithm::SHA_256, temp_filename).result,
        crypresult::FAILURE);  // kcapi_md_final failed
}

TEST_F(SecureUpdateTest, GetHashUpdateFailed) {
    EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_init(_, _, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_update(_, _, _))
        .WillRepeatedly(Return(1));
    EXPECT_EQ(
        cal_dgst_client->GetHash(hashalgorithm::SHA_256, temp_filename).result,
        crypresult::FAILURE);  // kcapi_md_update
}

TEST_F(SecureUpdateTest, RsaVerifyRKGSuccess) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_store(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(-1));  // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(1));  // keyid
    EVP_PKEY_CTX *custom_ctx = reinterpret_cast<EVP_PKEY_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new(_, _))
        .WillOnce(Return(custom_ctx));
    ENGINE *custom_engine = reinterpret_cast<ENGINE *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(custom_engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EVP_PKEY *mockpkey = reinterpret_cast<EVP_PKEY *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                ENGINE_load_public_key(_, _, _, _))
        .WillOnce(Return(mockpkey));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify_init(_))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_rsa_padding(_, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_signature_md(_, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify(_, _, _, _, _))
        .WillOnce(Return(1));
    vector_uint8_t hash_str;
    vector_uint8_t sig_str;
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::SUCCESS);
}

TEST_F(SecureUpdateTest, RsaVerifyRKGSuccess_2) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_store(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(1));  // keyid

    EVP_PKEY_CTX *custom_ctx = reinterpret_cast<EVP_PKEY_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new(_, _))
        .WillOnce(Return(custom_ctx));
    ENGINE *custom_engine = reinterpret_cast<ENGINE *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(custom_engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EVP_PKEY *mockpkey = reinterpret_cast<EVP_PKEY *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                ENGINE_load_public_key(_, _, _, _))
        .WillOnce(Return(mockpkey));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify_init(_))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_rsa_padding(_, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_signature_md(_, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify(_, _, _, _, _))
        .WillOnce(Return(1));
    vector_uint8_t hash_str = {1, 2, 3, 4, 5};
    vector_uint8_t sig_str = {1, 2, 3, 4, 5};
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::SUCCESS);
}

TEST_F(SecureUpdateTest, RsaVerifyRKGSuccess_3) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_store(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(-1));  // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(1));  // keyid
    EVP_PKEY_CTX *custom_ctx = reinterpret_cast<EVP_PKEY_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new(_, _))
        .WillOnce(Return(custom_ctx));
    ENGINE *custom_engine = reinterpret_cast<ENGINE *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(custom_engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EVP_PKEY *mockpkey = reinterpret_cast<EVP_PKEY *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                ENGINE_load_public_key(_, _, _, _))
        .WillOnce(Return(mockpkey));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify_init(_))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_rsa_padding(_, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_signature_md(_, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify(_, _, _, _, _))
        .WillOnce(Return(1));
    vector_uint8_t hash_str;
    vector_uint8_t sig_str;
    mock_key_exist = 1;
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::SUCCESS);
    mock_key_exist = 0;
}

TEST_F(SecureUpdateTest, RsaVerifyRKGBoschSuccess) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_store(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(-1))
        .WillOnce(Return(100));  // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(1));  // keyid
    EVP_PKEY_CTX *custom_ctx = reinterpret_cast<EVP_PKEY_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new(_, _))
        .WillOnce(Return(custom_ctx))
        .WillOnce(Return(custom_ctx));
    ENGINE *custom_engine = reinterpret_cast<ENGINE *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(custom_engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(1))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EVP_PKEY *mockpkey = reinterpret_cast<EVP_PKEY *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                ENGINE_load_public_key(_, _, _, _))
        .WillOnce(Return(mockpkey))
        .WillOnce(Return(mockpkey));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify_init(_))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_rsa_padding(_, _))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_signature_md(_, _))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify(_, _, _, _, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1));
    vector_uint8_t hash_str;
    vector_uint8_t sig_str;
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::SUCCESS);
}

TEST_F(SecureUpdateTest, RsaVerifyRKGBoschLoadKeyIntoKMSFailed) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(1));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_store(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(-1))
        .WillOnce(Return(100));  // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(1));  // keyid
    EVP_PKEY_CTX *custom_ctx = reinterpret_cast<EVP_PKEY_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new(_, _))
        .WillOnce(Return(custom_ctx))
        .WillOnce(Return(custom_ctx));
    ENGINE *custom_engine = reinterpret_cast<ENGINE *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(custom_engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(1))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EVP_PKEY *mockpkey = reinterpret_cast<EVP_PKEY *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                ENGINE_load_public_key(_, _, _, _))
        .WillOnce(Return(mockpkey))
        .WillOnce(Return(mockpkey));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify_init(_))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_rsa_padding(_, _))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_signature_md(_, _))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify(_, _, _, _, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1));
    vector_uint8_t hash_str;
    vector_uint8_t sig_str;
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);
}

TEST_F(SecureUpdateTest, RsaVerifyRKGBoschFailed) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_store(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(-1))
        .WillOnce(Return(100));  // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(1));  // keyid
    EVP_PKEY_CTX *custom_ctx = reinterpret_cast<EVP_PKEY_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new(_, _))
        .WillOnce(Return(custom_ctx))
        .WillOnce(Return(custom_ctx));
    ENGINE *custom_engine = reinterpret_cast<ENGINE *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(custom_engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(1))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EVP_PKEY *mockpkey = reinterpret_cast<EVP_PKEY *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                ENGINE_load_public_key(_, _, _, _))
        .WillOnce(Return(mockpkey))
        .WillOnce(Return(mockpkey));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify_init(_))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_rsa_padding(_, _))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_signature_md(_, _))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify(_, _, _, _, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    vector_uint8_t hash_str;
    vector_uint8_t sig_str;
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);
}

TEST_F(SecureUpdateTest, RsaVerifyIFDSuccess) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(1));  // keyid

    EVP_PKEY_CTX *custom_ctx = reinterpret_cast<EVP_PKEY_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new(_, _))
        .WillOnce(Return(custom_ctx));
    ENGINE *custom_engine = reinterpret_cast<ENGINE *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(custom_engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EVP_PKEY *mockpkey = reinterpret_cast<EVP_PKEY *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                ENGINE_load_public_key(_, _, _, _))
        .WillOnce(Return(mockpkey));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify_init(_))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_rsa_padding(_, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_signature_md(_, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify(_, _, _, _, _))
        .WillOnce(Return(1));
    vector_uint8_t hash_str = {1, 2, 3, 4, 5};
    vector_uint8_t sig_str = {1, 2, 3, 4, 5};
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::SUCCESS);
}

TEST_F(SecureUpdateTest, RsaVerifyRKGImportPubKeyFailed) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillRepeatedly(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(-1))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_store(_, _))
        .WillOnce(Return(-1));
    vector_uint8_t hash_str = {1, 2, 3, 4, 5};
    vector_uint8_t sig_str = {1, 2, 3, 4, 5};
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);  // hb_st_key_init failed and
                                     // hb_st_key_store failed
}

TEST_F(SecureUpdateTest, RsaVerifyIFDLoadKeyIntoKMSFailed) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillRepeatedly(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(-1))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(-1));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(-1));
    vector_uint8_t hash_str = {1, 2, 3, 4, 5};
    vector_uint8_t sig_str = {1, 2, 3, 4, 5};
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);  // hb_st_key_init failed
    EXPECT_EQ(
        rsa_signature_verify_client->RsaVerify(
            rsa_public_key_list::SECURE_FLASH_PUB_KEY, rsaalrorithm::RSA_3072,
            hash_str, sig_str),
        crypresult::FAILURE);  // hb_st_key_search in LoadKeyIntoKMS failed
}

TEST_F(SecureUpdateTest, RsaVerifyIFDLoadHsmEngineFailed) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillRepeatedly(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillRepeatedly(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillRepeatedly(Return(1));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillRepeatedly(Return(1));
    ENGINE *custom_engine = reinterpret_cast<ENGINE *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(nullptr))
        .WillOnce(Return(nullptr))
        .WillOnce(Return(nullptr))
        .WillOnce(Return(custom_engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(0));
    vector_uint8_t hash_str = {1, 2, 3, 4, 5};
    vector_uint8_t sig_str = {1, 2, 3, 4, 5};
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);  // ENGINE_by_id null
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);  // ENGINE_init failed
}

TEST_F(SecureUpdateTest, RsaVerifyIFDRsaPkeyVerifyFailed) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillRepeatedly(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillRepeatedly(Return(0));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillRepeatedly(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillRepeatedly(Return(1));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillRepeatedly(Return(1));
    ENGINE *custom_engine = reinterpret_cast<ENGINE *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(nullptr))
        .WillOnce(Return(custom_engine))
        .WillOnce(Return(nullptr))
        .WillOnce(Return(custom_engine))
        .WillOnce(Return(nullptr))
        .WillOnce(Return(custom_engine))
        .WillOnce(Return(nullptr))
        .WillOnce(Return(custom_engine))
        .WillOnce(Return(nullptr))
        .WillOnce(Return(custom_engine))
        .WillOnce(Return(nullptr))
        .WillOnce(Return(custom_engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(1))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(1))
        .WillOnce(Return(1))
        .WillOnce(Return(1))
        .WillOnce(Return(1))
        .WillOnce(Return(1))
        .WillOnce(Return(1))
        .WillOnce(Return(1))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_free(_))
        .WillRepeatedly(Return(0));
    EVP_PKEY *mockpkey = reinterpret_cast<EVP_PKEY *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                ENGINE_load_public_key(_, _, _, _))
        .WillRepeatedly(Return(mockpkey));
    EVP_PKEY_CTX *custom_ctx = reinterpret_cast<EVP_PKEY_CTX *>(0x12345678);
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_CTX_new(_, _))
        .WillOnce(Return(nullptr))
        .WillOnce(Return(custom_ctx))
        .WillOnce(Return(custom_ctx))
        .WillOnce(Return(custom_ctx))
        .WillOnce(Return(custom_ctx));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify_init(_))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_rsa_padding(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()),
                EVP_PKEY_CTX_set_signature_md(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_PKEY_verify(_, _, _, _, _))
        .WillOnce(Return(0));
    vector_uint8_t hash_str = {1, 2, 3, 4, 5};
    vector_uint8_t sig_str = {1, 2, 3, 4, 5};
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);  // ENGINE_init failed
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);  // EVP_PKEY_CTX_new failed
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);  // EVP_PKEY_verify_init failed
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);  // EVP_PKEY_CTX_set_rsa_padding failed
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);  // EVP_PKEY_CTX_set_signature_md failed
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);  // EVP_PKEY_verify failed
}
