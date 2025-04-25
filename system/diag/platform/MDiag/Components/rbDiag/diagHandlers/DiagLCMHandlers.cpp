/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
#include "DiagLog.h"
#include "DiagLCMHandlers.h"
#include "DiagLCMClient.h"
#include "DiagType.h"

namespace Diag {
namespace MDiag {
namespace Lcm {

using diag::rbcommon::proxy::DiagLCMClient;

/**
* @brief The ReadSystemMode class is used for ReadSystemMode
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadSystemMode)
{
    constexpr int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "-- [DiagLCMHandler] Read System Mode --";
    
    uint8_t mode = 0xff; //init value
    
    std::ignore = DiagLCMClient::getInstance().getSystemMode(mode);

    DIAG_LOG_I << "-- getSystemMode --" << mode;
    
    vendor_response.push_back(mode);

    return retCode;
}

/**
* @brief The WriteSystemMode class is used for WriteSystemMode
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(WriteSystemMode)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    DIAG_LOG_V << "-- [DiagLCMHandler] Write System Mode --";

    if(vendor_request.size()<1)
    {
        DIAG_LOG_I << "-- setSystemMode request size is empty --";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    // MUST check request size
    const uint8_t mode = vendor_request[0];

    if(!DiagLCMClient::getInstance().setSystemMode(mode))
    {
        DIAG_LOG_I << "-- setSystemMode error --";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }

    return retCode;
}

/**
* @brief The ReadDomainSystemMode class is used for ReadDomainSystemMode
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadDomainSystemMode)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagLCMHandler] ReadDomainSystemMode --";

    std::vector<uint8_t> resp = {};

    DiagLCMClient::getInstance().getEachDamainSystemMode(resp);

    if (resp.empty())
    {
        DIAG_LOG_E << "[DiagLCMHandler] ReadDomainSystemMode size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    vendor_response.assign(resp.begin(), resp.end());

    return retCode;
}

/**
* @brief The SetToFastSleepMode class is used for SetToFastSleepMode
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(SetToFastSleepMode)
{
    constexpr int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "-- [DiagLCMHandler] SetToFastSleepMode  --";
    
    vendor_response.push_back(DiagLCMClient::getInstance().setFastSleepMode());

    DIAG_LOG_I << "-- SetToFastSleepMode --" << vendor_response[0];
    
    return retCode;
}
} // namespace Lcm
} // namespace MDiag
} // namespace Diag
