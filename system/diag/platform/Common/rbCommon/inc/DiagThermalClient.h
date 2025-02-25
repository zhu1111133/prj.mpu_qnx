#ifndef DIAGTHERMALCLIENT_H__
#define DIAGTHERMALCLIENT_H__

#include "DiagBaseClient.h"
#include "com/bosch/wave3/thermal/thermalinfo_proxy.h"
#include <atomic>

namespace diag {
namespace rbcommon {
namespace proxy {
class DiagThermalClient : public DiagBaseClient
{
private:
    static std::unique_ptr<com::bosch::wave3::thermal::proxy::ThermalInfoProxy> m_thermal_proxy;
    DiagThermalClient();
    ~DiagThermalClient();
    DiagThermalClient(const DiagThermalClient& copy) = delete;
    DiagThermalClient& operator=(const DiagThermalClient& assign) = delete;
    bool findAndSubscribeToThermalInfo(void);

public:
    static DiagThermalClient& getInstance()
    {
        static DiagThermalClient instance;
        return instance;
    }
    bool getOverheatStatus(Sensor sensor, OverheatStatus& status);
    bool getFSITemperature(Sensor sensor, float& fsiTempVal);
    bool getOrinTemperature(vector_OrinTemperatureData& orinTempValue);
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif // DIAGTHERMALCLIENT_H__
