#include "DiagLogClient.h"
#include "DiagLogHandlers.h"
#include "DiagType.h"
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SaveArg;
using ::testing::SetArgReferee;
using namespace Diag::MDiag::Log;
using namespace diag::rbcommon::proxy;

class DiagLogHandlersTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST(DiagLogHandlersTest, StartClearLog_Success)
{
    StartClearLog handler;
    DiagLogClient& mockClient = DiagLogClient::getInstance();
    EXPECT_CALL(mockClient, clearLog(_)).WillOnce(Return(true));

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagLogHandlersTest, StartClearLog_Fail)
{
    StartClearLog handler;
    DiagLogClient& mockClient = DiagLogClient::getInstance();
    EXPECT_CALL(mockClient, clearLog(_)).WillOnce(Return(false));

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagLogHandlersTest, RequestClearLogResult_Success)
{
    RequestClearLogResult handler;
    DiagLogClient& mockClient = DiagLogClient::getInstance();
    EXPECT_CALL(mockClient, getClearLogResult(_)).WillOnce(Return(true));

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagLogHandlersTest, RequestClearLogResult_Fail)
{
    RequestClearLogResult handler;
    DiagLogClient& mockClient = DiagLogClient::getInstance();
    EXPECT_CALL(mockClient, getClearLogResult(_)).WillOnce(Return(false));

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagLogHandlersTest, StartGatherLog_Success)
{
    StartGatherLog handler;
    DiagLogClient& mockClient = DiagLogClient::getInstance();
    EXPECT_CALL(mockClient, gatherLog(_, _)).WillOnce(Return(true));

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagLogHandlersTest, StartGatherLog_Fail)
{
    StartGatherLog handler;
    DiagLogClient& mockClient = DiagLogClient::getInstance();
    EXPECT_CALL(mockClient, gatherLog(_, _)).WillOnce(Return(false));

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagLogHandlersTest, RequestGatherLogResult_Success)
{
    RequestGatherLogResult handler;
    DiagLogClient& mockClient = DiagLogClient::getInstance();

    gatherLogRes result;
    result.result = operationResult::E_ERROR;
    EXPECT_CALL(mockClient, getGatherLogResult(_)).WillOnce(DoAll(SetArgReferee<0>(result), Return(true)));

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
    std::vector<uint8_t> expectedResponse = {static_cast<uint8_t>(result.result)};
    EXPECT_EQ(vendor_response, expectedResponse);

    vendor_response.clear();
    result.result = operationResult::E_SUCCESS;
    result.path = "/xx/path";
    EXPECT_CALL(mockClient, getGatherLogResult(_)).WillOnce(DoAll(SetArgReferee<0>(result), Return(true)));
    retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
    expectedResponse = {static_cast<uint8_t>(result.result)};
    expectedResponse.insert(expectedResponse.end(),result.path.begin(),result.path.end());
    EXPECT_EQ(vendor_response, expectedResponse);
}

TEST(DiagLogHandlersTest, RequestGatherLogResult_Fail)
{
    RequestGatherLogResult handler;
    DiagLogClient& mockClient = DiagLogClient::getInstance();
    EXPECT_CALL(mockClient, getGatherLogResult(_)).WillOnce(Return(false));

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}