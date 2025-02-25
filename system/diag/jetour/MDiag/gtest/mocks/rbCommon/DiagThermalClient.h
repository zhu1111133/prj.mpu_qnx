#ifndef DIAGTHERMALCLIENT_H__
#define DIAGTHERMALCLIENT_H__

#include <atomic>
#include "gmock/gmock.h"
#include "thermalinfo_proxy.h"

using namespace com::bosch::wave3::thermal;
namespace diag {
namespace rbcommon {
namespace proxy {

class DiagThermalClient{
public:
    static DiagThermalClient& getInstance()
    {
        static DiagThermalClient sInstance;
        return sInstance;
    }
    MOCK_METHOD(bool, getOrinTemperature, (vector_OrinTemperatureData&));
    MOCK_METHOD(bool, getFSITemperature, (Sensor, float&));
    MOCK_METHOD(bool, getOverheatStatus, (Sensor, OverheatStatus&));
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif
