#ifndef _CAMERA_DIAG_INFO_PROXY_H_
#define _CAMERA_DIAG_INFO_PROXY_H_  /*PRQA S 5003 ++*/

#include "gmock/gmock.h"

#include <vector>
#include <cstdint>

#include "ara/core/future.h"
#include <ara/com/types.h>
#include <ara/common/mock_aracomproxybase.h>


using GPIO_Status_Type = enum class GPIO_Status_Type:uint8_t {
                            FAULT_STATUS_NORMAL_CURRENT = 0U,
                            FAULT_STATUS_OVER_CURRENT = 1U,
                            STATUS_MAXVALUE
                        };

using Poc_Id = enum class Poc_Id:uint8_t {
                CAM_PWR_POC01 = 0U,
                CAM_PWR_POC02 = 1U,
                CAM_PWR_POC03 = 2U,
                CAM_PWR_POC04 = 3U,
                CAM_PWR_POC05 = 4U,
                CAM_PWR_POC06 = 5U,
                CAM_PWR_POC07 = 6U,
                CAM_PWR_POC08 = 7U,
                CAM_PWR_POC09 = 8U,
                CAM_PWR_POC10 = 9U,
                CAM_PWR_POC11 = 10U,
                CAM_PWR_POC12 = 11U,
                CAM_PWR_POC_MAXVALUE
            };

using vector_GPIO_Status_Type = ara::core::Vector<GPIO_Status_Type>;

namespace com{
namespace bosch{
namespace wave3{
namespace camgw{

/** Output structure for getMax20087GpioStatus. **/
using OutputgetMax20087GpioStatus = struct OutputgetMax20087GpioStatus {
    vector_GPIO_Status_Type status;
};
/** Output structure for getMax20087GpioStatusById. **/
using OutputgetMax20087GpioStatusById = struct OutputgetMax20087GpioStatusById {
    GPIO_Status_Type status;
};

namespace proxy{

class CameraDiagInfoProxy : public ara::common::AraComProxyBase
{
private:
    static CameraDiagInfoProxy& getInstance()
    {
        static CameraDiagInfoProxy sInstance;
        return sInstance;
    };

public:
    CameraDiagInfoProxy() = default;
    explicit CameraDiagInfoProxy(HandleType type)
    {
        std::ignore = type;
    }

    static  ara::core::Result<std::vector<HandleType>> FindService(ara::com::InstanceIdentifier insIden)
    {
        std::ignore = insIden;
        using HandleType = ara::common::AraComProxyBase::HandleType;
        std::vector<HandleType> handlers{HandleType(insIden)};
        return ara::core::Result(std::move(handlers));
        // return getInstance().FindServiceImpl();
    }

    MOCK_METHOD(ara::core::Future<OutputgetMax20087GpioStatus>, GetMax20087GpioStatus, ());
    MOCK_METHOD(ara::core::Future<OutputgetMax20087GpioStatusById>, GetMax20087GpioStatusById, (Poc_Id));

};
}   // proxy
}   // camgw
}   // wave3
}   // bosch
}   // com

#endif  // _CAMERA_DIAG_INFO_PROXY_H_