#include "DiagLog.h"
#include "DiagCameraHandlers.h"
#include "DiagCameraClient.h"
#include "DiagType.h"

namespace Diag{
namespace MDiag{
namespace Camera{

using diag::rbcommon::proxy::DiagCameraClient;

enum class Request_Type : uint8_t
{   
    CAMERA_LINK_STATUS = 0,
    CAMERA_FIRMWARE,
    READ_CAMERA_REG,
    WRITE_CAMERA_REG,
 
    UNKNOWN_ACTION = 255
};
/**
* @brief The WriteCameraRegisterValue class is used for WriteCameraRegisterValue
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(WriteCameraRegisterValue)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    if(vendor_request.size() < 5u)
    {
        DIAG_LOG_E << "WriteCameraRegisterValue length is short" << vendor_request.size();
        return static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }

    std::vector<uint8_t> resp;

    const auto isSuccess = DiagCameraClient::getInstance().cameraDiagInfo(static_cast<uint8_t> (Request_Type::WRITE_CAMERA_REG),vendor_request, resp);

    if(!isSuccess)
    {
        DIAG_LOG_E << "WriteCameraRegisterValue failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        DIAG_LOG_D << "WriteCameraRegisterValue to successed";
    }

    return retCode;
}

/**
* @brief The ReadCameraRegisterValue class is used for ReadCameraRegisterValue
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL(ReadCameraRegisterValue)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    if(vendor_request.size() < 4u)
    {
        DIAG_LOG_E << "WriteCameraRegisterValue length is short" << vendor_request.size();
        return static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    
    std::vector<uint8_t> resp;

    const auto isSuccess = DiagCameraClient::getInstance().cameraDiagInfo(static_cast<uint8_t> (Request_Type::READ_CAMERA_REG),vendor_request,resp);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "[DiagCameraHandler] ReadCameraFirewareVersion size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(resp.begin(), resp.end());
        DIAG_LOG_D << "WriteCameraRegisterValue to successed";
    }

    return retCode;
}

/**
* @brief The ReadCameraFirewareVersion class is used for ReadCameraFirewareVersion
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL(ReadCameraFirewareVersion)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    
    if(vendor_request.empty())
    {
        DIAG_LOG_E << "[DiagCameraHandler] vendor_request is null ";
        return static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }

    std::vector<uint8_t> resp;

    const auto isSuccess = DiagCameraClient::getInstance().cameraDiagInfo(static_cast<uint8_t> (Request_Type::CAMERA_FIRMWARE),vendor_request,resp);
    
    if(!isSuccess)
    {
        DIAG_LOG_E << "[DiagCameraHandler] ReadCameraFirewareVersion Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(resp.begin(), resp.end());
        DIAG_LOG_D << "[DiagCameraHandler] ReadCameraFirewareVersion succeeded";
    }

    return retCode;
}

} //namespace Camera
} //namespace MDiag
} //namespace Diag
