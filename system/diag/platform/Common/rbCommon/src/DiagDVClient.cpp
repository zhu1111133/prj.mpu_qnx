#include "DiagDVClient.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
/* PRQA S 2446 EOF #RB_DEVIATION_PJ-W3_qacpp_2446*/
/* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
/* PRQA S 3010 EOF #RB_DEVIATION_PJ-W3_qacpp_3010*/
/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287*/
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678*/

namespace diag {
namespace rbcommon {
namespace proxy {

using com::bosch::wave3::dvdiag::OutputSetLedState;
using com::bosch::wave3::dvdiag::OutputGetLedState;
using com::bosch::wave3::dvdiag::OutputSlayCamera;
using com::bosch::wave3::dvdiag::OutputSetCameraTestPattern;
using com::bosch::wave3::dvdiag::OutputShowCameraOnDisplay;
using com::bosch::wave3::dvdiag::OutputDumpCameraYuv;
using com::bosch::wave3::dvdiag::OutputPullCameraYuv;
using com::bosch::wave3::dvdiag::OutputDeleteCameraYuv;
using com::bosch::wave3::dvdiag::OutputCombineAllCamerasToDisplay;
using com::bosch::wave3::dvdiag::OutputCombineCameraGroupToDisplay;
using com::bosch::wave3::dvdiag::OutputStopCameraPreview;
using com::bosch::wave3::dvdiag::OutputRequestDumpResult;
using com::bosch::wave3::dvdiag::OutputSetDisplayTestPattern;
using com::bosch::wave3::dvdiag::OutputGnssPpsinStatus;
using com::bosch::wave3::dvdiag::OutputGnssAvailableSatellites;
using com::bosch::wave3::dvdiag::OutputGnssPositionInfo;
using com::bosch::wave3::dvdiag::OutputGnssBand;
using com::bosch::wave3::dvdiag::OutputGnssGyro;
using com::bosch::wave3::dvdiag::OutputGnssAccele;
using com::bosch::wave3::dvdiag::OutputHsmStatus;
using com::bosch::wave3::dvdiag::OutputSetVlan69Ip;
using com::bosch::wave3::dvdiag::OutputGetPocStatus;
using com::bosch::wave3::dvdiag::OutputSetCpuLoad;
using com::bosch::wave3::dvdiag::OutputStopCpuLoad;
using com::bosch::wave3::dvdiag::OutputSetGpuLoad;
using com::bosch::wave3::dvdiag::OutputStopGpuLoad;
using com::bosch::wave3::dvdiag::OutputSetBpuLoad;
using com::bosch::wave3::dvdiag::OutputStopBpuLoad;

std::unique_ptr<com::bosch::wave3::dvdiag::proxy::DvDiagCmdProxy> DiagDVClient::m_DvDiagCmd_Proxy = nullptr;

DiagDVClient::DiagDVClient() = default;

DiagDVClient::~DiagDVClient()
{
    if(m_DvDiagCmd_Proxy != nullptr)
    {
        m_DvDiagCmd_Proxy = nullptr;
    }
}

bool DiagDVClient::findAndSubscribeToDvDiagCmd() //PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    DIAG_LOG_I << "enter findAndSubscribeToDvDiagCmd";
    bool ret{false};

    if (m_DvDiagCmd_Proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("1");
        const auto serviceHandlesResult =
            com::bosch::wave3::dvdiag::proxy::DvDiagCmdProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (serviceHandles.size() > 0)
            {
                DIAG_LOG_I << "findAndSubscribeToDvDiagCmd(): Get proxy";
                m_DvDiagCmd_Proxy = std::make_unique<com::bosch::wave3::dvdiag::proxy::DvDiagCmdProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "findAndSubscribeToDvDiagCmd(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "findAndSubscribeToDvDiagCmd(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeToDvDiagCmd(): server has found, not need to find";
    }
    DIAG_LOG_I << "exit findAndSubscribeToDvDiagCmd";
    return ret;
}

bool DiagDVClient::SetLedState(STATE_OF_LED led_state, RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto setLedStateFuture = m_DvDiagCmd_Proxy->SetLedState(LED_ID::DMS, led_state);
    OutputSetLedState output{};
    if(getFutureResult(output, std::move(setLedStateFuture), 20000)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "SetLedState res: " << static_cast<uint8_t>(result);
        if (RESULT::SUCCESS == result)
        {
            isSuccess = true;
        }
        else
        {
            DIAG_LOG_E << "Write() SetLedState failed"; 
        }
    }
    else
    {
        DIAG_LOG_E << "Write() SetLedState failed";
    }

    return isSuccess;
}

bool DiagDVClient::GetLedState(STATE_OF_LED& led_state)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto ledStateFuture = m_DvDiagCmd_Proxy->GetLedState(LED_ID::DMS);
    OutputGetLedState output{};
    if(getFutureResult(output, std::move(ledStateFuture), 20000)) /*PRQA S 3228 ++*/
    {
        led_state = output.led_state;
        DIAG_LOG_D << "GetLedState res: " << static_cast<uint8_t>(led_state);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "GetLedState failed";
    }

    return isSuccess;
}

bool DiagDVClient::SlayCamera(RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto slayCameraFuture = m_DvDiagCmd_Proxy->SlayCamera();
    OutputSlayCamera output{};
    if(getFutureResult(output, std::move(slayCameraFuture), 20000))  /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "SlayCamera res: " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Read() SlayCamera failed";
    }

    return isSuccess;
}

bool DiagDVClient::SetCameraTestPattern(CAMERA_ID camera_id, TP_STATE state, RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto setCameraTestPatternFuture = m_DvDiagCmd_Proxy->SetCameraTestPattern(camera_id, state);
    OutputSetCameraTestPattern output{};
    if(getFutureResult(output, std::move(setCameraTestPatternFuture), 20000))  /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "DumpCameraInputPattern response : " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Start() SetCameraTestPattern failed";
    }

    return isSuccess;
}

bool DiagDVClient::ShowCameraOnDisplay(CAMERA_ID camera_id, DISPLAY_ID display_id , RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto showCameraFuture = m_DvDiagCmd_Proxy->ShowCameraOnDisplay(camera_id, display_id);
    OutputShowCameraOnDisplay output{};
    if(getFutureResult(output, std::move(showCameraFuture), 20000)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "ShowCameraOnDisplay res: " << static_cast<uint8_t>(result);
        isSuccess = true;    
    }
    else
    {
        DIAG_LOG_E << "Start() ShowCameraOnDisplay failed";
    }

    return isSuccess;
}

bool DiagDVClient::DumpCameraYuv(CAMERA_ID camera_id, RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto dvDumpCameraFuture = m_DvDiagCmd_Proxy->DumpCameraYuv(camera_id);
    OutputDumpCameraYuv output{};
    if(getFutureResult(output, std::move(dvDumpCameraFuture), 20000))   /*PRQA S 3228 ++*/
    {
        result = output.result;

        DIAG_LOG_D << "DumpCameraInputPattern set response : " << static_cast<uint8_t>(result);

        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Start() SetCameraTestPattern failed";
    }

    return isSuccess;
}

bool DiagDVClient::PullCameraYuv(string path , string user_name, string pass_word , string sftp_ip, uint32_t sftp_port, RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto pullDumpFuture = m_DvDiagCmd_Proxy->PullCameraYuv(std::move(path), std::move(user_name), std::move(pass_word), std::move(sftp_ip), sftp_port);
    OutputPullCameraYuv output{};
    if(getFutureResult(output, std::move(pullDumpFuture), 20000)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "DumpCameraInputPattern of res: " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Start() PullCameraYuv failed";
    }

    return isSuccess;
}

bool DiagDVClient::DeleteCameraYuv(RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto deleteDumpFuture = m_DvDiagCmd_Proxy->DeleteCameraYuv();
    OutputDeleteCameraYuv output{};
    if(getFutureResult(output, std::move(deleteDumpFuture), 20000))  /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "DeleteCameraDump of res: " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Start() DeleteCameraYuv failed";
    }

    return isSuccess;
}

bool DiagDVClient::CombineAllCamerasToDisplay(DISPLAY_ID display_id, RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find SetLedState";
        return isSuccess;
    }

    auto combineAllCameraFuture = m_DvDiagCmd_Proxy->CombineAllCamerasToDisplay(display_id);
    OutputCombineAllCamerasToDisplay output{};
    if(getFutureResult(output, std::move(combineAllCameraFuture), 20000)) /*PRQA S 3228 ++*/
    { 
        result = output.result;
        DIAG_LOG_D << "Start() CombineAllCamerasToDisplay result" << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Start() CombineAllCamerasToDisplay timeout";
    }

    return isSuccess;
}

bool DiagDVClient::CombineCameraGroupToDisplay(CAMERA_GROUP_ID camera_group_id, DISPLAY_ID display_id, RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto combineCameraGroupFuture = m_DvDiagCmd_Proxy->CombineCameraGroupToDisplay(camera_group_id, display_id);
    OutputCombineCameraGroupToDisplay output{};
    if(getFutureResult(output, std::move(combineCameraGroupFuture), 20000)) /*PRQA S 3228 ++*/
    {  
        result = output.result;
        DIAG_LOG_D << "Start() CombineCameraGroupToDisplay result" << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Start() CombineCameraGroupToDisplay timeout";
    }

    return isSuccess;
}

bool DiagDVClient::StopCameraPreview(RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto stopCameraFuture = m_DvDiagCmd_Proxy->StopCameraPreview();
    OutputStopCameraPreview output{};
    if(getFutureResult(output, std::move(stopCameraFuture), 20000))  /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "StopCameraPreview res: " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Stop() StopCameraPreview failed";
    }

    return isSuccess;
}

bool DiagDVClient::RequestDumpResult(CAMERA_ID camera_id, DUMP_RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto dvDumpResultFuture = m_DvDiagCmd_Proxy->RequestDumpResult(camera_id);
    OutputRequestDumpResult output{};
    if(getFutureResult(output, std::move(dvDumpResultFuture), 20000))  /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "RequestResults() RequestDumpResult res: " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "RequestResults() RequestDumpResult failed";
    }

    return isSuccess;
}

bool DiagDVClient::SetDisplayTestPattern(DISPLAY_ID display_id , COLOR color, TP_STATE state, RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto res = m_DvDiagCmd_Proxy->SetDisplayTestPattern(display_id, color, state);
    OutputSetDisplayTestPattern output{};
    if(getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "SetDisplayTestPattern res: " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "SetDisplayTestPattern failed";
    }

    return isSuccess;
}

bool DiagDVClient::GnssPpsinStatus(GnssPinResult& gnssPin)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }
    
    auto res = m_DvDiagCmd_Proxy->GnssPpsinStatus();
    OutputGnssPpsinStatus output{};
    if(getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        gnssPin = output.gnssPin;
        DIAG_LOG_D << "GnssPpsinStatus res: soc1_pps_in_3v3_gp28 = " << gnssPin.soc1_pps_in_3v3_gp28
                            << "soc2_pps_in_3v3_gp28 = " <<  gnssPin.soc2_pps_in_3v3_gp28;
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "GnssPpsinStatus() failed";
    }

    return isSuccess;
}

bool DiagDVClient::GnssAvailableSatellites(uint32_t& quantities)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto res = m_DvDiagCmd_Proxy->GnssAvailableSatellites();
    OutputGnssAvailableSatellites output{};
    if(getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        quantities = output.quantities ;
        DIAG_LOG_D << "GnssAvailableSatellites res: " << static_cast<uint8_t>(quantities);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "GnssAvailableSatellites failed.";
    }

    return isSuccess;
}

bool DiagDVClient::GnssPositionInfo(string& info)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto res = m_DvDiagCmd_Proxy->GnssPositionInfo();
    OutputGnssPositionInfo output{};
    if(getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        info = output.info;
        DIAG_LOG_D << "GnssPositionInfo res: " << info;
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "GnssPositionInfo failed.";
    }

    return isSuccess;
}

bool DiagDVClient::GnssBand(std::vector<uint8_t>& band)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto future = m_DvDiagCmd_Proxy->GnssBand(); 
    OutputGnssBand output{};
    if(getFutureResult(output, std::move(future), 20000)) /*PRQA S 3228 ++*/
    {
        band.push_back(static_cast<uint8_t>(output.band >> 24) & 0xffu);
        band.push_back(static_cast<uint8_t>(output.band >> 16) & 0xffu);
        band.push_back(static_cast<uint8_t>(output.band >> 8) & 0xffu);
        band.push_back(static_cast<uint8_t>(output.band) & 0xffu);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "GnssPositionInfo failed.";
    }
    return isSuccess;
}

bool DiagDVClient::GnssGyro(GnssGyroInfo& gyro)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto gyroInfoRes = m_DvDiagCmd_Proxy->GnssGyro();
    OutputGnssGyro output{};
    if(getFutureResult(output, std::move(gyroInfoRes), 20000)) /*PRQA S 3228 ++*/
    {
        gyro = output.gyro;
        DIAG_LOG_D  << "GnssGyro res gyro x: " << gyro.x
                    << "GnssGyro res gyro y:" << gyro.y
                    << "GnssGyro res gyro z:" << gyro.z;
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "GnssGyro failed.";
    }

    return isSuccess;
}

bool DiagDVClient::GnssAccele(GnssAcceleInfo& accele)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto accInfoRes = m_DvDiagCmd_Proxy->GnssAccele();
    OutputGnssAccele output{};
    if(getFutureResult(output, std::move(accInfoRes), 20000)) /*PRQA S 3228 ++*/
    {
        accele = output.accele;
        DIAG_LOG_D  << "GnssAccele res accele x: " << accele.x
                    << "GnssAccele res accele y:" << accele.y
                    << "GnssAccele res accele z:" << accele.z;
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "GnssAccele failed.";
    }

    return isSuccess;
}

bool DiagDVClient::HsmStatus(uint8_t& status)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto res = m_DvDiagCmd_Proxy->HsmStatus();
    OutputHsmStatus output{};
    if(getFutureResult(output, std::move(res), 200000))
    {
        status = output.status;
        DIAG_LOG_D << "HSM Status is :" << status;
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "HSM Status failed";
    }

    return isSuccess;
}

bool DiagDVClient::SetVlan69Ip(string ip, RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto res = m_DvDiagCmd_Proxy->SetVlan69Ip(std::move(ip));
    OutputSetVlan69Ip output{};
    if(getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "SetVlan69Ip res " << static_cast<uint8_t>(result);
        if (RESULT::SUCCESS == result)
        {
            DIAG_LOG_I << "Set Vlan69 Ip Success";
            isSuccess = true;
        }
        else
        {
            DIAG_LOG_E << "set Vlan69 Ip Failed";
        }
    }
    else
    {
        DIAG_LOG_E << "set Vlan69 Ip Failed";
    }

    return isSuccess;
}
bool DiagDVClient::GetPocStatus(PocStatus& poc)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto dvPocStatusFuture = m_DvDiagCmd_Proxy->GetPocStatus();
    OutputGetPocStatus output{};
    if(getFutureResult(output, std::move(dvPocStatusFuture), 20000)) /*PRQA S 3228 ++*/
    {
        poc = output.poc;
        DIAG_LOG_D << "GetPocStatus res: " << static_cast<uint8_t>(poc.CAM_PWR_POC01)
                                                    << static_cast<uint8_t>(poc.CAM_PWR_POC02)
                                                    << static_cast<uint8_t>(poc.CAM_PWR_POC03)
                                                    << static_cast<uint8_t>(poc.CAM_PWR_POC04)
                                                    << static_cast<uint8_t>(poc.CAM_PWR_POC05)
                                                    << static_cast<uint8_t>(poc.CAM_PWR_POC06)
                                                    << static_cast<uint8_t>(poc.CAM_PWR_POC07)
                                                    << static_cast<uint8_t>(poc.CAM_PWR_POC08)
                                                    << static_cast<uint8_t>(poc.CAM_PWR_POC09)
                                                    << static_cast<uint8_t>(poc.CAM_PWR_POC10)
                                                    << static_cast<uint8_t>(poc.CAM_PWR_POC11)
                                                    << static_cast<uint8_t>(poc.CAM_PWR_POC12)
                                                    << static_cast<uint8_t>(poc.CAM_PWR_POC13);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "DV QueryPocStatus failed";
    }

    return isSuccess;
}

bool DiagDVClient::SetCpuLoad(LoadVector load, RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto setCpuLoadFuture = m_DvDiagCmd_Proxy->SetCpuLoad(std::move(load));
    OutputSetCpuLoad output{};
    if(getFutureResult(output, std::move(setCpuLoadFuture), 20000)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "SetCpuLoad res: " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "SetCpuLoad timeout";
    }

    return isSuccess;
}
bool DiagDVClient::StopCpuLoad(RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto stopCpuLoadFuture = m_DvDiagCmd_Proxy->StopCpuLoad();
    OutputStopCpuLoad output{};
    if(getFutureResult(output, std::move(stopCpuLoadFuture), 20000)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "Stop() StopCpuLoad res: " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Stop() StopCpuLoad timeout";
    }

    return isSuccess;
}

bool DiagDVClient::SetGpuLoad(LOAD_LEVEL load, RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto setGpuLoadFuture = m_DvDiagCmd_Proxy->SetGpuLoad(load);
    OutputSetGpuLoad output{};
    if(getFutureResult(output, std::move(setGpuLoadFuture), 20000)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "SetGpuLoad res: " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "SetGpuLoad timeout";
    }

    return isSuccess;
}
bool DiagDVClient::StopGpuLoad(RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto stopGpuLoadFuture = m_DvDiagCmd_Proxy->StopGpuLoad();
    OutputStopGpuLoad output{};
    if(getFutureResult(output, std::move(stopGpuLoadFuture), 20000)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "Stop() StopGpuLoad res: " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Stop() StopGpuLoad timeout";
    }

    return isSuccess;
}

bool DiagDVClient::SetBpuLoad(uint8_t load, RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto setBpuLoadFuture = m_DvDiagCmd_Proxy->SetBpuLoad(load);
    OutputSetBpuLoad output{};
    if(getFutureResult(output, std::move(setBpuLoadFuture), 20000)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "SetBpuLoad res: " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "SetBpuLoad timeout";
    }

    return isSuccess;
}
bool DiagDVClient::StopBpuLoad(RESULT& result)
{
    bool isSuccess{false};

    if(!findAndSubscribeToDvDiagCmd())
    {
        DIAG_LOG_E << "[DiagDVClient] could not find Dv interface";
        return isSuccess;
    }

    auto stopBpuLoadFuture = m_DvDiagCmd_Proxy->StopBpuLoad();
    OutputStopBpuLoad output{};
    if(getFutureResult(output, std::move(stopBpuLoadFuture), 20000)) /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "Stop() StopBpuLoad res: " << static_cast<uint8_t>(result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Stop() StopBpuLoad timeout";
    }

    return isSuccess;
}

} // namespace proxy
} // namespace rbcommon
} // namespace diag
