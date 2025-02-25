#ifndef __DIAGDVCLIENT_H__
#define __DIAGDVCLIENT_H__

#include "gmock/gmock.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/com/types.h"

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

using LOAD_LEVEL = enum class LOAD_LEVEL:uint8_t {
                LOAD_LEVEL_MIN = 0U,
                LOAD_LEVEL_MAX = 1U
            };
typedef std::vector<LOAD_LEVEL> LoadVector;

namespace diag {
namespace rbcommon {
namespace proxy {

class DiagDVClient
{
public:
    static DiagDVClient& getInstance()
    {
        static DiagDVClient instance;
        return instance;
    }
    MOCK_METHOD(bool, SetLedState, (STATE_OF_LED led_state, RESULT& result));
    MOCK_METHOD(bool, GetLedState, (STATE_OF_LED & led_state));

    MOCK_METHOD(bool, SlayCamera, (RESULT & result));
    MOCK_METHOD(bool, SetCameraTestPattern, (CAMERA_ID camera_id, TP_STATE state, RESULT& result));
    MOCK_METHOD(bool, ShowCameraOnDisplay, (CAMERA_ID camera_id, DISPLAY_ID display_id, RESULT& result));
    MOCK_METHOD(bool, DumpCameraYuv, (CAMERA_ID camera_id, RESULT& result));
    MOCK_METHOD(bool, PullCameraYuv, (string path, string user_name, string pass_word, string sftp_ip, uint32_t sftp_port, RESULT& result));
    MOCK_METHOD(bool, DeleteCameraYuv, (RESULT & result));
    MOCK_METHOD(bool, CombineAllCamerasToDisplay, (DISPLAY_ID display_id, RESULT& result));
    MOCK_METHOD(bool, CombineCameraGroupToDisplay, (CAMERA_GROUP_ID camera_group_id, DISPLAY_ID display_id, RESULT& result));
    MOCK_METHOD(bool, StopCameraPreview, (RESULT & result));
    MOCK_METHOD(bool, RequestDumpResult, (CAMERA_ID camera_id, DUMP_RESULT& result));

    MOCK_METHOD(bool, SetDisplayTestPattern, (DISPLAY_ID display_id, COLOR color, TP_STATE state, RESULT& result));

    MOCK_METHOD(bool, GnssPpsinStatus, (GnssPinResult & gnssPin));
    MOCK_METHOD(bool, GnssAvailableSatellites, (uint32_t & quantities));
    MOCK_METHOD(bool, GnssPositionInfo, (string & info));
    MOCK_METHOD(bool, GnssBand, (std::vector<uint8_t> & band));
    MOCK_METHOD(bool, GnssGyro, (GnssGyroInfo & gyro));
    MOCK_METHOD(bool, GnssAccele, (GnssAcceleInfo & accele));

    MOCK_METHOD(bool, HsmStatus, (uint8_t & status));

    MOCK_METHOD(bool, SetVlan69Ip, (string ip, RESULT& result));
    MOCK_METHOD(bool, GetPocStatus, (PocStatus & poc));

    MOCK_METHOD(bool, SetCpuLoad, (LoadVector load, RESULT& result));
    MOCK_METHOD(bool, StopCpuLoad, (RESULT & result));
    MOCK_METHOD(bool, SetGpuLoad, (LOAD_LEVEL load, RESULT& result));
    MOCK_METHOD(bool, StopGpuLoad, (RESULT & result));
    MOCK_METHOD(bool, SetBpuLoad, (uint8_t load, RESULT& result));
    MOCK_METHOD(bool, StopBpuLoad, (RESULT & result));
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag
#endif // __DIAGDVCLIENT_H__