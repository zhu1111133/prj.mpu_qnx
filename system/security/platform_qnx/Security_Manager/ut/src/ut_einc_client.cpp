#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "sec_einc_client.hpp"

#include <chrono>
#include <thread>

#include "hb_mock.h"

using namespace testing;

class EincClientUnitTest : public ::testing::Test {

 protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {

        std::cout << "TearDown runs after each case." << std::endl;
    }

 public:
    std::unique_ptr<SecManager::SecEincClient> sec_einc_client =
        std::make_unique<SecManager::SecEincClient>();
};

TEST_F(EincClientUnitTest, ReInitEincServer) {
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
    EXPECT_EQ(sec_einc_client->InitEincService(), true);
    EXPECT_EQ(sec_einc_client->InitEincService(), true);
}

TEST_F(EincClientUnitTest, NotFoundEincServer) {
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
    mock_result_value = 10;
    EXPECT_EQ(sec_einc_client->InitEincService(), false);
    mock_result_value = 0;
}

TEST_F(EincClientUnitTest, ReceiveIncMsg) {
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
                GetNewSamples)
        .WillOnce(
            [](std::function<void(ara::com::SamplePtr<const IncData>)> fc) {
                // fc(ara::com::SamplePtr<const IncData>());
                return ara::core::Result<std::size_t>(1);
            });

    EXPECT_EQ(sec_einc_client->InitEincService(), true);
    sec_einc_client->ReceiveIncMsg();
}

TEST_F(EincClientUnitTest, ReceiveIncMsgWithNoValue) {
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
                GetNewSamples)
        .WillOnce(
            [](std::function<void(ara::com::SamplePtr<const IncData>)> fc) {
                IncData temp_inc_data = {.origin = 0,
                                         .channel = "LifeCycle",
                                         .msg_status = 1,
                                         .msg_id = 3,
                                         .msg_data{0, 0}};
                ara::com::SamplePtr<const IncData> dt =
                    std::make_unique<const IncData>(temp_inc_data);
                fc(std::move(dt));
                return ara::core::Result<std::size_t>(1);
            });

    EXPECT_EQ(sec_einc_client->InitEincService(), true);

    mock_result_value = 10;
    sec_einc_client->ReceiveIncMsg();
    mock_result_value = 0;
}

TEST_F(EincClientUnitTest, NoneServiceHandle) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillOnce([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers;
            return ara::core::Result<std::vector<HandleType>>(
                std::move(handlers));
        });

    std::vector<uint8_t> req;
    std::vector<uint8_t> resp;
    EXPECT_EQ(sec_einc_client->SendSyncReqToEinc(1, 1, req, resp), -1);
}

TEST_F(EincClientUnitTest, StopConnectService) {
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

    std::vector<uint8_t> req;
    std::vector<uint8_t> resp;
    sec_einc_client->SendSyncReqToEinc(1, 1, req, resp);
    sec_einc_client->Stop();
    sec_einc_client->Stop(); // re_stop
}
