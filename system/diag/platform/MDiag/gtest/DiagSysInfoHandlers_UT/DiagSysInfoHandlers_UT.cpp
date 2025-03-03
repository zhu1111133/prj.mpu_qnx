#include "DiagVariantClient.h"
#include "DiagSysInfoHandlers.h"
#include "DiagType.h"
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SaveArg;
using ::testing::SetArgReferee;
using namespace Diag::MDiag::SysInfo;
using namespace diag::rbcommon::proxy;

class DiagSysInfoHandlersTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST(DiagSysInfoHandlers, ReadHwVersion_Fail)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadHwVersion handler;

    std::vector<uint8_t> hwVersionData;
    EXPECT_CALL(mockClient,getHwVersion()).WillOnce(Return(hwVersionData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagSysInfoHandlers, ReadHwVersion_Success)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadHwVersion handler;

    std::vector<uint8_t> hwVersionData{0x01,0x01};
    EXPECT_CALL(mockClient,getHwVersion()).WillOnce(Return(hwVersionData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, hwVersionData);
}

TEST(DiagSysInfoHandlers, ReadSwVersion_Fail)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadSwVersion handler;

    std::string swVersionData;
    EXPECT_CALL(mockClient,getSystemSupplierECUSoftwareVersionNumber()).WillOnce(Return(swVersionData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagSysInfoHandlers, ReadSwVersion_Success)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadSwVersion handler;

    std::string swVersionData="ABC";
    EXPECT_CALL(mockClient,getSystemSupplierECUSoftwareVersionNumber()).WillOnce(Return(swVersionData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
    T_VdfPayload expected_vendor_response;
    expected_vendor_response.assign(swVersionData.begin(),swVersionData.end());
    EXPECT_EQ(vendor_response, expected_vendor_response);
}

TEST(DiagSysInfoHandlers, ReadProductPartNumber_Fail)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadProductPartNumber handler;

    std::string resultData;
    EXPECT_CALL(mockClient,getProductPartNumber()).WillOnce(Return(resultData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagSysInfoHandlers, ReadProductPartNumber_Success)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadProductPartNumber handler;

    std::string resultData="ABC";
    EXPECT_CALL(mockClient,getProductPartNumber()).WillOnce(Return(resultData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
    T_VdfPayload expected_vendor_response;
    expected_vendor_response.assign(resultData.begin(),resultData.end());
    EXPECT_EQ(vendor_response, expected_vendor_response);
}

TEST(DiagSysInfoHandlers, ReadProductSerialNumber_Fail)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadProductSerialNumber handler;

    std::string resultData;
    EXPECT_CALL(mockClient,getProductSerialNumber()).WillOnce(Return(resultData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagSysInfoHandlers, ReadProductSerialNumber_Success)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadProductSerialNumber handler;

    std::string resultData="ABC";
    EXPECT_CALL(mockClient,getProductSerialNumber()).WillOnce(Return(resultData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
    T_VdfPayload expected_vendor_response;
    expected_vendor_response.assign(resultData.begin(),resultData.end());
    EXPECT_EQ(vendor_response, expected_vendor_response);
}

TEST(DiagSysInfoHandlers, ReadHDMapVersion_Fail)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadHDMapVersion handler;

    std::string resultData;
    EXPECT_CALL(mockClient,getHDMapVersion()).WillOnce(Return(resultData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagSysInfoHandlers, ReadHDMapVersion_Success)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadHDMapVersion handler;

    std::string resultData="ABC";
    EXPECT_CALL(mockClient,getHDMapVersion()).WillOnce(Return(resultData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
    T_VdfPayload expected_vendor_response;
    expected_vendor_response.assign(resultData.begin(),resultData.end());
    EXPECT_EQ(vendor_response, expected_vendor_response);
}

TEST(DiagSysInfoHandlers, ReadBSWSwVersion_Fail)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadBSWSwVersion handler;

    std::string resultData;
    EXPECT_CALL(mockClient,getBswSocVersion()).WillOnce(Return(resultData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagSysInfoHandlers, ReadBSWSwVersion_Success)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadBSWSwVersion handler;

    std::string resultData="ABC";
    EXPECT_CALL(mockClient,getBswSocVersion()).WillOnce(Return(resultData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
    T_VdfPayload expected_vendor_response;
    expected_vendor_response.assign(resultData.begin(),resultData.end());
    EXPECT_EQ(vendor_response, expected_vendor_response);
}

TEST(DiagSysInfoHandlers, WriteProductPartNumber_Fail)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    WriteProductPartNumber handler;

    SysInfoResult result = SysInfoResult::kUnKnown;
    EXPECT_CALL(mockClient,setProductPartNumber(_)).WillOnce(Return(result));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagSysInfoHandlers, WriteProductPartNumber_Success)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    WriteProductPartNumber handler;

    SysInfoResult result = SysInfoResult::SUCCESS;
    EXPECT_CALL(mockClient,setProductPartNumber(_)).WillOnce(Return(result));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagSysInfoHandlers, WriteProductSerialNumber_Fail)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    WriteProductSerialNumber handler;

    SysInfoResult result = SysInfoResult::kUnKnown;
    EXPECT_CALL(mockClient,setProductSerialNumber(_)).WillOnce(Return(result));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagSysInfoHandlers, WriteProductSerialNumber_Success)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    WriteProductSerialNumber handler;

    SysInfoResult result = SysInfoResult::SUCCESS;
    EXPECT_CALL(mockClient,setProductSerialNumber(_)).WillOnce(Return(result));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagSysInfoHandlers, ReadSOCSwVersion_Fail)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadSOCSwVersion handler;

    std::string resultData;
    EXPECT_CALL(mockClient,getSOCSoftwareVersionNumber()).WillOnce(Return(resultData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagSysInfoHandlers, ReadSOCSwVersion_Success)
{
    DiagVariantClient& mockClient = DiagVariantClient::getInstance();
    ReadSOCSwVersion handler;

    std::string resultData="ABC";
    EXPECT_CALL(mockClient,getSOCSoftwareVersionNumber()).WillOnce(Return(resultData));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
    T_VdfPayload expected_vendor_response;
    expected_vendor_response.assign(resultData.begin(),resultData.end());
    EXPECT_EQ(vendor_response, expected_vendor_response);
}
