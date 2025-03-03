#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "CalDgstClient.hpp"
#include "CalDgstImpl_ArmCE.hpp"
#include "rsa_signature_verify_handle.hpp"

#include <chrono>
#include <thread>

#include "hb_mock.h"

using namespace testing;
extern int mock_key_exist;
extern int mock_result_value;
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

// TEST_F(SecureUpdateTest, GetHash) {
//     EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_init(_, _, _))
//         .WillOnce(Return(0))
//         .WillOnce(Return(1))
//         .WillOnce(Return(0));
//     EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_update(_, _, _))
//         .WillRepeatedly(Return(0));
//     EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_final(_, _, _))
//         .WillOnce(Return(SHA256_DIGEST_SIZE))
//         .WillOnce(Return(0));
//     EXPECT_EQ(
//         cal_dgst_client->GetHash(hashalgorithm::SHA_256,
//         temp_filename).result, crypresult::SUCCESS);
//     EXPECT_EQ(
//         cal_dgst_client->GetHash(hashalgorithm::SHA_512,
//         temp_filename).result, crypresult::FAILURE);
//     EXPECT_EQ(cal_dgst_client->GetHash((hashalgorithm)3,
//     temp_filename).result,
//               crypresult::FAILURE); // hash value not defined
//     EXPECT_EQ(cal_dgst_client->GetHash(hashalgorithm::SHA_256,
//     "wrongfilepath")
//                   .result,
//               crypresult::FAILURE);
//     EXPECT_EQ(
//         cal_dgst_client->GetHash(hashalgorithm::SHA_256,
//         temp_filename).result, crypresult::FAILURE); // kcapi_md_init failed
//     EXPECT_EQ(
//         cal_dgst_client->GetHash(hashalgorithm::SHA_256,
//         temp_filename).result, crypresult::FAILURE); // kcapi_md_final failed
// }

// TEST_F(SecureUpdateTest, GetHashUpdateFailed) {
//     EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_init(_, _, _))
//         .WillOnce(Return(0));
//     EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_update(_, _, _))
//         .WillRepeatedly(Return(1));
//     EXPECT_EQ(
//         cal_dgst_client->GetHash(hashalgorithm::SHA_256,
//         temp_filename).result, crypresult::FAILURE); // kcapi_md_update
// }

// TEST_F(SecureUpdateTest, RsaVerifyRKGSuccess) {
//     using Mock_FindService =
//     com::bosch::wave3::einc::proxy::Mock_FindService; Mock_FindService mock;

//     com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
//         &mock;
//     EXPECT_CALL(mock, FindService)
//         .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
//             using HandleType = ara::common::AraComProxyBase::HandleType;
//             std::vector<HandleType> handlers{HandleType(insIden)};
//             return ara::core::Result<std::vector<HandleType>>(
//                 std::vector<HandleType>());
//         });
//     EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
//         .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)));
//     EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
//         .WillOnce(Return(0))
//         .WillOnce(Return(0))
//         .WillOnce(Return(0));
//     EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_store(_, _))
//         .WillOnce(Return(0))
//         .WillOnce(Return(0));
//     EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
//         .WillOnce(Return(-1)); // keyid
//     EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
//         .WillOnce(Return(1)); // keyid
//     EXPECT_CALL(*(HorizonMock::getInstance()), hb_akcipher_init(_, _))
//         .WillOnce(Return(0));
//     EXPECT_CALL(*(HorizonMock::getInstance()),
//                 hb_akcipher_verify(_, _, _, _, _, _))
//         .WillOnce(Return(0));
//     vector_uint8_t hash_str;
//     vector_uint8_t sig_str;
//     EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
//                   rsa_public_key_list::SECURE_FLASH_PUB_KEY,
//                   rsaalrorithm::RSA_3072, hash_str, sig_str),
//               crypresult::SUCCESS);
// }

TEST_F(SecureUpdateTest, RsaVerify_GetSecureFlag_Fail) {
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
        .WillOnce(Return(-1)); // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(1)); // keyid
    mock_result_value = 10;
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_akcipher_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()),
                hb_akcipher_verify(_, _, _, _, _, _))
        .WillOnce(Return(0));
    vector_uint8_t hash_str;
    vector_uint8_t sig_str;
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::SUCCESS);
    mock_result_value = 0;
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
        .WillOnce(Return(1)); // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_akcipher_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()),
                hb_akcipher_verify(_, _, _, _, _, _))
        .WillOnce(Return(0));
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
        .WillOnce(Return(0))
        .WillOnce(Return(-1));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_store(_, _))
        .WillOnce(Return(0));

    vector_uint8_t hash_str = {1, 2, 3, 4, 5};
    vector_uint8_t sig_str = {1, 2, 3, 4, 5};
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE); // hb_st_key_init failed import bosch public
                                    // key failed
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE); // hb_st_key_init failed import oem public
                                    // key failed
}

TEST_F(SecureUpdateTest, RsaVerifyLoadKeyIntoKMS_OEM_Failed) {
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
        .WillOnce(Return(-1)); // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(-1)); // keyid
    vector_uint8_t hash_str;
    vector_uint8_t sig_str;
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);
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
        .WillOnce(Return(100)); // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(100)); // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_akcipher_init(_, _))
        .WillOnce(Return(1)) // case oem verify failed
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()),
                hb_akcipher_verify(_, _, _, _, _, _))
        .WillOnce(Return(0));
    vector_uint8_t hash_str;
    vector_uint8_t sig_str;
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::SUCCESS);
}

TEST_F(SecureUpdateTest, RsaVerifyLoadKeyIntoKMS_Bosch_Failed) {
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
        .WillOnce(Return(-1)); // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(100))
        .WillOnce(Return(-1)); // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_akcipher_init(_, _))
        .WillOnce(Return(1)); // oem verify failed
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
        .WillOnce(Return(100)); // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(100)); // keyid
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_akcipher_init(_, _))
        .WillOnce(Return(1)) // case oem verify failed
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()),
                hb_akcipher_verify(_, _, _, _, _, _))
        .WillOnce(Return(-1));
    vector_uint8_t hash_str;
    vector_uint8_t sig_str;
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);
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
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_akcipher_init(_, _))
        .WillOnce(Return(1)); // case oem verify failed
    vector_uint8_t hash_str = {1, 2, 3, 4, 5};
    vector_uint8_t sig_str = {1, 2, 3, 4, 5};
    EXPECT_EQ(rsa_signature_verify_client->RsaVerify(
                  rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                  rsaalrorithm::RSA_3072, hash_str, sig_str),
              crypresult::FAILURE);
}
