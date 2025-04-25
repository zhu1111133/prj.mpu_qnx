#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "life_cycle_handle.hpp"

#include <chrono>
#include <thread>

#include "hb_mock.h"

using namespace testing;

int mock_persist_value = 0;
int mock_psis_flag = 0;
int mock_key_exist = 0;
int mock_value_error = 0;
int mock_result_value = 0;
uint8_t mock_value = 0;
class LifeCycleUnitTest : public ::testing::Test {

 protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {

        std::cout << "TearDown runs after each case." << std::endl;
    }

 public:
    std::unique_ptr<SecManager::LifeCycleHandle> life_cycle_handle =
        std::make_unique<SecManager::LifeCycleHandle>();
};

TEST_F(LifeCycleUnitTest, GetLifeCycleFromEINC) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillOnce([](ara::com::InstanceIdentifier insIden) {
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

    LifecycleState ret = LifecycleState::RB_LIFECYCLE_STATE_INVALID;
    std::thread request_thread(
        [&]() { ret = life_cycle_handle->GetLifeCycle(); });

    // EXPECT_CALL(*(com::bosch::wave3::einc::proxy::MockEincInterfaceProxy::
    //                   getInstance()),
    //             GetNewSamples(_));

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, LifecycleState::RB_LIFECYCLE_STATE_INIT);
}

TEST_F(LifeCycleUnitTest, GetLifeCycleFromHR) {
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
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_ATE), Return(0)))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_HKP), Return(0)))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_HIP), Return(0)))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RMA), Return(0)))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RIP), Return(0)))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RIP + 1), Return(0)))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(-1)));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(DoAll(SetArgPointee<1>(BANK_OF_RETURN_INDEX), Return(0)));

    std::array<LifecycleState, 11> lifecycle_array = {
        LifecycleState::RB_LIFECYCLE_STATE_INVALID,
        LifecycleState::RB_LIFECYCLE_STATE_INVALID,
        LifecycleState::RB_LIFECYCLE_STATE_INIT,
        LifecycleState::RB_LIFECYCLE_STATE_PRODUCTION,
        LifecycleState::RB_LIFECYCLE_STATE_CUSTOM,
        LifecycleState::RB_LIFECYCLE_STATE_SERIES,
        LifecycleState::RB_LIFECYCLE_STATE_RETURN,
        LifecycleState::RB_LIFECYCLE_STATE_INVALID,
        LifecycleState::RB_LIFECYCLE_STATE_INVALID,
        LifecycleState::RB_LIFECYCLE_STATE_INVALID,
        LifecycleState::RB_LIFECYCLE_STATE_INVALID};

    LifecycleState ret = LifecycleState::RB_LIFECYCLE_STATE_INIT;
    for (int loop = 0; loop < lifecycle_array.size(); loop++) {
        std::thread request_thread(
            [&]() { ret = life_cycle_handle->GetLifeCycle(); });

        request_thread.join();

        EXPECT_EQ(ret, lifecycle_array[loop]);
    }
}

TEST_F(LifeCycleUnitTest, SetLifeCycleReqeustError) {
    std::vector<uint8_t> req;
    EXPECT_EQ(life_cycle_handle->SetLifeCycle(req), false);
}

TEST_F(LifeCycleUnitTest, SetLifeCycleWrongLifeCycle) {
    std::vector<uint8_t> req{
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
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
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_ATE), Return(0)));

    EXPECT_EQ(life_cycle_handle->SetLifeCycle(req), false);
}

TEST_F(LifeCycleUnitTest, SetLifeCycleSeriesFromMCU) {
    std::vector<uint8_t> req{
        0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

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
    // .WillOnce(
    //     [](uint8_t parm_a, string parm_b, uint8_t parm_c,
    //        vector_uint8_t parm_d) { return ara::core::Future<void>(); });

    bool ret = false;
    std::thread request_thread(
        [&]() { ret = life_cycle_handle->SetLifeCycle(req); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{0, 2}};
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    IncData dt2{.origin = 0,
                .channel = "LifeCycle",
                .msg_status = 0,
                .msg_id = 3,
                .msg_data{0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt2);

    request_thread.join();

    EXPECT_EQ(ret, true);
}

TEST_F(LifeCycleUnitTest, SetLifeCycleSeriesFromHR) {
    std::vector<uint8_t> req{
        0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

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

    EXPECT_CALL(*(HorizonMock::getInstance()),
                hb_lifecycle_auth_write(_, _, _, _, _, _, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1));

    bool ret = false;
    std::thread request_thread(
        [&]() { ret = life_cycle_handle->SetLifeCycle(req); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{0, 2}};
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    dt = {.origin = 0,
          .channel = "LifeCycle",
          .msg_status = 1,
          .msg_id = 3,
          .msg_data{0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();

    EXPECT_EQ(ret, true);

    std::thread request_thread_failure(
        [&]() { ret = life_cycle_handle->SetLifeCycle(req); });

    dt = {.origin = 0,
          .channel = "LifeCycle",
          .msg_status = 0,
          .msg_id = 1,
          .msg_data{0, 2}};
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    dt = {.origin = 0,
          .channel = "LifeCycle",
          .msg_status = 1,
          .msg_id = 3,
          .msg_data{0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread_failure.join();

    EXPECT_EQ(ret, false);
}

TEST_F(LifeCycleUnitTest, SetLifeCycleReturnFromMCU) {
    std::vector<uint8_t> req{
        0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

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
    // .WillOnce(
    //     [](uint8_t parm_a, string parm_b, uint8_t parm_c,
    //        vector_uint8_t parm_d) { return ara::core::Future<void>(); });

    bool ret = false;
    std::thread request_thread(
        [&]() { ret = life_cycle_handle->SetLifeCycle(req); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{0, 3}};
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    IncData dt2{.origin = 0,
                .channel = "LifeCycle",
                .msg_status = 0,
                .msg_id = 3,
                .msg_data{0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt2);

    request_thread.join();

    EXPECT_EQ(ret, true);
}

TEST_F(LifeCycleUnitTest, SetLifeCycleReturnFromHR) {
    std::vector<uint8_t> req{
        0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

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

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_efuse_write(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1));

    bool ret = false;
    std::thread request_thread(
        [&]() { ret = life_cycle_handle->SetLifeCycle(req); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{0, 3}};
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    dt = {.origin = 0,
          .channel = "LifeCycle",
          .msg_status = 1,
          .msg_id = 3,
          .msg_data{0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();

    EXPECT_EQ(ret, true);

    std::thread request_thread_failure(
        [&]() { ret = life_cycle_handle->SetLifeCycle(req); });

    dt = {.origin = 0,
          .channel = "LifeCycle",
          .msg_status = 0,
          .msg_id = 1,
          .msg_data{0, 3}};
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    dt = {.origin = 0,
          .channel = "LifeCycle",
          .msg_status = 1,
          .msg_id = 3,
          .msg_data{0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread_failure.join();

    EXPECT_EQ(ret, false);
}

TEST_F(LifeCycleUnitTest, GetLifeCycleFromEINCTimeout) {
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
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_ATE), Return(0)));

    LifecycleState ret = LifecycleState::RB_LIFECYCLE_STATE_INVALID;
    std::thread request_thread(
        [&]() { ret = life_cycle_handle->GetLifeCycle(); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 1,
               .msg_data{0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, LifecycleState::RB_LIFECYCLE_STATE_INVALID);
}

TEST_F(LifeCycleUnitTest, GetLifeCycleFromEINCWithWrongOPID) {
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
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_ATE), Return(0)));

    LifecycleState ret = LifecycleState::RB_LIFECYCLE_STATE_INVALID;
    std::thread request_thread(
        [&]() { ret = life_cycle_handle->GetLifeCycle(); });

    IncData dt{.origin = 0,
               .channel = "LifeCycle",
               .msg_status = 0,
               .msg_id = 2,
               .msg_data{0, 0}};
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    SecManager::SecEincClient::GetSecEincInstance().ProcessIncMsg(dt);

    request_thread.join();
    EXPECT_EQ(ret, LifecycleState::RB_LIFECYCLE_STATE_INVALID);
}
