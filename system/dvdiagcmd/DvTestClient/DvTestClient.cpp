#include "DvTestClient.hpp"
DvTestClient::DvTestClient()
    :myLogger { ara::log::CreateLogger("DVDIAG", "PROC_EXEC_DvTestClient",
                                       ara::log::LogLevel::kVerbose) }
{
    // initialize m_DvTest_Proxy, if it hasn't been done before
    if (m_DvTest_Proxy == nullptr)
    {
        myLogger.LogInfo() << "[DvTestClient]: Create instance";
        ara::com::InstanceIdentifier l_instance("1");

        /* The required service might not  have been offered by the application
        running on another domain, the while loop is busy waiting for Find Service
        to return a handle.
        */
        myLogger.LogInfo() << "[DvTestClient]: FindService---";
        auto serviceHandlesResult = proxy::DvDiagCmdProxy::FindService(l_instance);
        while (!serviceHandlesResult.HasValue())
        {
            myLogger.LogInfo() << "[DvTestClient]:Busy waiting for find Service";
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
            serviceHandlesResult = proxy::DvDiagCmdProxy::FindService(l_instance);
        }
        myLogger.LogInfo() << "[DvTestClient]: Create m_DvTest_Proxy";
        auto serviceHandles = serviceHandlesResult.Value();
        if (0 != serviceHandles.size())
        {
            m_DvTest_Proxy = std::unique_ptr<proxy::DvDiagCmdProxy>(
                                 new proxy::DvDiagCmdProxy(serviceHandles[0U]));
        } else
        {
            myLogger.LogInfo() << "[DvTestClient]: can not get m_DvTest_Proxy";
        }
    }
}

uint8_t DvTestClient::SetLedState(const LED_ID led_id, const STATE_OF_LED state)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->SetLedState(led_id, state);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] SetLedState():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);

}

uint8_t DvTestClient::GetLedState(const LED_ID led_id)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->GetLedState(led_id);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] GetLedState():result:"
                       << static_cast<uint8_t>(res.led_state);
    return static_cast<uint8_t>(res.led_state);

}

uint8_t DvTestClient::SlayCamera()
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->SlayCamera();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] SlayCamera():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::SetCameraTestPattern(const CAMERA_ID camera_id, const TP_STATE state)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->SetCameraTestPattern(camera_id, state);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] SetCameraTestPattern():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::ShowCameraOnDisplay(const CAMERA_ID camera_id, const DISPLAY_ID display_id)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->ShowCameraOnDisplay(camera_id, display_id);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] ShowCameraOnDisplay():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::DumpCameraYuv(const CAMERA_ID camera_id)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->DumpCameraYuv(camera_id);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] DumpCameraYuv():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::PullCameraYuv(const string path, const string user_name, const string pass_word, const string sftp_ip, const uint32_t sftp_port)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->PullCameraYuv(path, user_name, pass_word, sftp_ip, sftp_port);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] PullCameraYuv():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::DeleteCameraYuv()
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->DeleteCameraYuv();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] DeleteCameraYuv():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::CombineAllCamerasToDisplay(const DISPLAY_ID display_id)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->CombineAllCamerasToDisplay(display_id);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] CombineAllCamerasToDisplay():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::CombineCameraGroupToDisplay(const CAMERA_GROUP_ID camera_group_id, const DISPLAY_ID display_id)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->CombineCameraGroupToDisplay(camera_group_id, display_id);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] CombineCameraGroupToDisplay():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::StopCameraPreview(void)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->StopCameraPreview();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] StopCameraPreview():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::SetCpuLoad(const LoadVector load)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->SetCpuLoad(load);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] SetCpuLoad():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::SetBpuLoad(const uint8_t level)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->SetBpuLoad(level);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] SetBpuLoad():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::SetGpuLoad(const LOAD_LEVEL load)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->SetGpuLoad(load);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] SetGpuLoad():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::StopCpuLoad(void)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->StopCpuLoad();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] StopCpuLoad():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::StopGpuLoad(void)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->StopGpuLoad();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] StopGpuLoad():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::StopBpuLoad(void)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->StopBpuLoad();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] StopBpuLoad():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
}

uint8_t DvTestClient::SetDisplayTestPattern(const DISPLAY_ID display_id, const COLOR color, const TP_STATE state)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->SetDisplayTestPattern(display_id, color, state);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] SetDisplayTestPattern():result:"
                       << static_cast<uint8_t>(res.result);
    return static_cast<uint8_t>(res.result);
    return 0;
}

uint8_t DvTestClient::GnssPpsinStatus()
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->GnssPpsinStatus();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] GnssPpsinStatus():soc1_pps_in_3v3_gp28:"
                       << static_cast<uint8_t>(res.gnssPin.soc1_pps_in_3v3_gp28);
    myLogger.LogInfo() << "[DvTestClient] GnssPpsinStatus():soc2_pps_in_3v3_gp28:"
                       << static_cast<uint8_t>(res.gnssPin.soc2_pps_in_3v3_gp28);

    return 0;
}
uint32_t DvTestClient::GnssAvailableSatellites()
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->GnssAvailableSatellites();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] GnssAvailableSatellites():quantities:"
                       << static_cast<uint32_t>(res.quantities);
    return static_cast<uint32_t>(res.quantities);
}

uint32_t DvTestClient::GnssBand(void)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->GnssBand();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] GnssBand():band:"
                       << static_cast<uint32_t>(res.band);
    return static_cast<uint32_t>(res.band);
}

string DvTestClient::GnssPositionInfo(void)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return to_string(1);
    }
    auto result_req = m_DvTest_Proxy->GnssPositionInfo();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] GnssPositionInfo():info:"
                       << static_cast<string>(res.info);
    return static_cast<string>(res.info);
}

uint8_t DvTestClient::GnssGyro(void)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->GnssGyro();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] GnssXGyro():x:"
                       << static_cast<float>(res.gyro.x);

    myLogger.LogInfo() << "[DvTestClient] GnssXGyro():y:"
                       << static_cast<float>(res.gyro.y);

    myLogger.LogInfo() << "[DvTestClient] GnssXGyro():z:"
                       << static_cast<float>(res.gyro.z);

    return 0;
}

uint8_t DvTestClient::GnssAccele(void)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->GnssAccele();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] GnssAccele():x:"
                       << static_cast<float>(res.accele.x);

    myLogger.LogInfo() << "[DvTestClient] GnssAccele():y:"
                       << static_cast<float>(res.accele.y);

    myLogger.LogInfo() << "[DvTestClient] GnssAccele():z:"
                       << static_cast<float>(res.accele.z);
    return 0;
}

uint32_t DvTestClient::HsmStatus(void)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->HsmStatus();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] HsmStatus():status:"
                       << static_cast<uint32_t>(res.status);
    return static_cast<uint32_t>(res.status);
}

uint32_t DvTestClient::RequestDumpResult(const CAMERA_ID camera_id)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->RequestDumpResult(camera_id);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] RequestDumpResult():result:"
                       << static_cast<uint32_t>(res.result);
    return static_cast<uint32_t>(res.result);
}


uint32_t DvTestClient::SetVlan69Ip(const string ip)
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->SetVlan69Ip(ip);
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] SetVlan69Ip():result:"
                       << static_cast<uint32_t>(res.result);
    return static_cast<uint32_t>(res.result);
}

uint32_t DvTestClient::GetPocStatus()
{
    if(m_DvTest_Proxy == nullptr)
    {
        return 1;
    }
    auto result_req = m_DvTest_Proxy->GetPocStatus();
    auto res = result_req.get();
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC01:"
                       << res.poc.CAM_PWR_POC01;
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC02:"
                       << res.poc.CAM_PWR_POC02;
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC03:"
                       << res.poc.CAM_PWR_POC03;
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC04:"
                       << res.poc.CAM_PWR_POC04;
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC05:"
                       << res.poc.CAM_PWR_POC05;
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC06:"
                       << res.poc.CAM_PWR_POC06;
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC07:"
                       << res.poc.CAM_PWR_POC07;
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC08:"
                       << res.poc.CAM_PWR_POC08;
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC09:"
                       << res.poc.CAM_PWR_POC09;
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC10:"
                       << res.poc.CAM_PWR_POC10;
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC11:"
                       << res.poc.CAM_PWR_POC11;
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC12:"
                       << res.poc.CAM_PWR_POC12;
    myLogger.LogInfo() << "[DvTestClient] GetPocStatus():CAM_PWR_POC13:"
                       << res.poc.CAM_PWR_POC13;

    return 0;
}
