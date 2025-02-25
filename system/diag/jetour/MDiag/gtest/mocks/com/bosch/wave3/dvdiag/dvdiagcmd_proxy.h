#ifndef _DV_DIAG_CMD_PROXY_H_
#define _DV_DIAG_CMD_PROXY_H_

#include "gmock/gmock.h"

#include <vector>
#include <cstdint>

#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/com/types.h"
#include <ara/common/mock_aracomproxybase.h>
using GnssAcceleInfo = struct GnssAcceleInfo {
                        float x;
                        float y;
                        float z;
                    };

using GnssGyroInfo = struct GnssGyroInfo {
                        float x;
                        float y;
                        float z;
                    };

using string = ara::core::String;

using CAMERA_GROUP_ID = enum class CAMERA_GROUP_ID:uint8_t {
                        CAMERA_GROUP_ID_0 = 0U,
                        CAMERA_GROUP_ID_1 = 1U,
                        CAMERA_GROUP_ID_2 = 2U,
                        CAMERA_GROUP_ID_3 = 3U,
                        CAMERA_GROUP_ID_MAX
                    };

using CAMERA_ID = enum class CAMERA_ID:uint8_t {
    CAMERA_ID_0 = 0U,
    CAMERA_ID_1 = 1U,
    CAMERA_ID_2 = 2U,
    CAMERA_ID_3 = 3U,
    CAMERA_ID_4 = 4U,
    CAMERA_ID_5 = 5U,
    CAMERA_ID_6 = 6U,
    CAMERA_ID_7 = 7U,
    CAMERA_ID_8 = 8U,
    CAMERA_ID_9 = 9U,
    CAMERA_ID_10 = 10U,
    CAMERA_ID_11 = 11U,
    CAMERA_ID_12 = 12U,
    CAMERA_ID_MAX
};

using COLOR = enum class COLOR:uint8_t {
                RED = 0U,
                GREEN = 1U,
                BLUE = 2U
            };

using DISPLAY_ID = enum class DISPLAY_ID:uint8_t {
                    DISPLAY_ID_0 = 0U,
                    DISPLAY_ID_1 = 1U,
                    DISPLAY_ID_2 = 2U,
                    DISPLAY_ID_MAX
                };

using DUMP_RESULT = enum class DUMP_RESULT:uint8_t {
                    FINISH = 0U,
                    ON_PROGRESS = 1U,
                    FAIL = 2U
                };

using GnssPinResult = struct GnssPinResult {
                        uint8_t soc1_pps_in_3v3_gp28;
                        uint8_t soc2_pps_in_3v3_gp28;
                    };

using LED_ID = enum class LED_ID:uint8_t {
                DMS = 0U
            };

using PocStatus = struct PocStatus {
                    uint8_t CAM_PWR_POC01;
                    uint8_t CAM_PWR_POC02;
                    uint8_t CAM_PWR_POC03;
                    uint8_t CAM_PWR_POC04;
                    uint8_t CAM_PWR_POC05;
                    uint8_t CAM_PWR_POC06;
                    uint8_t CAM_PWR_POC07;
                    uint8_t CAM_PWR_POC08;
                    uint8_t CAM_PWR_POC09;
                    uint8_t CAM_PWR_POC10;
                    uint8_t CAM_PWR_POC11;
                    uint8_t CAM_PWR_POC12;
                    uint8_t CAM_PWR_POC13;
                };

using RESULT = enum class RESULT:uint8_t {
                SUCCESS = 0U,
                FAIL = 1U
            };

using STATE_OF_LED = enum class STATE_OF_LED:uint8_t {
                        LED_OFF = 0U,
                        LED_ON = 1U
                    };

using TP_STATE = enum class TP_STATE:uint8_t {
                    TP_DISABLE = 0U,
                    TP_ENABLE = 1U
                };

namespace com{
namespace bosch{
namespace wave3{
namespace dvdiag{

/** Output structure for SetLedState. **/
using OutputSetLedState = struct OutputSetLedState {
    RESULT result;
};
/** Output structure for GetLedState. **/
using OutputGetLedState = struct OutputGetLedState {
    STATE_OF_LED led_state;
};
/** Output structure for SlayCamera. **/
using OutputSlayCamera = struct OutputSlayCamera {
    RESULT result;
};
/** Output structure for SetCameraTestPattern. **/
using OutputSetCameraTestPattern = struct OutputSetCameraTestPattern {
    RESULT result;
};
/** Output structure for ShowCameraOnDisplay. **/
using OutputShowCameraOnDisplay = struct OutputShowCameraOnDisplay {
    RESULT result;
};
/** Output structure for DumpCameraYuv. **/
using OutputDumpCameraYuv = struct OutputDumpCameraYuv {
    RESULT result;
};
/** Output structure for PullCameraYuv. **/
using OutputPullCameraYuv = struct OutputPullCameraYuv {
    RESULT result;
};
/** Output structure for DeleteCameraYuv. **/
using OutputDeleteCameraYuv = struct OutputDeleteCameraYuv {
    RESULT result;
};
/** Output structure for CombineAllCamerasToDisplay. **/
using OutputCombineAllCamerasToDisplay = struct OutputCombineAllCamerasToDisplay {
    RESULT result;
};
/** Output structure for CombineCameraGroupToDisplay. **/
using OutputCombineCameraGroupToDisplay = struct OutputCombineCameraGroupToDisplay {
    RESULT result;
};
/** Output structure for StopCameraPreview. **/
using OutputStopCameraPreview = struct OutputStopCameraPreview {
    RESULT result;
};
/** Output structure for RequestDumpResult. **/
using OutputRequestDumpResult = struct OutputRequestDumpResult {
    DUMP_RESULT result;
};
/** Output structure for SetDisplayTestPattern. **/
using OutputSetDisplayTestPattern = struct OutputSetDisplayTestPattern {
    RESULT result;
};
/** Output structure for GnssPpsinStatus. **/
using OutputGnssPpsinStatus = struct OutputGnssPpsinStatus {
    GnssPinResult gnssPin;
};
/** Output structure for GnssAvailableSatellites. **/
using OutputGnssAvailableSatellites = struct OutputGnssAvailableSatellites {
    uint32_t quantities;
};
/** Output structure for GnssBand. **/
using OutputGnssBand = struct OutputGnssBand {
    uint32_t band;
};
/** Output structure for GnssPositionInfo. **/
using OutputGnssPositionInfo = struct OutputGnssPositionInfo {
    string info;
};
/** Output structure for GnssGyro. **/
using OutputGnssGyro = struct OutputGnssGyro {
    GnssGyroInfo gyro;
};
/** Output structure for GnssAccele. **/
using OutputGnssAccele = struct OutputGnssAccele {
    GnssAcceleInfo accele;
};
/** Output structure for HsmStatus. **/
using OutputHsmStatus = struct OutputHsmStatus {
    uint8_t status;
};
/** Output structure for SetVlan69Ip. **/
using OutputSetVlan69Ip = struct OutputSetVlan69Ip {
    RESULT result;
};
/** Output structure for GetPocStatus. **/
using OutputGetPocStatus = struct OutputGetPocStatus {
    PocStatus poc;
};
namespace proxy{


class Mock_FindService
{
public:
    using HandleType = ara::common::AraComProxyBase::HandleType;
    MOCK_METHOD(ara::core::Result<std::vector<HandleType>>, FindService, (ara::com::InstanceIdentifier insIden));
};
class DvDiagCmdProxy : public ara::common::AraComProxyBase
{
private:
    static DvDiagCmdProxy& getInstance()
    {
        static DvDiagCmdProxy sInstance;
        return sInstance;
    };

public:
    DvDiagCmdProxy() = default;
    explicit DvDiagCmdProxy(HandleType type)
    {
        std::ignore = type;
    };

    static Mock_FindService* mock_findService;
    static  ara::core::Result<std::vector<HandleType>> FindService(ara::com::InstanceIdentifier insIden)
    {
        using HandleType = ara::common::AraComProxyBase::HandleType;
        return mock_findService->FindService(insIden);
        // return getInstance().FindServiceImpl();
    };

    MOCK_METHOD(ara::core::Future<OutputSetLedState>, SetLedState, (LED_ID, STATE_OF_LED));
    MOCK_METHOD(ara::core::Future<OutputGetLedState>, GetLedState, (LED_ID));
    MOCK_METHOD(ara::core::Future<OutputSlayCamera>, SlayCamera, ());
    MOCK_METHOD(ara::core::Future<OutputSetCameraTestPattern>, SetCameraTestPattern, (CAMERA_ID, TP_STATE));
    MOCK_METHOD(ara::core::Future<OutputShowCameraOnDisplay>, ShowCameraOnDisplay, (CAMERA_ID, DISPLAY_ID));
    MOCK_METHOD(ara::core::Future<OutputDumpCameraYuv>, DumpCameraYuv, (CAMERA_ID));
    MOCK_METHOD(ara::core::Future<OutputPullCameraYuv>, PullCameraYuv, (string, string, string, string, uint32_t));
    MOCK_METHOD(ara::core::Future<OutputDeleteCameraYuv>, DeleteCameraYuv, ());
    MOCK_METHOD(ara::core::Future<OutputCombineAllCamerasToDisplay>, CombineAllCamerasToDisplay, (DISPLAY_ID));
    MOCK_METHOD(ara::core::Future<OutputCombineCameraGroupToDisplay>, CombineCameraGroupToDisplay, (CAMERA_GROUP_ID, DISPLAY_ID));
    MOCK_METHOD(ara::core::Future<OutputStopCameraPreview>, StopCameraPreview, ());
    MOCK_METHOD(ara::core::Future<OutputRequestDumpResult>, RequestDumpResult, (CAMERA_ID));
    MOCK_METHOD(ara::core::Future<OutputSetDisplayTestPattern>, SetDisplayTestPattern, (DISPLAY_ID, COLOR, TP_STATE));
    MOCK_METHOD(ara::core::Future<OutputGnssPpsinStatus>, GnssPpsinStatus, ());
    MOCK_METHOD(ara::core::Future<OutputGnssAvailableSatellites>, GnssAvailableSatellites, ());
    MOCK_METHOD(ara::core::Future<OutputGnssBand>, GnssBand, ());
    MOCK_METHOD(ara::core::Future<OutputGnssPositionInfo>, GnssPositionInfo, ());
    MOCK_METHOD(ara::core::Future<OutputGnssGyro>, GnssGyro, ());
    MOCK_METHOD(ara::core::Future<OutputGnssAccele>, GnssAccele, ());
    MOCK_METHOD(ara::core::Future<OutputHsmStatus>, HsmStatus, ());
    MOCK_METHOD(ara::core::Future<OutputSetVlan69Ip>, SetVlan69Ip, (string));
    MOCK_METHOD(ara::core::Future<OutputGetPocStatus>, GetPocStatus, ());
};
}   // proxy
}   // dvdiag
}   // wave3
}   // bosch
}   // com

#endif  // _DV_DIAG_CMD_PROXY_H_