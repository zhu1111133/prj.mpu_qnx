#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "key_inject_handle.hpp"

#include <chrono>
#include <thread>

#include "hb_mock.h"

using namespace testing;

class KeyInjectionClientUnitTest : public ::testing::Test {

 protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {

        std::cout << "TearDown runs after each case." << std::endl;
    }

 public:
    std::unique_ptr<SecManager::KeyInjectHandle> key_injection_client =
        std::make_unique<SecManager::KeyInjectHandle>();
};

TEST_F(KeyInjectionClientUnitTest, GetInjectionStatus_a_core) {
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_get_lock_status(_, _))
        .WillOnce(DoAll(SetArgPointee<1>(1), Return(0)))
        .WillOnce(DoAll(SetArgPointee<1>(1), Return(0)))
        .WillOnce(DoAll(SetArgPointee<1>(1), Return(0)))
        .WillOnce(DoAll(SetArgPointee<1>(1), Return(0)))
        .WillOnce(DoAll(SetArgPointee<1>(0), Return(0)))
        .WillOnce(DoAll(SetArgPointee<1>(0), Return(1)))
        .WillOnce(DoAll(SetArgPointee<1>(0), Return(0)));
    vector_uint8_t key_list_rpmb{0x2, 0x4, 0x6, 0x7};
    vector_uint8_t key_list_invalid{0x0a};
    vector_uint8_t key_list_efuse{0x05, 0x08};
    vector_uint8_t key_list_empty;
    key_injection_client->GetAllKeyInjectionStatus(key_list_empty);
    key_injection_client->GetAllKeyInjectionStatus(key_list_rpmb);
    key_injection_client->GetAllKeyInjectionStatus(key_list_invalid);
    key_injection_client->GetAllKeyInjectionStatus(key_list_efuse);
    key_injection_client->GetAllKeyInjectionStatus(key_list_efuse);
    key_injection_client->GetInjectionStatus(0x01, 0x01);
    key_injection_client->GetInjectionStatus(0x01, 0x04);
    key_injection_client->GetInjectionStatus(0x03, 0x02);
}

TEST_F(KeyInjectionClientUnitTest, GetInjectionStatusKeyStoreKeyStaError) {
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
    vector_uint8_t key_list_2701_keystore{0x01};
    std::thread request_thread([&]() {
        key_injection_client->GetAllKeyInjectionStatus(key_list_2701_keystore);
    });
    IncData dt_wrong_key_status{.origin = 0,
                                .channel = "LifeCycle",
                                .msg_status = 0,
                                .msg_id = 15,
                                .msg_data{1, 1}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(
        dt_wrong_key_status);
    request_thread.join();
}

TEST_F(KeyInjectionClientUnitTest, GetInjectionStatusKeyStoreSuccess) {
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
    vector_uint8_t key_list_2701_keystore{0x01};
    std::thread request_thread([&]() {
        key_injection_client->GetAllKeyInjectionStatus(key_list_2701_keystore);
    });
    IncData dt_2701{.origin = 0,
                    .channel = "LifeCycle",
                    .msg_status = 0,
                    .msg_id = 15,
                    .msg_data{1, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt_2701);
    request_thread.join();
}

TEST_F(KeyInjectionClientUnitTest, GetInjectionStatusKeyStoreEINCKeyidError) {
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
    vector_uint8_t key_list_2701_keystore{0x01};
    std::thread request_thread([&]() {
        key_injection_client->GetAllKeyInjectionStatus(key_list_2701_keystore);
    });

    IncData dt_wrong_keyid{.origin = 0,
                           .channel = "LifeCycle",
                           .msg_status = 0,
                           .msg_id = 15,
                           .msg_data{3, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(
        dt_wrong_keyid);
    request_thread.join();
}

TEST_F(KeyInjectionClientUnitTest, GetInjectionStatusKeyStoreEINCDataLenError) {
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
    vector_uint8_t key_list_2701_keystore{0x01};
    EXPECT_CALL(*(com::bosch::wave3::einc::proxy::MockEincInterfaceProxy::
                      getInstance()),
                MethodSendIncDataAsync)
        .WillOnce(
            [](uint8_t parm_a, string parm_b, uint8_t parm_c,
               vector_uint8_t parm_d) { return ara::core::Future<void>(); });
    std::thread request_thread([&]() {
        key_injection_client->GetAllKeyInjectionStatus(key_list_2701_keystore);
    });

    IncData dt_wrong_data_length{.origin = 0,
                                 .channel = "LifeCycle",
                                 .msg_status = 0,
                                 .msg_id = 15,
                                 .msg_data{1}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(
        dt_wrong_data_length);
    request_thread.join();
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyPayloadLengthTooSmall) {
    vector_uint8_t payload{0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    key_injection_client->InjectKey(0x01, payload);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyInvialdPayloadFormat) {
    vector_uint8_t payload{0x06, 0x01, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    key_injection_client->InjectKey(0x01, payload);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyRPMB) {
    vector_uint8_t payload{0x01, 0x03, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_store(_, _))
        .WillOnce(Return(0x00));
    key_injection_client->InjectKey(0x01, payload);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyRPMBKeyTpyeError) {
    vector_uint8_t payload{0x03, 0x03, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    key_injection_client->InjectKey(0x03, payload);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyRPMBKeyStoreAPIError) {
    vector_uint8_t payload{0x01, 0x03, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0x01))
        .WillOnce(Return(0x00))
        .WillOnce(Return(0x00));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_store(_, _))
        .WillOnce(Return(0x01))
        .WillOnce(Return(0x00));
    key_injection_client->InjectKey(0x01, payload);
    key_injection_client->InjectKey(0x01, payload);
    key_injection_client->InjectKey(0x01, payload);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintoKeyStoreSuccess) {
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
    vector_uint8_t Payload_2701_keystore{
        0x01, 0x02, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    std::thread request_thread([&]() {
        ret = key_injection_client->InjectKey(0x01, Payload_2701_keystore);
    });
    IncData dt_2701{.origin = 0,
                    .channel = "LifeCycle",
                    .msg_status = 0,
                    .msg_id = 13,
                    .msg_data{1, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt_2701);
    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::SUCCESS);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintoKeyStoreFailed) {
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
    vector_uint8_t Payload_2701_keystore{
        0x01, 0x02, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    std::thread request_thread([&]() {
        ret = key_injection_client->InjectKey(0x01, Payload_2701_keystore);
    });
    IncData dt_2701{.origin = 0,
                    .channel = "LifeCycle",
                    .msg_status = 0,
                    .msg_id = 13,
                    .msg_data{1, 1}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt_2701);
    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::GNENRAL_ERROR);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintoKeyStoreKedIdMismatch) {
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
    vector_uint8_t Payload_2701_keystore{
        0x01, 0x02, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    std::thread request_thread([&]() {
        ret = key_injection_client->InjectKey(0x01, Payload_2701_keystore);
    });
    IncData dt_2701{.origin = 0,
                    .channel = "LifeCycle",
                    .msg_status = 0,
                    .msg_id = 13,
                    .msg_data{2, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt_2701);
    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::GNENRAL_ERROR);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintoKeyStoreKedIdWrong) {
    vector_uint8_t Payload_2701_keystore{
        0x03, 0x02, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = key_injection_client->InjectKey(
        0x03, Payload_2701_keystore);
    EXPECT_EQ(ret, KeyInjectionReturnCode::GNENRAL_ERROR);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintoKeyStoreEINCError) {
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
    vector_uint8_t Payload_2701_keystore{
        0x01, 0x02, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    std::thread request_thread([&]() {
        ret = key_injection_client->InjectKey(0x01, Payload_2701_keystore);
    });
    IncData dt_2701{.origin = 0,
                    .channel = "LifeCycle",
                    .msg_status = 0,
                    .msg_id = 13,
                    .msg_data{0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt_2701);
    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::EINC_ERROR);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintEfuseSuccess) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)));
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
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_get_lock_status(_, _))
        .WillOnce(DoAll(SetArgPointee<1>(0), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_write(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_lock(_))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    vector_uint8_t Payload{0x06, 0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    std::thread request_thread(
        [&]() { ret = key_injection_client->InjectKey(0x06, Payload); });
    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{1, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::SUCCESS);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintEfuseWrongLif) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;
    // EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
    //     .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)));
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
    vector_uint8_t Payload{0x06, 0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    std::thread request_thread(
        [&]() { ret = key_injection_client->InjectKey(0x06, Payload); });
    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::GNENRAL_ERROR);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintEfuseWrongKeyId) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)));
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
    // EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_get_lock_status(_,
    // _))
    //     .WillOnce(DoAll(SetArgPointee<1>(0), Return(0)))
    //     .WillOnce(DoAll(SetArgPointee<1>(0), Return(0)))
    //     .WillOnce(DoAll(SetArgPointee<1>(0), Return(0)))
    //     .WillOnce(DoAll(SetArgPointee<1>(0), Return(0)));
    // EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_write(_, _))
    //     .WillOnce(Return(0))
    //     .WillOnce(Return(0))
    //     .WillOnce(Return(0))
    //     .WillOnce(Return(0));
    vector_uint8_t Payload{0x01, 0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    std::thread request_thread(
        [&]() { ret = key_injection_client->InjectKey(0x06, Payload); });
    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{1, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::INVALID_STORAGE_LOCATION);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintEfuseWrongKeyLen) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)));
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
    vector_uint8_t Payload{0x06, 0x01, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    std::thread request_thread(
        [&]() { ret = key_injection_client->InjectKey(0x06, Payload); });
    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{1, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::EFUSE_INJECTION_FAIL);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintEfuseWriteError) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)));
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
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_get_lock_status(_, _))
        .WillOnce(DoAll(SetArgPointee<1>(0), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_write(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(1));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_lock(_))
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    vector_uint8_t Payload{0x06, 0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    std::thread request_thread(
        [&]() { ret = key_injection_client->InjectKey(0x06, Payload); });
    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{1, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::EFUSE_INJECTION_FAIL);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintEfuseLocked) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)));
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
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_get_lock_status(_, _))
        .WillOnce(DoAll(SetArgPointee<1>(1), Return(0)));
    vector_uint8_t Payload{0x06, 0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    std::thread request_thread(
        [&]() { ret = key_injection_client->InjectKey(0x06, Payload); });
    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{1, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::EFUSE_INJECTION_FAIL);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintEfuseGetLockStatusError) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)));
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
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_get_lock_status(_, _))
        .WillOnce(DoAll(SetArgPointee<1>(0), Return(1)));
    vector_uint8_t Payload{0x06, 0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    std::thread request_thread(
        [&]() { ret = key_injection_client->InjectKey(0x06, Payload); });
    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{1, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::EFUSE_INJECTION_FAIL);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyintEfuseLockError) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_get_lock_status(_, _))
        .WillOnce(DoAll(SetArgPointee<1>(0), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_write(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_lock(_))
        .WillOnce(Return(1));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)));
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
    vector_uint8_t Payload{0x06, 0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    std::thread request_thread(
        [&]() { ret = key_injection_client->InjectKey(0x06, Payload); });
    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{1, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::EFUSE_INJECTION_FAIL);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyWrongLocation) {
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    vector_uint8_t Payload{0x06, 0x04, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    std::thread request_thread(
        [&]() { ret = key_injection_client->InjectKey(0x06, Payload); });
    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::GNENRAL_ERROR);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeyCRCError) {
    KeyInjectionReturnCode ret = KeyInjectionReturnCode::GNENRAL_ERROR;
    vector_uint8_t Payload{0x06, 0x04, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10};
    std::thread request_thread(
        [&]() { ret = key_injection_client->InjectKey(0x06, Payload); });
    request_thread.join();
    EXPECT_EQ(ret, KeyInjectionReturnCode::CRC_CHECK_FAILED);
}

TEST_F(KeyInjectionClientUnitTest, InjectKeypayloag_null) {
    key_injection_client->InjectKeyIntoRPMB();
}
