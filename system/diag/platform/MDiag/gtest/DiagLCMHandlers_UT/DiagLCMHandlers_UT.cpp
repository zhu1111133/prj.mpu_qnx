#include "DiagLCMClient.h"
#include "DiagLCMHandlers.h"
#include "DiagType.h"
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SaveArg;
using ::testing::SetArgReferee;
using namespace Diag::MDiag::Lcm;
using namespace diag::rbcommon::proxy;

class DiagLCMHandlersTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST(DiagLCMHandlersTest, ReadSystemMode)
{
    DiagLCMClient& mockClient = DiagLCMClient::getInstance();
    ReadSystemMode handler;

    EXPECT_CALL(mockClient,getSystemMode(_));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagLCMHandlersTest, WriteSystemMode_Success)
{
    DiagLCMClient& mockClient = DiagLCMClient::getInstance();
    WriteSystemMode handler;

    EXPECT_CALL(mockClient,setSystemMode(_)).WillOnce(Return(true));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagLCMHandlersTest, WriteSystemMode_Fail1)
{
    DiagLCMClient& mockClient = DiagLCMClient::getInstance();
    WriteSystemMode handler;

    EXPECT_CALL(mockClient,setSystemMode(_)).WillOnce(Return(false));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagLCMHandlersTest, WriteSystemMode_Fail2)
{
    DiagLCMClient& mockClient = DiagLCMClient::getInstance();
    WriteSystemMode handler;

    EXPECT_CALL(mockClient,setSystemMode(_)).WillOnce(Return(false));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagLCMHandlersTest, ReadDomainSystemMode_Success)
{
    DiagLCMClient& mockClient = DiagLCMClient::getInstance();
    ReadDomainSystemMode handler;

    std::vector<uint8_t> resp;
    resp.push_back(0);
    EXPECT_CALL(mockClient,getEachDamainSystemMode(_)).WillOnce(DoAll(SetArgReferee<0>(resp)));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, resp);
}

TEST(DiagLCMHandlersTest, ReadDomainSystemMode_Fail)
{
    DiagLCMClient& mockClient = DiagLCMClient::getInstance();
    ReadDomainSystemMode handler;

    std::vector<uint8_t> resp;

    EXPECT_CALL(mockClient,getEachDamainSystemMode(_)).WillOnce(DoAll(SetArgReferee<0>(resp)));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagLCMHandlersTest, SetToFastSleepMode)
{
    DiagLCMClient& mockClient = DiagLCMClient::getInstance();
    SetToFastSleepMode handler;

    EXPECT_CALL(mockClient,setFastSleepMode());
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}