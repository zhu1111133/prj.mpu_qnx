#include <iostream>
#include <string.h>
#include <unistd.h>
#include <string>
#include <vector>
#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>

#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <ara/runtime.h>

#include "com/bosch/wave3/dvdiag/dvdiagcmd_proxy.h"

using namespace ara::exec;
using namespace ara::core;
using namespace ara::log;
using namespace com::bosch::wave3::dvdiag;

/*Create the Logger "myLogger" */
// ara::log::Logger &myLogger { ara::log::CreateLogger("DVDIAG", "PROC_EXEC_PSIS_Client",
//                                                     ara::log::LogLevel::kVerbose) };

class DvTestClient
{
private:
    ara::log::Logger &myLogger;
    std::unique_ptr<proxy::DvDiagCmdProxy> m_DvTest_Proxy = nullptr;

public:
    DvTestClient();
    /*methods*/
    uint8_t SetLedState(const LED_ID led_id, const STATE_OF_LED state);
    uint8_t GetLedState(const LED_ID led_id);
    uint8_t SlayCamera();
    uint8_t SetCameraTestPattern(const CAMERA_ID camera_id, const TP_STATE state);
    uint8_t ShowCameraOnDisplay(const CAMERA_ID camera_id, const DISPLAY_ID display_id);
    uint8_t DumpCameraYuv(const CAMERA_ID camera_id);
    uint8_t PullCameraYuv(const string path, const string user_name, const string pass_word, const string sftp_ip, const uint32_t sftp_port);
    uint8_t DeleteCameraYuv();
    uint8_t CombineAllCamerasToDisplay(const DISPLAY_ID display_id);
    uint8_t CombineCameraGroupToDisplay(const CAMERA_GROUP_ID camera_group_id, const DISPLAY_ID display_id);
    uint8_t StopCameraPreview(void);
    uint8_t SetCpuLoad(const LoadVector load);
    uint8_t SetBpuLoad(const uint8_t load);
    uint8_t SetGpuLoad(const LOAD_LEVEL load);
    uint8_t StopCpuLoad(void);
    uint8_t StopGpuLoad(void);
    uint8_t StopBpuLoad(void);
    uint8_t SetDisplayTestPattern(const DISPLAY_ID display_id, const COLOR color, const TP_STATE state);
    uint8_t GnssPpsinStatus();
    uint32_t GnssAvailableSatellites(void);
    uint32_t GnssBand(void);
    string GnssPositionInfo(void);
    uint8_t GnssGyro(void);
    uint8_t GnssAccele(void);
    uint32_t HsmStatus(void);

    uint32_t RequestDumpResult(const CAMERA_ID camera_id);
    uint32_t SetVlan69Ip(const string ip);
    uint32_t GetPocStatus();

};


