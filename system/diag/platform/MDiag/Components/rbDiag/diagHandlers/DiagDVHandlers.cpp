#include "DiagLog.h"
#include "DiagDVHandlers.h"
#include "DiagDVClient.h"
#include "DiagComGatewayClient.h"
#include "DiagPDCameraClient.h"
#include "DiagType.h"
#include "DiagUtilities.h"
namespace Diag{
namespace MDiag{
namespace Dv{

using diag::rbcommon::proxy::DiagDVClient;
using diag::rbcommon::proxy::DiagComGatewayClient;
using diag::rbcommon::proxy::DiagPDCameraClient;
/**
* @brief The EnableCameraDmsLed class is used for EnableCameraDmsLed
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(EnableCameraDmsLed)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    if (vendor_request.size() < 1)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagDVHandlers] EnableCameraDmsLed failed for vendor_request invalid :size() < 1 ";
        return retCode;
    }

    const STATE_OF_LED led_state = static_cast<STATE_OF_LED>(vendor_request[0]);
    RESULT result = RESULT::SUCCESS;
    const auto isSuccess = DiagDVClient::getInstance().SetLedState(led_state, result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "EnableCameraDmsLed failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "EnableCameraDmsLed to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    }

    return retCode;
}

/**
* @brief The SetDutIpAddress class is used for SetDutIpAddress
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(SetDutIpAddress)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    const std::string ip(vendor_request.begin(), vendor_request.end());

    RESULT result = RESULT::SUCCESS;

    const auto isSuccess = DiagDVClient::getInstance().SetVlan69Ip(ip, result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "SetDutIpAddress failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);

    }
    else
    {
        DIAG_LOG_D << "SetDutIpAddress to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadGPSInfo)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    uint32_t quantities = 0u;
    
    const auto isSuccess = DiagDVClient::getInstance().GnssAvailableSatellites(quantities);

    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadGPSInfo failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "ReadGPSInfo to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back((static_cast<uint8_t>(quantities)) & 0xffu); //PRQA S 3010 #RB_DEVIATION_PJ-W3_qacpp_3010
        vendor_response.push_back(0xFF);
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadGPSLocalStatus)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    string info;

    const auto isSuccess = DiagDVClient::getInstance().GnssPositionInfo(info);

    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadGPSLocalStatus failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "ReadGPSLocalStatus to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.assign(info.begin(), info.end());
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadGPSGyroStatus)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    std::vector<uint8_t> resp;

    const auto isSuccess = DiagComGatewayClient::getInstance().getImuInfo(resp);

    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadGPSGyroStatus failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.assign(resp.begin(), resp.end());
        DIAG_LOG_D << "ReadGPSGyroStatus to successed";
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadGNSSReceiverStatus)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    std::vector<uint8_t> resp;

    const auto isSuccess = DiagComGatewayClient::getInstance().getGnssInfo(resp);

    if(!isSuccess)
    {
        DIAG_LOG_E << "Read GNSS infofailed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.assign(resp.begin(), resp.end());
        DIAG_LOG_D << "Read GNSS info successed";
#ifdef jetour_qnx       
        std::vector<uint8_t> lbandresp;
        const auto isSuccess = DiagComGatewayClient::getInstance().getGnssLBandInfo(lbandresp);

        if(!isSuccess)
        {
            DIAG_LOG_E << "Read LBand infofailed";
            if(lbandresp.empty())
            {
                lbandresp.assign(1,0);
            }
            vendor_response.insert(vendor_response.end(), lbandresp.cbegin(), lbandresp.cend());
        }
        else
        {
            std::ignore = vendor_response.insert(vendor_response.end(), lbandresp.cbegin(), lbandresp.cend());
            DIAG_LOG_D << "Read LBand successed";
        }

        std::vector<uint8_t> medata;
        const auto ret = DiagComGatewayClient::getInstance().getGnssMEDataInfo(medata);

        if(!ret)
        {
            DIAG_LOG_E << "Read getGnssMEDataInfo infofailed";
            if(medata.empty())
            {
                medata.assign(4,0);
            }
            vendor_response.insert(vendor_response.end(), medata.cbegin(), medata.cend());
        }
        else
        {
            std::ignore = vendor_response.insert(vendor_response.end(), medata.cbegin(), medata.cend());
            DIAG_LOG_D << "Read LBand successed";
        }
#else
        vendor_response.push_back(0);
#endif
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadSecurityChipStatus)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    uint8_t status = 0u;

    const auto isSuccess = DiagDVClient::getInstance().HsmStatus(status);

    if(!isSuccess)
    {
        DIAG_LOG_E << "ReadSecurityChipStatus failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "ReadSecurityChipStatus to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(status);
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(KillCameraUpperService)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    RESULT result = RESULT::SUCCESS;

    const auto isSuccess = DiagDVClient::getInstance().SlayCamera(result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "KillCameraUpperService failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "KillCameraUpperService to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartCameraTestPattern)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    if (vendor_request.size() < 1)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagDVHandlers] StartCameraTestPattern failed for vendor_request invalid :size() < 1 ";
        return retCode;
    }

    RESULT result = RESULT::SUCCESS;
    const CAMERA_ID camera_id = static_cast<CAMERA_ID>(vendor_request[0]);

    const auto isSuccess = DiagDVClient::getInstance().SetCameraTestPattern(camera_id, TP_STATE::TP_ENABLE, result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StartCameraTestPattern failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StartCameraTestPattern to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StopCameraTestPattern)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    if (vendor_request.size() < 1)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagDVHandlers] StopCameraTestPattern failed for vendor_request invalid :size() < 1 ";
        return retCode;
    }

    RESULT result = RESULT::SUCCESS;
    const CAMERA_ID camera_id = static_cast<CAMERA_ID>(vendor_request[0]);

    const auto isSuccess = DiagDVClient::getInstance().SetCameraTestPattern(camera_id, TP_STATE::TP_DISABLE, result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StopCameraTestPattern failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StopCameraTestPattern to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartRouteCameraToDisplay)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    if (vendor_request.size() < 2)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagDVHandlers] StartRouteCameraToDisplay failed for vendor_request invalid :size() < 2 ";
        return retCode;
    }

    RESULT result = RESULT::SUCCESS;
    const CAMERA_ID camera_id = static_cast<CAMERA_ID>(vendor_request[0]);
    const DISPLAY_ID display_id = static_cast<DISPLAY_ID>(vendor_request[1]);

    const auto isSuccess = DiagDVClient::getInstance().ShowCameraOnDisplay(camera_id, display_id, result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StartRouteCameraToDisplay failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StartRouteCameraToDisplay to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StopRouteCameraToDisplay)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    RESULT result = RESULT::SUCCESS;

    const auto isSuccess = DiagDVClient::getInstance().StopCameraPreview(result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StopRouteCameraToDisplay failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StopCameraTestPattern to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartRouteCameraGroupToDisplay)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    if (vendor_request.size() < 2)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagDVHandlers] StartRouteCameraGroupToDisplay failed for vendor_request invalid :size() < 2 ";
        return retCode;
    }

    RESULT result = RESULT::SUCCESS;
    const CAMERA_GROUP_ID camera_group_id = static_cast<CAMERA_GROUP_ID>(vendor_request[0]);
    const DISPLAY_ID display_id = static_cast<DISPLAY_ID>(vendor_request[1]);

    const auto isSuccess = DiagDVClient::getInstance().CombineCameraGroupToDisplay(camera_group_id, display_id, result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StartRouteCameraGroupToDisplay failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StartRouteCameraGroupToDisplay to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StopRouteCameraGroupToDisplay)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    RESULT result = RESULT::SUCCESS;

    const auto isSuccess = DiagDVClient::getInstance().StopCameraPreview(result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StopRouteCameraGroupToDisplay failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StopRouteCameraGroupToDisplay to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartDisplayColorBar)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    if (vendor_request.size() < 2)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagDVHandlers] StartDisplayColorBar failed for vendor_request invalid :size() < 2 ";
        return retCode;
    }

    RESULT result = RESULT::SUCCESS;
    const DISPLAY_ID display_id = static_cast<DISPLAY_ID>(vendor_request[0]);
    const COLOR color = static_cast<COLOR>(vendor_request[1]);

    const auto isSuccess = DiagDVClient::getInstance().SetDisplayTestPattern(display_id, color, TP_STATE::TP_ENABLE, result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StartDisplayColorBar failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StartDisplayColorBar to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StopDisplayColorBar)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    RESULT result = RESULT::SUCCESS;

    const auto isSuccess = DiagDVClient::getInstance().SetDisplayTestPattern(DISPLAY_ID::DISPLAY_ID_0, COLOR::RED, TP_STATE::TP_DISABLE,result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StopDisplayColorBar failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StopDisplayColorBar to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartDumpCameraInputPattern)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    if (vendor_request.size() < 1)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagDVHandlers] StartDumpCameraInputPattern failed for vendor_request invalid :size() < 1 ";
        return retCode;
    }

    RESULT result = RESULT::SUCCESS;
    const CAMERA_ID camera_id = static_cast<CAMERA_ID>(vendor_request[0]);

    const auto isSuccess = DiagDVClient::getInstance().DumpCameraYuv(camera_id, result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StartDumpCameraInputPattern failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StartDumpCameraInputPattern to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(RequestDumpCameraInputPatternResult)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    if (vendor_request.size() < 1)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagDVHandlers] RequestDumpCameraInputPatternResult failed for vendor_request invalid :size() < 1 ";
        return retCode;
    }

    DUMP_RESULT result = DUMP_RESULT::FINISH;
    const CAMERA_ID camera_id = static_cast<CAMERA_ID>(vendor_request[0]);

    const auto isSuccess = DiagDVClient::getInstance().RequestDumpResult(camera_id,result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "RequestDumpCameraInputPatternResult failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "RequestDumpCameraInputPatternResult to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartPullDumpCameraInputPattern)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    RESULT result = RESULT::SUCCESS;
    string path;
    string user_name;
    string pass_word;
    string sftp_ip;
    uint32_t sftp_port = 0u;

    if (vendor_request.size() < 61)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagDVHandlers] StartPullDumpCameraInputPattern failed for vendor_request invalid :size() < 61 ";
        return retCode;
    }

    std::ignore = path.assign(reinterpret_cast<const char*>(&vendor_request[0]), 20);         // path
    std::ignore = user_name.assign(reinterpret_cast<const char*>(&vendor_request[20]), 10);   // usrname
    std::ignore = pass_word.assign(reinterpret_cast<const char*>(&vendor_request[30]), 10);   // password
    std::ignore = sftp_ip.assign(reinterpret_cast<const char*>(&vendor_request[40]), 20);     // sftpip
    sftp_port = static_cast<uint32_t>(vendor_request[60]);                      // port

    const auto isSuccess = DiagDVClient::getInstance().PullCameraYuv(std::move(path), std::move(user_name), std::move(pass_word), std::move(sftp_ip), sftp_port, result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StartPullDumpCameraInputPattern failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StartPullDumpCameraInputPattern to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StartDelPullDumpCameraInputPattern)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    RESULT result = RESULT::SUCCESS;

    const auto isSuccess = DiagDVClient::getInstance().DeleteCameraYuv(result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StartDelPullDumpCameraInputPattern failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StartDelPullDumpCameraInputPattern to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadCameraFrameCheckResult)
{
    DIAG_LOG_E << "[DiagPDCameraHandlers] ReadCameraFrameCheckResult enter";
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    std::vector<CAMERA_TEST_RESULT> resultVec{};
    std::vector<uint8_t> result_temp{};
    DiagPDCameraClient::getInstance().GetFrameLostInfo(resultVec);
    for (const CAMERA_TEST_RESULT& result : resultVec)
    {
        result_temp.push_back(static_cast<uint8_t>(result));
    }
    DIAG_LOG_D << "[DiagPDCameraHandlers] GetFrameLostInfo result is " << Diag::bin2hexstr(result_temp, true);
    vendor_response.assign(result_temp.begin(), result_temp.end());

    resultVec.clear();
    result_temp.clear();
    DiagPDCameraClient::getInstance().GetFrameRateInfo(resultVec);
    for (const CAMERA_TEST_RESULT& result : resultVec)
    {
        result_temp.push_back(static_cast<uint8_t>(result));
    }
    DIAG_LOG_D << "[DiagPDCameraHandlers] GetFrameRateInfo result is " << Diag::bin2hexstr(result_temp, true);
    vendor_response.insert(vendor_response.end(), result_temp.begin(), result_temp.end());
    retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartGPUStressTest)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    if (vendor_request.size() < 1)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagDVHandlers] StartGPUStressTest failed for vendor_request invalid :size() < 1 ";
        return retCode;
    }

    if(vendor_request[0] > static_cast<uint8_t>(LOAD_LEVEL::LOAD_LEVEL_MAX))
    {
        DIAG_LOG_E << "StartGPUStressTest failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    RESULT result = RESULT::SUCCESS;

    const LOAD_LEVEL load = static_cast<LOAD_LEVEL>(vendor_request[0]);

    const auto isSuccess = DiagDVClient::getInstance().SetGpuLoad(load, result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StartGPUStressTest failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StartGPUStressTest to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StopGPUStressTest)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    RESULT result = RESULT::SUCCESS;

    const auto isSuccess = DiagDVClient::getInstance().StopGpuLoad(result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StopGPUStressTest failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StopGPUStressTest to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartCPUStressTest)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    RESULT result = RESULT::SUCCESS;
    LoadVector load;

    for (const auto& value : vendor_request)
    {
        if (value < static_cast<uint8_t>(LOAD_LEVEL::LOAD_LEVEL_MAX))
        {
            load.push_back(static_cast<LOAD_LEVEL>(value));     /*PRQA S 4899 # RB_DEVIATION_PJ-W3_qac_4899*/
        }
        else
        {
            DIAG_LOG_E << "Start() value outOfRange is " << value;
            retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
            return retCode;
        }
    }

    const auto isSuccess = DiagDVClient::getInstance().SetCpuLoad(std::move(load), result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StartCPUStressTest failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StartCPUStressTest to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StopCPUStressTest)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    RESULT result = RESULT::SUCCESS;

    const auto isSuccess = DiagDVClient::getInstance().StopCpuLoad(result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StopCPUStressTest failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StopCPUStressTest to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartBPUStressTest)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    if (vendor_request.size() < 1)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagDVHandlers] StartBPUStressTest failed for vendor_request invalid :size() < 1 ";
        return retCode;
    }

    RESULT result = RESULT::SUCCESS;

    const auto isSuccess = DiagDVClient::getInstance().SetBpuLoad(vendor_request[0], result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StartBPUStressTest failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StartBPUStressTest to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StopBPUStressTest)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    RESULT result = RESULT::SUCCESS;

    const auto isSuccess = DiagDVClient::getInstance().StopBpuLoad(result);

    if(!isSuccess)
    {
        DIAG_LOG_E << "StopBPUStressTest failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "StopBPUStressTest to succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        vendor_response.push_back(static_cast<uint8_t>(result));
    }

    return retCode;
}

} //namespace Dv
} //namespace MDiag
} //namespace Diag
