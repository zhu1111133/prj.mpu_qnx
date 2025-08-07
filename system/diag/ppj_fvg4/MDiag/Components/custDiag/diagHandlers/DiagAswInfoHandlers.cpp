#include "DiagAswInfoHandlers.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
#include "DiagComGatewayClient.h"
#include "DiagCameraClient.h"
#include "DiagVariantClient.h"

namespace Diag {
namespace MDiag {
namespace Asw {

using diag::rbcommon::proxy::DiagComGatewayClient;
using diag::rbcommon::proxy::DiagCameraClient;
using diag::rbcommon::proxy::DiagVariantClient;

static constexpr uint8_t CAM_CALIB_RESULT_LEN = 205u;

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadCalibrationParameter)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read Calibration Parameter";

    std::vector<uint8_t> resp;
    const bool isSuccess = DiagComGatewayClient::getInstance().getEolCalibResult(resp);

    if(!isSuccess)
    {
        DIAG_LOG_E << "Read Calibration Parameter Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        // add reserve bytes
        DIAG_LOG_I << "resp size"<< resp.size();
        if (resp.size() < CAM_CALIB_RESULT_LEN)
        {
            // fill default value
            std::ignore = resp.insert(resp.end(), CAM_CALIB_RESULT_LEN - resp.size(), 0x00u);
        }
        // ppj_fvg4 requires put last byte of calib error to the last of payload
        if (resp.size() > 5)
        {
            const uint8_t lastCalibErrByte = resp[5];
            std::ignore = resp.erase(resp.begin() + 5);
            resp.push_back(lastCalibErrByte);
        }
        vendor_response.assign(resp.begin(), resp.end());
        DIAG_LOG_D << "Read Calibration Parameter succeeded";
    }

    vendor_response.assign(resp.begin(), resp.end());

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadImuCalibrationParameter)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read Imu Calibration Parameter";

    std::vector<uint8_t> resp;
    const bool isSuccess = DiagComGatewayClient::getInstance().getImuCalibResult(resp);

    if(!isSuccess)
    {
        DIAG_LOG_E << "Read Calibration Parameter Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(resp.begin(), resp.end());
        DIAG_LOG_D << "Read Calibration Parameter succeeded";
    }

    vendor_response.assign(resp.begin(), resp.end());

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadHdMapAccountError)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read HdMap Account Error";

    uint32_t resp{0xffffffff};
    const bool isSuccess = DiagComGatewayClient::getInstance().getHdMapAccountErrorData(resp);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadHdMapAccountError Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.push_back(static_cast<uint8_t>(resp & 0x000000ffu));
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        DIAG_LOG_D << "ReadHdMapAccountError succeeded";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartEolAlignment)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    
    std::vector<uint8_t> resp;
    const bool isSuccess = DiagComGatewayClient::getInstance().calibrationEolAlignment(vendor_request,resp);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "StartEolAlignment Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(resp.begin(), resp.end());
        DIAG_LOG_D << "StartEolAlignment succeeded";
    }
    vendor_response.assign(resp.begin(), resp.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(RequestEolAlignmentResult)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    
    std::vector<uint8_t> resp;
    const bool isSuccess = DiagComGatewayClient::getInstance().calibrationEolAlignmentResult(resp);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "RequestEolAlignmentResult Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(resp.begin(), resp.end());
        DIAG_LOG_D << "RequestEolAlignmentResult succeeded";
    }
    vendor_response.assign(resp.begin(), resp.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartAftersaleAlignment)
{
    constexpr int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    std::ignore = vendor_request;
    std::vector<uint8_t> resp;
    resp.assign(3, 0);
    // bool isSuccess = DiagComGatewayClient::getInstance().calibrationAfterSaleAlignment(vendor_request,resp);
    
    // if(!isSuccess)
    // {
    //     DIAG_LOG_E << "StartAftersaleAlignment Failed";
    //     retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    // }
    // else
    // {
    //     retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    //     vendor_response.assign(resp.begin(), resp.end());
    //     DIAG_LOG_D << "StartAftersaleAlignment succeeded";
    // }
    vendor_response.assign(resp.begin(), resp.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(RequestAftersaleAlignmentResult)
{
    constexpr int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    
    std::vector<uint8_t> resp;
    resp.assign(9, 0);
    // bool isSuccess = DiagComGatewayClient::getInstance().calibrationAfterSaleAlignmentResult(resp);
    
    // if(!isSuccess)
    // {
    //     DIAG_LOG_E << "RequestAftersaleAlignmentResult Failed";
    //     retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    // }
    // else
    // {
    //     retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    //     vendor_response.assign(resp.begin(), resp.end());
    //     DIAG_LOG_D << "RequestAftersaleAlignmentResult succeeded";
    // }
    vendor_response.assign(resp.begin(), resp.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartTargetInquire)
{
    constexpr int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    std::ignore = vendor_request;
    std::vector<uint8_t> resp;
    resp.assign(6,0);
    // bool isSuccess = DiagComGatewayClient::getInstance().calibrationTargetInquire(vendor_request,resp);
    
    // if(!isSuccess)
    // {
    //     DIAG_LOG_E << "StartTargetInquire Failed";
    //     retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    // }
    // else
    // {
    //     retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    //     vendor_response.assign(resp.begin(), resp.end());
    //     DIAG_LOG_D << "StartTargetInquire succeeded";
    // }
    vendor_response.assign(resp.begin(), resp.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartDynamicAlignment)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    
    std::vector<uint8_t> resp;
    const bool isSuccess = DiagComGatewayClient::getInstance().calibrationDynamicAlignment(vendor_request,resp);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "StartDynamicAlignment Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(resp.begin(), resp.end());
        DIAG_LOG_D << "StartDynamicAlignment succeeded";
    }
    vendor_response.assign(resp.begin(), resp.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(RequestDynamicAlignmentResult)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    
    std::vector<uint8_t> resp;
    const bool isSuccess = DiagComGatewayClient::getInstance().calibrationDynamicAlignmentResult(resp);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "RequestDynamicAlignmentResult Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(resp.begin(), resp.end());
        DIAG_LOG_D << "RequestDynamicAlignmentResult succeeded";
    }
    vendor_response.assign(resp.begin(), resp.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartTargetCollection)
{
    constexpr int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    std::ignore = vendor_request;
    std::vector<uint8_t> resp;
    resp.assign(2,0);
    // bool isSuccess = DiagComGatewayClient::getInstance().calibrationTargetColliection(vendor_request,resp);
    
    // if(!isSuccess)
    // {
    //     DIAG_LOG_E << "StartTargetCollection Failed";
    //     retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    // }
    // else
    // {
    //     retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    //     vendor_response.assign(resp.begin(), resp.end());
    //     DIAG_LOG_D << "StartTargetCollection succeeded";
    // }
    vendor_response.assign(resp.begin(), resp.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(RequestTargetCollectionResult)
{
    constexpr int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    
    std::vector<uint8_t> resp;
    resp.assign(2,0);
    // bool isSuccess = DiagComGatewayClient::getInstance().calibrationTargetColliectionResult(resp);
    
    // if(!isSuccess)
    // {
    //     DIAG_LOG_E << "RequestTargetCollectionResult Failed";
    //     retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    // }
    // else
    // {
    //     retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    //     vendor_response.assign(resp.begin(), resp.end());
    //     DIAG_LOG_D << "RequestTargetCollectionResult succeeded";
    // }
    vendor_response.assign(resp.begin(), resp.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadCameraLinkStatus)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    std::vector<uint8_t> resp;

    constexpr uint8_t CAMERA_LINK_STATUS = 0;
    const std::vector<uint8_t> req;
    const bool isSuccess = DiagCameraClient::getInstance().cameraDiagInfo(CAMERA_LINK_STATUS,req,resp);

    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadCameraLinkStatus Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(resp.begin(), resp.end());
        DIAG_LOG_D << "ReadCameraLinkStatus succeeded";
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadEDRPrelimWarnInfo)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read ReadEDRPrelimWarnInfo";
    std::vector<uint8_t> data(4096, 0);

    const bool isSuccess = DiagVariantClient::getInstance().psisGetByteArray(edrdata, data);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadEDRPrelimWarnInfo Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(data.begin(), data.begin()+EDR_DATA_SIZE);
        DIAG_LOG_D << "ReadEDRPrelimWarnInfo succeeded";
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadEDRMainWarnInfo)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read Read EDR Main Warn Info";

    std::vector<uint8_t> data(4096, 0);

    const bool isSuccess = DiagVariantClient::getInstance().psisGetByteArray(edrdata, data);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadEDRMainWarnInfo Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(data.begin()+ EDR_MAINWARN_STATR_BYTE, data.begin()+EDR_MAINWARN_STATR_BYTE+EDR_DATA_SIZE);
        DIAG_LOG_D << "ReadEDRMainWarnInfo succeeded";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadEDRAutoPartBrakeInfo)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read EDR Auto Part Brake Info";

    std::vector<uint8_t> data(4096, 0);

    const bool isSuccess = DiagVariantClient::getInstance().psisGetByteArray(edrdata, data);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadEDRAutoPartBrakeInfo Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(data.begin()+ EDR_AUTOPARTBRAKE_STATR_BYTE, data.begin()+EDR_AUTOPARTBRAKE_STATR_BYTE+EDR_DATA_SIZE);
        DIAG_LOG_D << "ReadEDRAutoPartBrakeInfo succeeded";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadEDRCityANBInfo)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read EDR CityANB Info";

    std::vector<uint8_t> data(4096, 0);

    const bool isSuccess = DiagVariantClient::getInstance().psisGetByteArray(edrdata, data);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadEDRCityANBInfo Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(data.begin()+ EDR_CITYANB_STATR_BYTE, data.begin()+EDR_CITYANB_STATR_BYTE+EDR_DATA_SIZE);
        DIAG_LOG_D << "ReadEDRCityANBInfo succeeded";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadEDRTargetBrakeInfo)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read EDR Target Brake Info";

    std::vector<uint8_t> data(4096, 0);

    const bool isSuccess = DiagVariantClient::getInstance().psisGetByteArray(edrdata, data);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadEDRTargetBrakeInfo Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(data.begin()+ EDR_TARGETBRAKE_STATR_BYTE, data.begin()+EDR_TARGETBRAKE_STATR_BYTE+EDR_DATA_SIZE);
        DIAG_LOG_D << "ReadEDRTargetBrakeInfo succeeded";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadEDREssInfo)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read EDR Ess Info";

    std::vector<uint8_t> data(4096, 0);

    const bool isSuccess = DiagVariantClient::getInstance().psisGetByteArray(edrdata, data);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadEDREssInfo Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(data.begin()+ EDR_ESS_STATR_BYTE, data.begin()+EDR_ESS_STATR_BYTE+EDR_DATA_SIZE);
        DIAG_LOG_D << "ReadEDREssInfo succeeded";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadEDRAESInfo)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read EDR AES Info";

    std::vector<uint8_t> data(4096, 0);

    const bool isSuccess = DiagVariantClient::getInstance().psisGetByteArray(edrdata, data);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadEDRAESInfo Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(data.begin()+ EDR_AES_STATR_BYTE, data.begin()+EDR_AES_STATR_BYTE+EDR_DATA_SIZE);
        DIAG_LOG_D << "ReadEDRAESInfo succeeded";
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadEDRRCTAInfo)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read EDR RCTA Info";

    std::vector<uint8_t> data(4096, 0);

    const bool isSuccess = DiagVariantClient::getInstance().psisGetByteArray(edrdata, data);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadEDRRCTAInfoo Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(data.begin()+ EDR_RCTA_STATR_BYTE, data.begin()+EDR_RCTA_STATR_BYTE+EDR_DATA_SIZE);
        DIAG_LOG_D << "ReadEDRRCTAInfo succeeded";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadEDRRCTBInfo)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read HdMap Account Error";
    
    std::vector<uint8_t> data(4096, 0);

    const bool isSuccess = DiagVariantClient::getInstance().psisGetByteArray(edrdata, data);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadEDRRCTAInfoo Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(data.begin()+ EDR_RCTB_STATR_BYTE, data.begin()+EDR_RCTB_STATR_BYTE+EDR_DATA_SIZE);
        DIAG_LOG_D << "ReadEDRRCTAInfo succeeded";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadEDRFunctionCounterInfo)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "Read EDR Function Counter Info";

    std::vector<uint8_t> data(10, 0);

    const bool isSuccess = DiagVariantClient::getInstance().psisGetByteArray(edrCounter, data);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadEDRFunctionCounterInfo Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(data.begin(), data.begin()+EDR_DATA_COUNTER_SIZE);
        DIAG_LOG_D << "ReadEDRFunctionCounterInfo succeeded";
    }
    return retCode;
}
} // namespace Asw
} // namespace MDiag
} // namespace Diag
