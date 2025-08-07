#ifndef _PD_CAMERA_ITF_PROXY_H_
#define _PD_CAMERA_ITF_PROXY_H_

#include "gmock/gmock.h"

#include <vector>
#include <cstdint>

#include "ara/core/future.h"
#include <ara/com/types.h>
#include <ara/common/mock_aracomproxybase.h>

using string = ara::core::String;
using PD_CAMERA_RESULT = enum class PD_CAMERA_RESULT:uint8_t {
                            SUCCESS = 0U,
                            FAIL = 1U,
                            IN_PROGESSS = 2U
                        };

using PD_GPIO_TYPE = enum class PD_GPIO_TYPE:uint8_t {
                        LOW = 0U,
                        HIGH = 1U,
                        UNDEFINED = 2U
                    };

using PD_POWER_TYPE = enum class PD_POWER_TYPE:uint8_t {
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

namespace com{
namespace bosch{
namespace wave3{
namespace pdcamera{

/** Output structure for DumpCameraYuv. **/
using OutputDumpCameraYuv = struct OutputDumpCameraYuv {
    PD_CAMERA_RESULT result;
    string path;
};
/** Output structure for DeleteCameraYuv. **/
using OutputDeleteCameraYuv = struct OutputDeleteCameraYuv {
    PD_CAMERA_RESULT result;
};
/** Output structure for QueryDumpResult. **/
using OutputQueryDumpResult = struct OutputQueryDumpResult {
    PD_CAMERA_RESULT result;
};
/** Output structure for QueryPocStatus. **/
using OutputQueryPocStatus = struct OutputQueryPocStatus {
    PD_CAMERA_POWER_STATUS poc;
};
/** Output structure for QueryGPIOStatus. **/
using OutputQueryGPIOStatus = struct OutputQueryGPIOStatus {
    PD_CAMERA_GPIO_RESULT result;
};

namespace proxy{

class PdCameraItfProxy : public ara::common::AraComProxyBase
{
private:
    static PdCameraItfProxy& getInstance()
    {
        static PdCameraItfProxy sInstance;
        return sInstance;
    };

public:
    PdCameraItfProxy() = default;
    explicit PdCameraItfProxy(HandleType type)
    {
        std::ignore = type;
    };

    // static  ara::core::Result<std::vector<HandleType>> FindService(ara::com::InstanceIdentifier insIden)
    // {
    //     std::ignore = insIden;
    //     using HandleType = ara::common::AraComProxyBase::HandleType;
    //     std::vector<HandleType> handlers{HandleType(insIden)};
    //     return ara::core::Result(std::move(handlers));
    //     // return getInstance().FindServiceImpl();
    // }

    MOCK_METHOD(ara::core::Result<std::vector<HandleType>>, FindService, (ara::com::InstanceIdentifier insIden));
    MOCK_METHOD(ara::core::Future<OutputQueryPocStatus>, QueryPocStatus, ());
    MOCK_METHOD(ara::core::Future<OutputQueryGPIOStatus>, QueryGPIOStatus, ());

};
}   // proxy
}   // pdcamera
}   // wave3
}   // bosch
}   // com

#endif  // _PD_CAMERA_ITF_PROXY_H_