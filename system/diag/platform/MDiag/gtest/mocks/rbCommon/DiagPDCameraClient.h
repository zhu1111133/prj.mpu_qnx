#ifndef __DIAGPDCAMERACLIENT_H__
#define __DIAGPDCAMERACLIENT_H__

#include "ara/core/string.h"
#include "gmock/gmock.h"
#include "ara/sm/triggerout_ecustatenotifier_proxy.h"

using string = ara::core::String;

using CAMERA_TEST_RESULT = enum class CAMERA_TEST_RESULT : uint8_t {
    SUCCESS = 0U,
    FAIL = 1U,
    IN_PROGESSS = 2U
};

using PD_CAMERA_RESULT = enum class PD_CAMERA_RESULT : uint8_t {
    SUCCESS = 0U,
    FAIL = 1U,
    IN_PROGESSS = 2U
};

using PD_GPIO_TYPE = enum class PD_GPIO_TYPE : uint8_t {
    LOW = 0U,
    HIGH = 1U,
    UNDEFINED = 2U
};

using PD_POWER_TYPE = enum class PD_POWER_TYPE : uint8_t {
    NORMAL = 0U,
    UNDER_VOLTAGE = 1U,
    OVER_VOLTAGE = 2U,
    OVER_CURRENT = 3U,
    UNDEFINED = 4U
};
using PD_CAMERA_POWER_STATUS = struct PD_CAMERA_POWER_STATUS {
    PD_POWER_TYPE CAM_PWR_POC01;
    PD_POWER_TYPE CAM_PWR_POC02;
    PD_POWER_TYPE CAM_PWR_POC03;
    PD_POWER_TYPE CAM_PWR_POC04;
    PD_POWER_TYPE CAM_PWR_POC05;
    PD_POWER_TYPE CAM_PWR_POC06;
    PD_POWER_TYPE CAM_PWR_POC07;
    PD_POWER_TYPE CAM_PWR_POC08;
    PD_POWER_TYPE CAM_PWR_POC09;
    PD_POWER_TYPE CAM_PWR_POC10;
    PD_POWER_TYPE CAM_PWR_POC11;
    PD_POWER_TYPE CAM_PWR_POC12;
    PD_POWER_TYPE CAM_PWR_POC13;
};

using PD_CAMERA_GPIO_RESULT = struct PD_CAMERA_GPIO_RESULT {
    PD_GPIO_TYPE soc1_des0_err_local0;
    PD_GPIO_TYPE soc1_des0_err_local1;
    PD_GPIO_TYPE soc1_des0_err_local2;
    PD_GPIO_TYPE soc1_des0_err_local3;
    PD_GPIO_TYPE soc1_des2_err_local0;
    PD_GPIO_TYPE soc1_des2_err_local1;
    PD_GPIO_TYPE soc1_des2_err_local2;
    PD_GPIO_TYPE soc1_des2_err_local3;
    PD_GPIO_TYPE soc1_des0_lock;
    PD_GPIO_TYPE soc1_des1_lock;
    PD_GPIO_TYPE soc1_des2_lock;
    PD_GPIO_TYPE soc1_ser1_pd;
    PD_GPIO_TYPE soc1_ser2_pd;
    PD_GPIO_TYPE soc2_des3_err_local0;
    PD_GPIO_TYPE soc2_des3_lock;
};

// enum class PD_CAMERA_ID : uint8_t {
//     PC1 = 0,
// };

// enum class CAMERA_TEST_ID : uint8_t {
//     CT1 = 0,
// };

typedef uint8_t PD_CAMERA_ID;
typedef uint8_t CAMERA_TEST_ID;

namespace diag {
namespace rbcommon {
namespace proxy {

class DiagPDCameraClient
{
public:
    static DiagPDCameraClient& getInstance()
    {
        static DiagPDCameraClient instance;
        return instance;
    }
    MOCK_METHOD(bool, queryPocStatus, (PD_CAMERA_POWER_STATUS&));
    MOCK_METHOD(bool, queryGPIOStatus, (PD_CAMERA_GPIO_RESULT&));
    MOCK_METHOD(bool, queryDumpResult, (PD_CAMERA_ID, PD_CAMERA_RESULT&));
    // MOCK_METHOD(bool, dumpCameraYuv, (PD_CAMERA_ID, PD_CAMERA_RESULT&, string&));
    MOCK_METHOD(bool, deleteCameraYuv, (string&, PD_CAMERA_RESULT&));
    MOCK_METHOD(bool, dumpCameraYuv, (CAMERA_TEST_ID, CAMERA_TEST_RESULT&, string&));
    MOCK_METHOD(void, GetSerDesPinStatus, (std::vector<uint8_t>&));
    MOCK_METHOD(void, GetFrameLostInfo, (std::vector<CAMERA_TEST_RESULT>&));
    MOCK_METHOD(void, GetFrameRateInfo, (std::vector<CAMERA_TEST_RESULT>&));
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif // __DIAGPDCAMERACLIENT_H__