#ifndef DIAGDVCLIENT_H_
#define DIAGDVCLIENT_H_
#include "com/bosch/wave3/dvdiag/dvdiagcmd_proxy.h"
namespace diag {
namespace rbcommon {
namespace proxy {

class DiagDVClient
{
private:
    static std::unique_ptr<com::bosch::wave3::dvdiag::proxy::DvDiagCmdProxy> m_DvDiagCmd_Proxy;
    DiagDVClient();
    ~DiagDVClient();
    DiagDVClient(const DiagDVClient& copy) = delete;
    DiagDVClient& operator=(const DiagDVClient& assign) = delete;
    bool findAndSubscribeToDvDiagCmd();

public:    
    static DiagDVClient& getInstance()
    {
        static DiagDVClient instance;
        return instance;
    }

    bool SetLedState(STATE_OF_LED led_state, RESULT& result);
    bool GetLedState(STATE_OF_LED& led_state);

    bool SlayCamera(RESULT& result);
    bool SetCameraTestPattern(CAMERA_ID camera_id, TP_STATE state, RESULT& result);
    bool ShowCameraOnDisplay(CAMERA_ID camera_id, DISPLAY_ID display_id , RESULT& result);
    bool DumpCameraYuv(CAMERA_ID camera_id, RESULT& result);
    bool PullCameraYuv(string path , string user_name, string pass_word , string sftp_ip, uint32_t sftp_port, RESULT& result);
    bool DeleteCameraYuv(RESULT& result);
    bool CombineAllCamerasToDisplay(DISPLAY_ID display_id, RESULT& result);
    bool CombineCameraGroupToDisplay(CAMERA_GROUP_ID camera_group_id, DISPLAY_ID display_id, RESULT& result);
    bool StopCameraPreview(RESULT& result);
    bool RequestDumpResult(CAMERA_ID camera_id, DUMP_RESULT& result);

    bool SetDisplayTestPattern(DISPLAY_ID display_id , COLOR color, TP_STATE state, RESULT& result);

    bool GnssPpsinStatus(GnssPinResult& gnssPin);
    bool GnssAvailableSatellites(uint32_t& quantities);
    bool GnssPositionInfo(string& info);
    bool GnssBand(std::vector<uint8_t>& band);
    bool GnssGyro(GnssGyroInfo& gyro);
    bool GnssAccele(GnssAcceleInfo& accele);

    bool HsmStatus(uint8_t& status);

    bool SetVlan69Ip(string ip, RESULT& result);
    bool GetPocStatus(PocStatus& poc);

    bool SetCpuLoad(LoadVector load, RESULT& result);
    bool StopCpuLoad(RESULT& result);
    bool SetGpuLoad(LOAD_LEVEL load, RESULT& result);
    bool StopGpuLoad(RESULT& result);
    bool SetBpuLoad(uint8_t load, RESULT& result);
    bool StopBpuLoad(RESULT& result);
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif
