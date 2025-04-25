#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "secure_access_handle.hpp"

#include <chrono>
#include <thread>

#include "hb_mock.h"
#include "openssl/openssl_mock.h"

using namespace testing;

extern int mock_key_exist;

class SecureAccessUnitTest : public ::testing::Test {

 protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {

        std::cout << "TearDown runs after each case." << std::endl;
    }

 public:
    std::unique_ptr<SecManager::SecureAccessHandle> secure_access_handle =
        std::make_unique<SecManager::SecureAccessHandle>();
    void VerifyOEMSecureAccessByHR(
        com::bosch::wave3::einc::proxy::Mock_FindService *mock);
};

TEST_F(SecureAccessUnitTest, GetSeedFromMCU) {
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

    std::vector<uint8_t> ret;
    std::vector<uint8_t> sample_vec = {1, 2, 3, 4, 5, 6, 7, 8};
    std::thread request_thread(
        [&]() { ret = secure_access_handle->GetSeed(8); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 9,
               .msg_data{0, 1, 2, 3, 4, 5, 6, 7, 8}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, sample_vec);
}

TEST_F(SecureAccessUnitTest, GetSeedFromHR) {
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

    std::vector<uint8_t> sample_vec = {1, 2, 3, 4, 5, 6, 7, 8};

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_get_hwrng(_, _))
        .WillOnce([&](void *buf, size_t len) {
            memcpy(buf, sample_vec.data(), len);
            return 0;
        });

    std::vector<uint8_t> ret;
    std::thread request_thread(
        [&]() { ret = secure_access_handle->GetSeed(8); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 1,
               .msg_id = 9,
               .msg_data{0, 1, 2, 3, 4, 5, 6, 7, 8}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, sample_vec);
}

TEST_F(SecureAccessUnitTest, GetSeedFromHRFaiure) {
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

    std::vector<uint8_t> sample_vec = {1, 2, 3, 4, 5, 6, 7, 8};
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_get_hwrng(_, _))
        .WillOnce([&](void *buf, size_t len) {
            memcpy(buf, sample_vec.data(), len);
            return 1;
        });

    std::vector<uint8_t> ret;
    std::thread request_thread(
        [&]() { ret = secure_access_handle->GetSeed(8); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 1,
               .msg_id = 9,
               .msg_data{0, 1, 2, 3, 4, 5, 6, 7, 8}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, vector<uint8_t>());
}

TEST_F(SecureAccessUnitTest, VerifyOEMSecureAccessBypass) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    // com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
    //     &mock;
    // EXPECT_CALL(mock, FindService)
    //     .WillOnce([](ara::com::InstanceIdentifier insIden) {
    //         using HandleType = ara::common::AraComProxyBase::HandleType;
    //         std::vector<HandleType> handlers{HandleType(insIden)};
    //         return ara::core::Result<std::vector<HandleType>>(
    //             std::move(handlers));
    //     })
    //     .WillOnce([](ara::com::InstanceIdentifier insIden) {
    //         using HandleType = ara::common::AraComProxyBase::HandleType;
    //         std::vector<HandleType> handlers{HandleType(insIden)};
    //         return ara::core::Result<std::vector<HandleType>>(
    //             std::vector<HandleType>());
    //     });

    EXPECT_CALL(*(com::bosch::wave3::einc::proxy::MockEincInterfaceProxy::
                      getInstance()),
                MethodSendIncDataAsync)
        .WillRepeatedly(
            [](uint8_t parm_a, string parm_b, uint8_t parm_c,
               vector_uint8_t parm_d) { return ara::core::Future<void>(); });

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)));

    std::vector<uint8_t> ret;
    std::vector<uint8_t> sample_vec = {1, 2, 3, 4, 5, 6, 7, 8};
    std::thread request_thread(
        [&]() { ret = secure_access_handle->GetSeed(8); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 9,
               .msg_data{0, 1, 2, 3, 4, 5, 6, 7, 8}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();

    std::vector<uint8_t> token = {1, 2, 3, 4, 5, 6, 7, 8};
    EXPECT_EQ(secure_access_handle->VerifyOEMToken(1, token),
              crypresult::SUCCESS);
}

TEST_F(SecureAccessUnitTest, VerifyOEMSecureAccessByMCU) {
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

    // EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
    //     .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillRepeatedly(Return(0));

    std::vector<uint8_t> ret;
    std::vector<uint8_t> sample_vec = {1, 2, 3, 4, 5, 6, 7, 8};
    std::thread request_thread(
        [&]() { ret = secure_access_handle->GetSeed(8); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 9,
               .msg_data{0, 1, 2, 3, 4, 5, 6, 7, 8}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();

    std::vector<uint8_t> token = {1, 2, 3, 4, 5, 6, 7, 8};

    crypresult verify_res = crypresult::FAILURE;
    std::thread verify_thread(
        [&]() { verify_res = secure_access_handle->VerifyOEMToken(1, token); });

    IncData dt2{.origin = 0,
                .channel = "LifeCycle",
                .msg_status = 0,
                .msg_id = 1,
                .msg_data{0, 5}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt2);

    IncData dt3{.origin = 0,
                .channel = "LifeCycle",
                .msg_status = 0,
                .msg_id = 11,
                .msg_data{0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt3);
    verify_thread.join();
    EXPECT_EQ(verify_res, crypresult::SUCCESS);
}

TEST_F(SecureAccessUnitTest, VerifyOEMSecureAccessWithNoSeed) {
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

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillRepeatedly(Return(0));

    crypresult verify_res = crypresult::FAILURE;
    std::thread verify_thread([&]() {
        verify_res = secure_access_handle->VerifyOEMToken(
            1, std::vector<uint8_t>());
    });

    IncData dt2{.origin = 0,
                .channel = "LifeCycle",
                .msg_status = 0,
                .msg_id = 1,
                .msg_data{1, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt2);

    verify_thread.join();
    EXPECT_EQ(verify_res, crypresult::FAILURE);
}

TEST_F(SecureAccessUnitTest, VerifyOEMSecureAccessWithWrongLevel) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    // EXPECT_CALL(mock, FindService)
    //     .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
    //         using HandleType = ara::common::AraComProxyBase::HandleType;
    //         std::vector<HandleType> handlers{HandleType(insIden)};
    //         return ara::core::Result<std::vector<HandleType>>(
    //             std::move(handlers));
    //     });

    EXPECT_CALL(*(com::bosch::wave3::einc::proxy::MockEincInterfaceProxy::
                      getInstance()),
                MethodSendIncDataAsync)
        .WillRepeatedly(
            [](uint8_t parm_a, string parm_b, uint8_t parm_c,
               vector_uint8_t parm_d) { return ara::core::Future<void>(); });

    // EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
    //     .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillRepeatedly(Return(0));

    std::vector<uint8_t> ret;
    std::vector<uint8_t> sample_vec = {1, 2, 3, 4, 5, 6, 7, 8};
    std::thread request_thread(
        [&]() { ret = secure_access_handle->GetSeed(8); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 9,
               .msg_data{0, 1, 2, 3, 4, 5, 6, 7, 8}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();

    std::vector<uint8_t> token = {1, 2, 3, 4, 5, 6, 7, 8};

    crypresult verify_res = crypresult::FAILURE;
    std::thread verify_thread(
        [&]() { verify_res = secure_access_handle->VerifyOEMToken(2, token); });

    IncData dt2{.origin = 0,
                .channel = "LifeCycle",
                .msg_status = 0,
                .msg_id = 1,
                .msg_data{0, 5}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt2);

    IncData dt3{.origin = 0,
                .channel = "LifeCycle",
                .msg_status = 1,
                .msg_id = 11,
                .msg_data{0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(1200));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt3);

    verify_thread.join();
    EXPECT_EQ(verify_res, crypresult::FAILURE);
}

TEST_F(SecureAccessUnitTest, VerifyOEMSecureAccessWithMCUNotAvailable) {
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

    std::thread request_thread(
        [&]() { ret = secure_access_handle->GetSeed(8); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 1,
               .msg_id = 9,
               .msg_data{0, 1, 2, 3, 4, 5, 6, 7, 8}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();

    std::vector<uint8_t> token = {1, 2, 3, 4, 5, 6, 7, 8};

    crypresult verify_res = crypresult::FAILURE;
    std::thread verify_thread(
        [&]() { verify_res = secure_access_handle->VerifyOEMToken(2, token); });

    verify_thread.join();
    EXPECT_EQ(verify_res, crypresult::FAILURE);
}

void SecureAccessUnitTest::VerifyOEMSecureAccessByHR(
    com::bosch::wave3::einc::proxy::Mock_FindService *mock) {
    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService = mock;
    EXPECT_CALL(*mock, FindService)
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

    std::thread request_thread(
        [&]() { ret = secure_access_handle->GetSeed(8); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 1,
               .msg_id = 9,
               .msg_data{0, 1, 2, 3, 4, 5, 6, 7, 8}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
}

TEST_F(SecureAccessUnitTest, VerifyOEMSecureAccessKeyInitFailure) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    VerifyOEMSecureAccessByHR(&mock);
    std::vector<uint8_t> token = {1, 2, 3, 4, 5, 6, 7, 8};

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(1));

    crypresult verify_res = crypresult::FAILURE;
    std::thread verify_thread(
        [&]() { verify_res = secure_access_handle->VerifyOEMToken(6, token); });

    verify_thread.join();
    EXPECT_EQ(verify_res, crypresult::FAILURE);
}

TEST_F(SecureAccessUnitTest, VerifyOEMSecureAccessKeySearchFailure) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    VerifyOEMSecureAccessByHR(&mock);
    std::vector<uint8_t> token = {1, 2, 3, 4, 5, 6, 7, 8};

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(-1));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(-1));

    crypresult verify_res = crypresult::FAILURE;
    std::thread verify_thread(
        [&]() { verify_res = secure_access_handle->VerifyOEMToken(6, token); });

    verify_thread.join();
    EXPECT_EQ(verify_res, crypresult::FAILURE);
}

TEST_F(SecureAccessUnitTest, VerifyOEMSecureAccessKeyWrongCMAC) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    VerifyOEMSecureAccessByHR(&mock);
    std::vector<uint8_t> token = {1, 2,  3,  4,  5,  6,  7,  8,
                                  9, 10, 11, 12, 13, 14, 15, 16};
    ENGINE engine;
    EVP_MD_CTX mdctx;
    EVP_PKEY pkey;
    EVP_PKEY_CTX pkey_ctx;

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(&engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(1));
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
        .WillOnce(Return(1));

    mock_key_exist = 1;
    crypresult verify_res = crypresult::FAILURE;
    std::thread verify_thread(
        [&]() { verify_res = secure_access_handle->VerifyOEMToken(1, token); });

    verify_thread.join();
    mock_key_exist = 0;
    EXPECT_EQ(verify_res, crypresult::FAILURE);
}

TEST_F(SecureAccessUnitTest, VerifyOEMSecureAccessKeySuccessByHR) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    VerifyOEMSecureAccessByHR(&mock);
    std::vector<uint8_t> token = {1, 2,  3,  4,  5,  6,  7,  8,
                                  9, 10, 11, 12, 13, 14, 15, 16};
    ENGINE engine;
    EVP_MD_CTX mdctx;
    EVP_PKEY pkey;
    EVP_PKEY_CTX pkey_ctx;

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(-1));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(&engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(1));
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
        .WillOnce([&](EVP_MD_CTX *ctx, unsigned char *sigret, size_t *siglen) {
            memcpy(sigret, token.data(), 16);
            return 1;
        });

    crypresult verify_res = crypresult::FAILURE;
    std::thread verify_thread(
        [&]() { verify_res = secure_access_handle->VerifyOEMToken(1, token); });

    verify_thread.join();
    EXPECT_EQ(verify_res, crypresult::SUCCESS);
}

TEST_F(SecureAccessUnitTest, VerifyOEMSecureAccessLoadEngineFailure) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    VerifyOEMSecureAccessByHR(&mock);
    std::vector<uint8_t> token = {1, 2,  3,  4,  5,  6,  7,  8,
                                  9, 10, 11, 12, 13, 14, 15, 16};
    ENGINE engine;
    EVP_MD_CTX mdctx;
    EVP_PKEY pkey;
    EVP_PKEY_CTX pkey_ctx;

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(-1));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(nullptr))
        .WillOnce(Return(nullptr));

    crypresult verify_res = crypresult::FAILURE;
    std::thread verify_thread(
        [&]() { verify_res = secure_access_handle->VerifyOEMToken(1, token); });

    verify_thread.join();
    EXPECT_EQ(verify_res, crypresult::FAILURE);
}

TEST_F(SecureAccessUnitTest, VerifyOEMSecureAccessGenerateCMACFailure) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    VerifyOEMSecureAccessByHR(&mock);
    std::vector<uint8_t> token = {1, 2,  3,  4,  5,  6,  7,  8,
                                  9, 10, 11, 12, 13, 14, 15, 16};
    ENGINE engine;
    EVP_MD_CTX mdctx;
    EVP_PKEY pkey;
    EVP_PKEY_CTX pkey_ctx;

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_search(_, _, _, _))
        .WillOnce(Return(-1));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_keydesc_import(_, _, _))
        .WillOnce(Return(1));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_by_id(_))
        .WillOnce(Return(&engine));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), EVP_MD_CTX_new())
        .WillOnce(Return(nullptr));
    EXPECT_CALL(*(OpenSSLMock::getInstance()), ENGINE_init(_))
        .WillOnce(Return(1));

    crypresult verify_res = crypresult::FAILURE;
    std::thread verify_thread(
        [&]() { verify_res = secure_access_handle->VerifyOEMToken(1, token); });

    verify_thread.join();
    EXPECT_EQ(verify_res, crypresult::FAILURE);
}

TEST_F(SecureAccessUnitTest, GetCBDPChallengeSuccess) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    // com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
    //     &mock;
    // EXPECT_CALL(mock, FindService)
    //     .WillOnce([](ara::com::InstanceIdentifier insIden) {
    //         using HandleType = ara::common::AraComProxyBase::HandleType;
    //         std::vector<HandleType> handlers{HandleType(insIden)};
    //         return ara::core::Result<std::vector<HandleType>>(
    //             std::move(handlers));
    //     });

    EXPECT_CALL(*(com::bosch::wave3::einc::proxy::MockEincInterfaceProxy::
                      getInstance()),
                MethodSendIncDataAsync)
        .WillOnce(
            [](uint8_t parm_a, string parm_b, uint8_t parm_c,
               vector_uint8_t parm_d) { return ara::core::Future<void>(); });

    std::vector<uint8_t> ret;
    std::thread request_thread(
        [&]() { ret = secure_access_handle->GetCBDPChallenge(); });

    std::vector<uint8_t> vec(142, 0);
    std::vector<uint8_t> vec2(141, 0);
    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 5,
               .msg_data = vec};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();

    EXPECT_EQ(ret, vec2);
}

TEST_F(SecureAccessUnitTest, GetCBDPChallengeFailure) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    // EXPECT_CALL(mock, FindService)
    //     .WillOnce([](ara::com::InstanceIdentifier insIden) {
    //         using HandleType = ara::common::AraComProxyBase::HandleType;
    //         std::vector<HandleType> handlers{HandleType(insIden)};
    //         return ara::core::Result<std::vector<HandleType>>(
    //             std::move(handlers));
    //     });

    EXPECT_CALL(*(com::bosch::wave3::einc::proxy::MockEincInterfaceProxy::
                      getInstance()),
                MethodSendIncDataAsync)
        .WillOnce(
            [](uint8_t parm_a, string parm_b, uint8_t parm_c,
               vector_uint8_t parm_d) { return ara::core::Future<void>(); });

    std::vector<uint8_t> ret;
    std::thread request_thread(
        [&]() { ret = secure_access_handle->GetCBDPChallenge(); });

    std::vector<uint8_t> vec(142, 0);
    std::vector<uint8_t> vec2;
    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 1,
               .msg_id = 5,
               .msg_data = vec};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();

    EXPECT_EQ(ret, vec2);
}

TEST_F(SecureAccessUnitTest, VerifyCBDPResponseSuccess) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    // EXPECT_CALL(mock, FindService)
    //     .WillOnce([](ara::com::InstanceIdentifier insIden) {
    //         using HandleType = ara::common::AraComProxyBase::HandleType;
    //         std::vector<HandleType> handlers{HandleType(insIden)};
    //         return ara::core::Result<std::vector<HandleType>>(
    //             std::move(handlers));
    //     });

    EXPECT_CALL(*(com::bosch::wave3::einc::proxy::MockEincInterfaceProxy::
                      getInstance()),
                MethodSendIncDataAsync)
        .WillOnce(
            [](uint8_t parm_a, string parm_b, uint8_t parm_c,
               vector_uint8_t parm_d) { return ara::core::Future<void>(); });

    std::vector<uint8_t> response(1, 1);
    crypresult ret = crypresult::FAILURE;
    std::thread request_thread(
        [&]() { ret = secure_access_handle->VerifyCBDPResponse(response); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 7,
               .msg_data = {0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();

    EXPECT_EQ(ret, crypresult::SUCCESS);
}

TEST_F(SecureAccessUnitTest, VerifyCBDPResponseFailure) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    // EXPECT_CALL(mock, FindService)
    //     .WillOnce([](ara::com::InstanceIdentifier insIden) {
    //         using HandleType = ara::common::AraComProxyBase::HandleType;
    //         std::vector<HandleType> handlers{HandleType(insIden)};
    //         return ara::core::Result<std::vector<HandleType>>(
    //             std::move(handlers));
    //     });

    EXPECT_CALL(*(com::bosch::wave3::einc::proxy::MockEincInterfaceProxy::
                      getInstance()),
                MethodSendIncDataAsync)
        .WillOnce(
            [](uint8_t parm_a, string parm_b, uint8_t parm_c,
               vector_uint8_t parm_d) { return ara::core::Future<void>(); });

    std::vector<uint8_t> response(1, 1);
    crypresult ret = crypresult::FAILURE;
    std::thread request_thread([&]() {
        ret = secure_access_handle->VerifyCBDPResponse(vector<uint8_t>());
    });
    request_thread.join();

    std::thread request_thread2(
        [&]() { ret = secure_access_handle->VerifyCBDPResponse(response); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 1,
               .msg_id = 7,
               .msg_data = {0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread2.join();
    EXPECT_EQ(ret, crypresult::FAILURE);
}

TEST_F(SecureAccessUnitTest, VerifyCBDPResponseSecureFlagOn) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    // EXPECT_CALL(mock, FindService)
    //     .WillOnce([](ara::com::InstanceIdentifier insIden) {
    //         using HandleType = ara::common::AraComProxyBase::HandleType;
    //         std::vector<HandleType> handlers{HandleType(insIden)};
    //         return ara::core::Result<std::vector<HandleType>>(
    //             std::move(handlers));
    //     });

    EXPECT_CALL(*(com::bosch::wave3::einc::proxy::MockEincInterfaceProxy::
                      getInstance()),
                MethodSendIncDataAsync)
        .WillRepeatedly(
            [](uint8_t parm_a, string parm_b, uint8_t parm_c,
               vector_uint8_t parm_d) { return ara::core::Future<void>(); });

    std::vector<uint8_t> response(1, 1);
    mock_key_exist = 1;
    crypresult ret = crypresult::FAILURE;
    std::thread request_thread([&]() {
        ret = secure_access_handle->VerifyCBDPResponse(vector<uint8_t>());
    });
    request_thread.join();

    std::thread request_thread2(
        [&]() { ret = secure_access_handle->VerifyCBDPResponse(response); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 1,
               .msg_id = 7,
               .msg_data = {0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread2.join();
    mock_key_exist = 0;
    EXPECT_EQ(ret, crypresult::FAILURE);
}
