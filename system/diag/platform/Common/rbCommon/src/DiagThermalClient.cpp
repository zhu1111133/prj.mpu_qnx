#include "DiagThermalClient.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
#include "ara/core/future.h"
/* PRQA S 2446 EOF #RB_DEVIATION_PJ-W3_qacpp_2446 */
/* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
namespace diag {
namespace rbcommon {
namespace proxy {

using com::bosch::wave3::thermal::OutputGetOverheatStatus;
using com::bosch::wave3::thermal::OutputGetFSITemperature;

std::unique_ptr<com::bosch::wave3::thermal::proxy::ThermalInfoProxy> DiagThermalClient::m_thermal_proxy = nullptr;

DiagThermalClient::DiagThermalClient()
    : DiagBaseClient{}
{
}

DiagThermalClient::~DiagThermalClient()
{
    if(m_thermal_proxy != nullptr)
    {
        m_thermal_proxy = nullptr;
    }
}

bool DiagThermalClient::findAndSubscribeToThermalInfo(void) //PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    DIAG_LOG_I << "[DiagThermalClient] enter findAndSubscribeToThermalInfo";
    bool ret{false};

    if (m_thermal_proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("1");
        const auto serviceHandlesResult =
            com::bosch::wave3::thermal::proxy::ThermalInfoProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (serviceHandles.size() > 0)
            {
                DIAG_LOG_I << "[DiagThermalClient] findAndSubscribeToThermalInfo(): Get proxy";
                m_thermal_proxy = std::make_unique<com::bosch::wave3::thermal::proxy::ThermalInfoProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "[DiagThermalClient] findAndSubscribeToThermalInfo(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "[DiagThermalClient] findAndSubscribeToThermalInfo(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeToThermalInfo(): server has found, not need to find";
    }
    DIAG_LOG_I << "exit findAndSubscribeToThermalInfo";
    return ret;
}

bool DiagThermalClient::getOverheatStatus(Sensor sensor, OverheatStatus& status)
{
    bool isSuccess = false;
    if (!findAndSubscribeToThermalInfo())
    {
        DIAG_LOG_E << "[DiagThermalClient] Start() could not find ThermalInterface";
        return isSuccess;
    }
    DIAG_LOG_I << "[DiagLogClient]  Start() getOverheatStatus";
    auto overHeartFuture = m_thermal_proxy->GetOverheatStatus(sensor);
    OutputGetOverheatStatus output{};
    if (getFutureResult(output, std::move(overHeartFuture), 20000)) /*PRQA S 3228 ++*/
    {
        status = output.status;
        isSuccess = true;
        DIAG_LOG_D << "GetOverheatStatus res: " << static_cast<uint8_t>(status);
    }
    else
    {
        DIAG_LOG_E << "Read() GetOverheatStatus failed";
    }
    return isSuccess;
}

bool DiagThermalClient::getFSITemperature(Sensor sensor, float& fsiTempVal) //PRQA S 2446 #RB_DEVIATION_PJ-W3_qacpp_2446
{
    bool isSuccess = false;
    if (!findAndSubscribeToThermalInfo())
    {
        DIAG_LOG_E << "[DiagThermalClient] Start() could not find ThermalInterface";
        return isSuccess;
    }
    auto fsiTempFuture = m_thermal_proxy->GetFSITemperature(sensor);
    OutputGetFSITemperature output{};
    if (getFutureResult(output, std::move(fsiTempFuture), 20000)) /*PRQA S 3228 ++*/
    {
        fsiTempVal = output.fsiTempVal; /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/
        isSuccess = true;
        DIAG_LOG_D << "[DiagThermalClient] FSI temperature: " << fsiTempVal;
    }
    else
    {
        DIAG_LOG_E << "[DiagThermalClient] GetFSITemperature failed";
    }
    return isSuccess;
}

bool DiagThermalClient::getOrinTemperature(vector_OrinTemperatureData& orinTempValue)
{
    bool isSuccess = false;
    if (!findAndSubscribeToThermalInfo())
    {
        DIAG_LOG_E << "[DiagThermalClient] Start() could not find ThermalInterface";
        return isSuccess;
    }
    auto orinTempValueFuture = m_thermal_proxy->GetOrinTemperature();
    com::bosch::wave3::thermal::OutputGetOrinTemperature output = {};
    if (getFutureResult(output, std::move(orinTempValueFuture), 20000)) /*PRQA S 3228 ++*/
    {
        orinTempValue = output.orinTempValue;
        isSuccess = true;
        DIAG_LOG_D << "[DiagThermalClient] GetOrinTemperature successfully";
    }
    else
    {
        DIAG_LOG_E << "[DiagThermalClient] GetOrinTemperature failed";
    }
    return isSuccess;
}

} // namespace proxy
} // namespace rbcommon
} // namespace diag
