#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "SecManagerService.hpp"
#include "hb_mock.h"

#include <chrono>
#include <thread>
#include "unistd.h"

using namespace testing;
static ara::com::InstanceIdentifier test_id;
class SecManagerUnitTest : public ::testing::Test {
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
    std::unique_ptr<rb::vrte::ComSecManagerService> sec_manager_service =
        std::make_unique<rb::vrte::ComSecManagerService>(test_id);
    char temp_filename[64] = "/tmp/sec_ut_XXXXXX";
};

TEST_F(SecManagerUnitTest, SecManagerInit) { sec_manager_service->Init(); }

TEST_F(SecManagerUnitTest, SecManagerRun) { sec_manager_service->Run(); }

TEST_F(SecManagerUnitTest, SecManagerShutdown) {
    sec_manager_service->Shutdown();
}

TEST_F(SecManagerUnitTest, SecManagerGetLifecycle) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::move(handlers));
        });

    EXPECT_CALL(*(com::bosch::wave3::einc::proxy::MockEincInterfaceProxy::
                      getInstance()),
                MethodSendIncDataAsync)
        .WillOnce(
            [](uint8_t parm_a, string parm_b, uint8_t parm_c,
               vector_uint8_t parm_d) { return ara::core::Future<void>(); });

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_ATE), Return(0)));
    sec_manager_service->GetLifecycle();
}

TEST_F(SecManagerUnitTest, SecManagerGetLifecycleFaiure) {
    std::vector<uint8_t> req;
    sec_manager_service->SetLifecycle(req);
}

TEST_F(SecManagerUnitTest, SecManagerGetLifecycleSuccess) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::move(handlers));
        });

    EXPECT_CALL(*(com::bosch::wave3::einc::proxy::MockEincInterfaceProxy::
                      getInstance()),
                MethodSendIncDataAsync)
        .WillRepeatedly(
            [](uint8_t parm_a, string parm_b, uint8_t parm_c,
               vector_uint8_t parm_d) { return ara::core::Future<void>(); });

    std::vector<uint8_t> req{
        0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()),
                hb_lifecycle_auth_write(_, _, _, _, _, _, _))
        .WillOnce(Return(0));
    sec_manager_service->SetLifecycle(req);
}

TEST_F(SecManagerUnitTest, GetALLKeyInjectResult) {
    vector_uint8_t key_list{0x02};
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0));
    sec_manager_service->GetALLKeyInjectResult(key_list);
}

TEST_F(SecManagerUnitTest, SecManagerOEMGetSeedSuccess) {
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
        .WillRepeatedly(Return(0));

    std::vector<uint8_t> sample_vec = {1, 2, 3, 4, 5, 6, 7, 8};
    std::vector<uint8_t> ret;
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_get_hwrng(_, _))
        .WillOnce([&](void *buf, size_t len) {
            memcpy(buf, sample_vec.data(), len);
            return 0;
        });

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(-1));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(-1));

    std::thread request_thread([&]() { sec_manager_service->GetSeed(8); });
    request_thread.join();

    secaccverifyrequest req{1, {1, 2, 3, 4, 5, 6, 7, 8}};

    std::thread verify_thread(
        [&]() { sec_manager_service->SecAccVerify(req); });

    verify_thread.join();
}

TEST_F(SecManagerUnitTest, SecManagerOEMGetSeedFailure) {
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

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillRepeatedly(Return(0));

    std::vector<uint8_t> sample_vec = {1, 2, 3, 4, 5, 6, 7, 8};
    std::vector<uint8_t> ret;
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_get_hwrng(_, _))
        .WillOnce([&](void *buf, size_t len) {
            memcpy(buf, sample_vec.data(), 8);
            return -1;
        });

    std::thread request_thread([&]() { sec_manager_service->GetSeed(8); });
    request_thread.join();
}

TEST_F(SecManagerUnitTest, SecManagerGetRBChallenge) {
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

    sec_manager_service->GetRBChallenge();
}

TEST_F(SecManagerUnitTest, SecManagerVerifyRBResponse) {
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

    std::vector<uint8_t> sample_vec = {1, 2, 3, 4, 5, 6, 7, 8};

    sec_manager_service->VerifyRBResponse(sample_vec);
}

TEST_F(SecManagerUnitTest, InjectKeyRPMB) {
    vector_uint8_t payload{0x01, 0x03, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_store(_, _))
        .WillOnce(Return(0x00));
    sec_manager_service->InjectKey(0x01, payload);
}

TEST_F(SecManagerUnitTest, GetKeyInjectResult) {
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0));
    sec_manager_service->GetKeyInjectResult(0x01, 0x03);
}

TEST_F(SecManagerUnitTest, GetHashResult) {
    gethashrequest hash_req;
    hash_req.hash_alg = hashalgorithm::SHA_256;
    hash_req.file_path = temp_filename;
    EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_init(_, _, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1));
    EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_update(_, _, _))
        .WillRepeatedly(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), kcapi_md_final(_, _, _))
        .WillOnce(Return(SHA256_DIGEST_SIZE));
    EXPECT_EQ(sec_manager_service->GetHash(hash_req).get().hash_result.result,
              crypresult::SUCCESS);
    EXPECT_EQ(sec_manager_service->GetHash(hash_req).get().hash_result.result,
              crypresult::FAILURE);
}

TEST_F(SecManagerUnitTest, RsaVerify) {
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
    rsaverifyrequest rsa_ver_req;
    rsa_ver_req.key_id = rsa_public_key_list::SECURE_FLASH_PUB_KEY;
    rsa_ver_req.sig_alg = rsaalrorithm::RSA_3072;
    rsa_ver_req.hash_str = {0x01, 0x02, 0x03};
    rsa_ver_req.sig_str = {0x01, 0x02, 0x03};
    EXPECT_EQ(sec_manager_service->RsaVerify(rsa_ver_req).get().rsa_ver_result,
              crypresult::SUCCESS);
}

extern int mock_result_value;
TEST_F(SecManagerUnitTest, SetSecureFlag) {
    sec_manager_service->SetSecureFlag(1);
    mock_result_value = 10;
    sec_manager_service->SetSecureFlag(1);
    mock_result_value = 0;
}

TEST_F(SecManagerUnitTest, GetSecureFlag) {
    auto res = sec_manager_service->GetSecureFlag();
    mock_result_value = 10;
    res = sec_manager_service->GetSecureFlag();
    mock_result_value = 0;
}

TEST_F(SecManagerUnitTest, GetSignatureKeyType) {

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
        .WillOnce(Return(1))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0));

    EXPECT_EQ(sec_manager_service->GetSignatureKeyType()
                  .get()
                  .current_signature_key_type,
              SignatureKeyType::SIGNATURE_KEY_BOTH);
}

TEST_F(SecManagerUnitTest, SecManagerInjectOEMKey) {
    std::vector<uint8_t> req;
    uint8_t key_id = 0;
    sec_manager_service->InjectOEMKey(key_id, req);
}

TEST_F(SecManagerUnitTest, SecManagerInjectSWK1K2) {
    std::vector<uint8_t> swk1;
    std::vector<uint8_t> swk2;
    sec_manager_service->InjectSWK1K2(swk1, swk2);
}

TEST_F(SecManagerUnitTest, SecManagerVerifyBFSignature) {
    std::vector<uint8_t> signature;
    std::vector<uint8_t> hash;
    rsaalrorithm algo = rsaalrorithm ::RSA_4096;
    sec_manager_service->VerifyBFSignature(signature, hash, algo);
}

TEST_F(SecManagerUnitTest, SecManagerGenerateHash) {
    std::vector<uint8_t> data;
    hashalgorithm algo = hashalgorithm::SHA_256;
    sec_manager_service->GenerateHash(data, algo);
}

TEST_F(SecManagerUnitTest, SecManagerGetPublicKeyCheckSum) {
    sec_manager_service->GetPublicKeyCheckSum();
}

TEST_F(SecManagerUnitTest, SecManagerGetKeyStatus) {
    uint8_t key_id = 0;
    sec_manager_service->GetKeyStatus(key_id);
}

TEST_F(SecManagerUnitTest, SecManagerResetRPAKey) {
    std::vector<uint8_t> data;
    sec_manager_service->ResetRPAKey(data);
}