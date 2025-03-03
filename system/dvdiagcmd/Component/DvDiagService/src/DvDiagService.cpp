/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */

#include "DvDiagService.hpp"

namespace rb
{
namespace vrte
{

/**
 * constructor
 *
 * @param f_instance - Service Instance ID
 */
ComDvDiagService::ComDvDiagService(const ara::com::InstanceIdentifier &f_instance)
    : skeleton::DvDiagCmdSkeleton(f_instance)
    , m_logger(ara::log::CreateLogger("DVDIAG", "ComDvDiagService SoftwareComponent", ara::log::LogLevel::kVerbose))
{
}

int32_t ComDvDiagService::Init()
{
    m_logger.LogInfo() << "ComDvDiagService::Init()";
#if 0
    const auto kDatabaseName = "DvDiagService";
    ara::core::InstanceSpecifier instSpec(kDatabaseName);
    auto result = ara::per::OpenKeyValueStorage(instSpec);
    if (!result)
    {
        auto ermsg = result.Error().Message();
        m_logger.LogError() << "Failed to create key-value-storage due to: "
                            << ermsg.data();

        return -1;
    }
    auto db = std::move(result).Value();

    float value{6.0f};
    auto res = db->GetValue<float>(test);
    if (!res)
    {
        m_logger.LogError() << "getValue(): Value cannot be got from DB:"
                            << res.Error().Message().data();
    }
    else
    {
        value = res.Value();
        m_logger.LogDebug() << "getValue(): Get Value of Key - " << test.data() << ": "
                            << value;
    }

    auto res1=db->SetValue(test, 0.6f);
    res = db->GetValue<float>(test);
    if (!res)
    {
        m_logger.LogError() << "getValue(): Value cannot be got from DB:"
                            << res.Error().Message().data();
    }
    else
    {
        value = res.Value();
        m_logger.LogDebug() << "getValue(): Get of Key - " << test.data() << ": "
                            << value;
    }
#endif
    this->OfferService();

    return 0;
}

// overrides the function of IComponentSwc-Interface
int32_t ComDvDiagService::Run()
{
    m_logger.LogInfo() << "[ComDvDiagService] Run(): Method called";

    //mEthernetUtils.Init();
    //mDisplayClient.InitDisplay();

    return 0;
}

// overrides the function of IComponentSwc-Interface
int32_t ComDvDiagService::Shutdown()
{
    m_logger.LogInfo() << "[ComDvDiagService] Shutdown(): Method called";

    this->StopOfferService();

    return 0;
}
#ifdef CAMERA_ENABLE
ara::core::Future<OutputSetLedState> ComDvDiagService::SetLedState(const LED_ID led_id, const STATE_OF_LED state)
{
    (void)(led_id);
    (void)(state);
    m_logger.LogInfo() << "SetLedState(): Method begin";
    ara::core::Promise<OutputSetLedState> promise;
    RESULT ret = mCameraClient.SetLedState(led_id, state);
    OutputSetLedState res;
    res.result =  ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputGetLedState> ComDvDiagService::GetLedState(const LED_ID led_id)
{
    (void)(led_id);
    m_logger.LogInfo() << "GetLedState(): Method begin";
    ara::core::Promise<OutputGetLedState> promise;
    STATE_OF_LED ret = mCameraClient.GetLedState(led_id);
    OutputGetLedState res;
    res.led_state = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputSlayCamera> ComDvDiagService::SlayCamera(void)
{
    m_logger.LogInfo() << "SlayCamera: Method begin";
    ara::core::Promise<OutputSlayCamera> promise;
    RESULT ret = mCameraClient.SlayCamera();
    OutputSlayCamera res;
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputSetCameraTestPattern> ComDvDiagService::SetCameraTestPattern(const CAMERA_ID camera_id, const TP_STATE state)
{
    (void)camera_id;
    (void)(state);
    m_logger.LogInfo() << "SetCameraTestPattern: Method begin";
    ara::core::Promise<OutputSetCameraTestPattern> promise;
    RESULT ret = mCameraClient.SetCameraTestPattern(camera_id, state);
    OutputSetCameraTestPattern res;
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputShowCameraOnDisplay> ComDvDiagService::ShowCameraOnDisplay(const CAMERA_ID camera_id, const DISPLAY_ID display_id)
{
    (void)(camera_id);
    (void)(display_id);
    m_logger.LogInfo() << "ShowCameraOnDisplay: Method begin";
    ara::core::Promise<OutputShowCameraOnDisplay> promise;
    OutputShowCameraOnDisplay res;
    RESULT ret = mCameraClient.ShowCameraOnDisplay(camera_id, display_id);
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputDumpCameraYuv> ComDvDiagService::DumpCameraYuv(const CAMERA_ID camera_id)
{
    (void)(camera_id);
    m_logger.LogInfo() << "DumpCameraYuv: Method begin";
    ara::core::Promise<OutputDumpCameraYuv> promise;
    OutputDumpCameraYuv res;
    RESULT ret = mCameraClient.DumpCameraYuv(camera_id);
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputPullCameraYuv> ComDvDiagService::PullCameraYuv(const string path, const string user_name, const string pass_word, const string sftp_ip, const uint32_t sftp_port)
{
    (void)(path);
    (void)(user_name);
    (void)(pass_word);
    (void)(sftp_ip);
    (void)(sftp_port);
    m_logger.LogInfo() << "PullCameraYuv: Method begin";
    ara::core::Promise<OutputPullCameraYuv> promise;
    OutputPullCameraYuv res;
    RESULT ret = mCameraClient.PullCameraYuv(path, user_name, pass_word, sftp_ip, sftp_port);
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputDeleteCameraYuv> ComDvDiagService::DeleteCameraYuv(void)
{
    m_logger.LogInfo() << "DeleteCameraYuv: Method begin";
    ara::core::Promise<OutputDeleteCameraYuv> promise;
    OutputDeleteCameraYuv res;
    RESULT ret = mCameraClient.DeleteCameraYuv();
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputCombineAllCamerasToDisplay> ComDvDiagService::CombineAllCamerasToDisplay(const DISPLAY_ID display_id)
{
    (void)(display_id);
    m_logger.LogInfo() << "CombineAllCamerasToDisplay: Method begin";
    ara::core::Promise<OutputCombineAllCamerasToDisplay> promise;
    OutputCombineAllCamerasToDisplay res;
    RESULT ret = mCameraClient.CombineAllCamerasToDisplay(display_id);
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputCombineCameraGroupToDisplay> ComDvDiagService::CombineCameraGroupToDisplay(const CAMERA_GROUP_ID camera_group_id, const DISPLAY_ID display_id)
{
    (void)(camera_group_id);
    (void)(display_id);
    m_logger.LogInfo() << "CombineCameraGroupToDisplay: Method begin";
    ara::core::Promise<OutputCombineCameraGroupToDisplay> promise;
    OutputCombineCameraGroupToDisplay res;
    RESULT ret = mCameraClient.CombineCameraGroupToDisplay(camera_group_id, display_id);
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputStopCameraPreview> ComDvDiagService::StopCameraPreview(void)
{
    m_logger.LogInfo() << "StopCameraPreview: Method begin";
    ara::core::Promise<OutputStopCameraPreview> promise;
    OutputStopCameraPreview res;
    RESULT ret = mCameraClient.StopCameraPreview();
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputRequestDumpResult> ComDvDiagService::RequestDumpResult(const CAMERA_ID camera_id)
{
    (void)(camera_id);
    m_logger.LogInfo() << "RequestDumpResult: Method begin";
    ara::core::Promise<OutputRequestDumpResult> promise;
    OutputRequestDumpResult res;
    DUMP_RESULT ret = mCameraClient.RequestDumpResult(camera_id);
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();

}

ara::core::Future<OutputGetPocStatus> ComDvDiagService::GetPocStatus(void)
{
    m_logger.LogInfo() << "GetPocStatus: Method begin";
    ara::core::Promise<OutputGetPocStatus> promise;
    OutputGetPocStatus res;
    PocStatus status = mCameraClient.GetPocStatus();
    res.poc = status;
    promise.set_value(res);
    return promise.get_future();
}

#else
ara::core::Future<OutputSetLedState> ComDvDiagService::SetLedState(const LED_ID led_id, const STATE_OF_LED state)
{
    (void)(led_id);
    (void)(state);
    ara::core::Promise<OutputSetLedState> promise;

    return promise.get_future();

}

ara::core::Future<OutputGetLedState> ComDvDiagService::GetLedState(const LED_ID led_id)
{
    (void)(led_id);
    ara::core::Promise<OutputGetLedState> promise;

    return promise.get_future();

}

ara::core::Future<OutputSlayCamera> ComDvDiagService::SlayCamera(void)
{
    ara::core::Promise<OutputSlayCamera> promise;

    return promise.get_future();

}

ara::core::Future<OutputSetCameraTestPattern> ComDvDiagService::SetCameraTestPattern(const CAMERA_ID camera_id, const TP_STATE state)
{
    (void)camera_id;
    (void)(state);
    ara::core::Promise<OutputSetCameraTestPattern> promise;

    return promise.get_future();

}

ara::core::Future<OutputShowCameraOnDisplay> ComDvDiagService::ShowCameraOnDisplay(const CAMERA_ID camera_id, const DISPLAY_ID display_id)
{
    (void)(camera_id);
    (void)(display_id);
    ara::core::Promise<OutputShowCameraOnDisplay> promise;

    return promise.get_future();

}

ara::core::Future<OutputDumpCameraYuv> ComDvDiagService::DumpCameraYuv(const CAMERA_ID camera_id)
{
    (void)(camera_id);
    ara::core::Promise<OutputDumpCameraYuv> promise;

    return promise.get_future();

}

ara::core::Future<OutputPullCameraYuv> ComDvDiagService::PullCameraYuv(const string path, const string user_name, const string pass_word, const string sftp_ip, const uint32_t sftp_port)
{
    (void)(path);
    (void)(user_name);
    (void)(pass_word);
    (void)(sftp_ip);
    (void)(sftp_port);
    ara::core::Promise<OutputPullCameraYuv> promise;

    return promise.get_future();

}

ara::core::Future<OutputDeleteCameraYuv> ComDvDiagService::DeleteCameraYuv(void)
{
    ara::core::Promise<OutputDeleteCameraYuv> promise;

    return promise.get_future();

}

ara::core::Future<OutputCombineAllCamerasToDisplay> ComDvDiagService::CombineAllCamerasToDisplay(const DISPLAY_ID display_id)
{
    (void)(display_id);
    ara::core::Promise<OutputCombineAllCamerasToDisplay> promise;

    return promise.get_future();

}

ara::core::Future<OutputCombineCameraGroupToDisplay> ComDvDiagService::CombineCameraGroupToDisplay(const CAMERA_GROUP_ID camera_group_id, const DISPLAY_ID display_id)
{
    (void)(camera_group_id);
    (void)(display_id);
    ara::core::Promise<OutputCombineCameraGroupToDisplay> promise;

    return promise.get_future();

}

ara::core::Future<OutputStopCameraPreview> ComDvDiagService::StopCameraPreview(void)
{
    ara::core::Promise<OutputStopCameraPreview> promise;

    return promise.get_future();

}

ara::core::Future<OutputRequestDumpResult> ComDvDiagService::RequestDumpResult(const CAMERA_ID camera_id)
{
    (void)(camera_id);
    ara::core::Promise<OutputRequestDumpResult> promise;

    return promise.get_future();


}

ara::core::Future<OutputGetPocStatus> ComDvDiagService::GetPocStatus(void)
{
    ara::core::Promise<OutputGetPocStatus> promise;

    return promise.get_future();

}



#endif

#ifdef DISPLAY_ENAVLE
ara::core::Future<OutputSetDisplayTestPattern> ComDvDiagService::SetDisplayTestPattern(const DISPLAY_ID display_id, const COLOR color, const TP_STATE state)
{
    (void)(display_id);
    (void)(color);
    (void)(state);
    m_logger.LogInfo() << "SetDisplayTestPattern: Method begin ";
    m_logger.LogInfo() << "SetDisplayTestPattern display_id: " << static_cast<uint32_t>(display_id);
    ara::core::Promise<OutputSetDisplayTestPattern> promise;
    OutputSetDisplayTestPattern res;
    RESULT ret = mDisplayClient.SetDisplayTestPattern(display_id, color, state);
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();

}
#else
ara::core::Future<OutputSetDisplayTestPattern> ComDvDiagService::SetDisplayTestPattern(const DISPLAY_ID display_id, const COLOR color, const TP_STATE state)
{
    (void)(display_id);
    (void)(color);
    (void)(state);
    ara::core::Promise<OutputSetDisplayTestPattern> promise;

    return promise.get_future();

}
#endif

#ifdef GNSS_ENAVLE
ara::core::Future<OutputGnssPpsinStatus> ComDvDiagService::GnssPpsinStatus(void)
{
    m_logger.LogInfo() << "GnssPpsinStatus: Method begin";
    ara::core::Promise<OutputGnssPpsinStatus> promise;
    OutputGnssPpsinStatus res;
    GnssPinResult ret = mGnssClient.GnssPpsinStatus();
    res.gnssPin = ret;
    promise.set_value(res);
    return promise.get_future();

}

ara::core::Future<OutputGnssAvailableSatellites> ComDvDiagService::GnssAvailableSatellites(void)
{
    m_logger.LogInfo() << "GnssAvailableSatellites: Method begin";
    ara::core::Promise<OutputGnssAvailableSatellites> promise;
    OutputGnssAvailableSatellites res;
    uint32_t ret = mGnssClient.GnssAvailableSatellites();
    res.quantities = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputGnssBand> ComDvDiagService::GnssBand(void)
{
    m_logger.LogInfo() << "GnssBand: Method begin";
    ara::core::Promise<OutputGnssBand> promise;
    OutputGnssBand res;
    uint32_t ret = mGnssClient.GnssBand();
    res.band = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputGnssPositionInfo> ComDvDiagService::GnssPositionInfo(void)
{
    m_logger.LogInfo() << "GnssPositionInfo: Method begin";
    ara::core::Promise<OutputGnssPositionInfo> promise;
    OutputGnssPositionInfo res;
    string ret = mGnssClient.GnssPositionInfo();
    res.info = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputGnssGyro> ComDvDiagService::GnssGyro(void)
{
    m_logger.LogInfo() << "GnssGyro: Method begin";
    ara::core::Promise<OutputGnssGyro> promise;
    OutputGnssGyro res;
    GnssGyroInfo ret = mGnssClient.GnssGyro();
    res.gyro = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputGnssAccele> ComDvDiagService::GnssAccele(void)
{
    m_logger.LogInfo() << "GnssAccele: Method begin";
    ara::core::Promise<OutputGnssAccele> promise;
    OutputGnssAccele res;
    GnssAcceleInfo ret = mGnssClient.GnssAccele();
    res.accele = ret;
    promise.set_value(res);
    return promise.get_future();
}
#else
ara::core::Future<OutputGnssPpsinStatus> ComDvDiagService::GnssPpsinStatus(void)
{
    ara::core::Promise<OutputGnssPpsinStatus> promise;

    return promise.get_future();

}

ara::core::Future<OutputGnssAvailableSatellites> ComDvDiagService::GnssAvailableSatellites(void)
{
    ara::core::Promise<OutputGnssAvailableSatellites> promise;

    return promise.get_future();

}

ara::core::Future<OutputGnssBand> ComDvDiagService::GnssBand(void)
{
    ara::core::Promise<OutputGnssBand> promise;

    return promise.get_future();

}

ara::core::Future<OutputGnssPositionInfo> ComDvDiagService::GnssPositionInfo(void)
{
    ara::core::Promise<OutputGnssPositionInfo> promise;

    return promise.get_future();

}

ara::core::Future<OutputGnssGyro> ComDvDiagService::GnssGyro(void)
{
    ara::core::Promise<OutputGnssGyro> promise;

    return promise.get_future();

}

ara::core::Future<OutputGnssAccele> ComDvDiagService::GnssAccele(void)
{
    ara::core::Promise<OutputGnssAccele> promise;

    return promise.get_future();

}

#endif

#ifdef HSM_ENABLE
ara::core::Future<OutputHsmStatus> ComDvDiagService::HsmStatus(void)
{
    m_logger.LogInfo() << "HsmStatus: Method begin";
    ara::core::Promise<OutputHsmStatus> promise;
    OutputHsmStatus res;
    uint8_t ret = mHsmClient.HsmStatus();
    res.status = ret;
    promise.set_value(res);
    return promise.get_future();
}
#else
ara::core::Future<OutputHsmStatus> ComDvDiagService::HsmStatus(void)
{
    ara::core::Promise<OutputHsmStatus> promise;

    return promise.get_future();

}

#endif

#ifdef ETH_ENABLE
ara::core::Future<OutputSetVlan69Ip> ComDvDiagService::SetVlan69Ip(const string ip)
{
    (void)(ip);
    m_logger.LogInfo() << "SetVlan69Ip: Method begin";
    ara::core::Promise<OutputSetVlan69Ip> promise;
    OutputSetVlan69Ip res;
    RESULT ret = mEthernetUtils.SetVlan69Ip(ip);
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}
#else
ara::core::Future<OutputSetVlan69Ip> ComDvDiagService::SetVlan69Ip(const string ip)
{
    (void)(ip);
    ara::core::Promise<OutputSetVlan69Ip> promise;

    return promise.get_future();

}

#endif

ara::core::Future<OutputSetCpuLoad> ComDvDiagService::SetCpuLoad(const LoadVector load)
{
    m_logger.LogInfo() << "SetCpuLoad: Method begin";
    ara::core::Promise<OutputSetCpuLoad> promise;
    OutputSetCpuLoad res;
    RESULT ret = mLoadUtils.SetCpuLoad(load);
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputStopCpuLoad> ComDvDiagService::StopCpuLoad(void)
{
    m_logger.LogInfo() << "StopCpuLoad: Method begin";
    ara::core::Promise<OutputStopCpuLoad> promise;
    OutputStopCpuLoad res;
    RESULT ret = mLoadUtils.StopCpu();
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputSetGpuLoad> ComDvDiagService::SetGpuLoad(const LOAD_LEVEL level)
{
    m_logger.LogInfo() << "SetGpuLoad: Method begin";
    ara::core::Promise<OutputSetGpuLoad> promise;
    OutputSetGpuLoad res;
    RESULT ret = mLoadUtils.SetGpuLoad(level);
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputStopGpuLoad> ComDvDiagService::StopGpuLoad(void)
{
    m_logger.LogInfo() << "StopGpuLoad: Method begin";
    ara::core::Promise<OutputStopGpuLoad> promise;
    OutputStopGpuLoad res;
    RESULT ret = mLoadUtils.StopGpu();
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputSetBpuLoad> ComDvDiagService::SetBpuLoad(const uint8_t input0)
{
    m_logger.LogInfo() << "SetBpuLoad: Method begin";
    ara::core::Promise<OutputSetBpuLoad> promise;
    OutputSetBpuLoad res;
    RESULT ret = mLoadUtils.SetBpuLoad(input0);
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputStopBpuLoad> ComDvDiagService::StopBpuLoad(void)
{
    m_logger.LogInfo() << "StopBpuLoad: Method begin";
    ara::core::Promise<OutputStopBpuLoad> promise;
    OutputStopBpuLoad res;
    RESULT ret = mLoadUtils.StopBpu();
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}


} /* namespace vrte */
} /* namespace rb */
