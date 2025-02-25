#ifndef COM_BOSCH_WAVE3_THERMAL_THERMALINFO_PROXY_INCLUDED
#define COM_BOSCH_WAVE3_THERMAL_THERMALINFO_PROXY_INCLUDED

#include "gmock/gmock.h"

#include "ara/core/future.h"
#include "ara/com/types.h"
#include "ara/core/vector.h"
#include "ara/common/mock_aracomproxybase.h"

using TemperatureData = struct TemperatureData {
                           std::string sensorName;
                           float sensorTempValue;
                         };

using Sensor = enum class Sensor:uint8_t {
                  TB185 = 0U, 
                  FSI = 1U
                };

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace thermal 
{
namespace proxy
{
using OutputGetFSITemperature = struct OutputGetFSITemperature {
    float fsiTempVal;        
};
using vector_OrinTemperatureData = ara::core::Vector<TemperatureData>;
using OutputGetOrinTemperature = struct OutputGetOrinTemperature {
    vector_OrinTemperatureData orinTempValue;        
};


class ThermalInfoProxy : public ara::common::AraComProxyBase
{
public:
    ThermalInfoProxy() = default;
    explicit ThermalInfoProxy(HandleType type)
    {
        std::ignore = type;
    };
    static ara::core::Result<std::vector<HandleType>> FindService(ara::com::InstanceIdentifier insIden)
    {
        std::ignore = insIden;
        using HandleType = ara::common::AraComProxyBase::HandleType;
        std::vector<HandleType> handlers{HandleType(insIden)};
        return ara::core::Result(std::move(handlers));
        // return getInstance().FindServiceImpl();
    };
    MOCK_METHOD(ara::core::Future<OutputGetOrinTemperature>, GetOrinTemperature, ());
    MOCK_METHOD(ara::core::Future<OutputGetFSITemperature>, GetFSITemperature, (Sensor));
};

}
}
}
}
}


#endif