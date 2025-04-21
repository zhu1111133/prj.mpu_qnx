#include "DiagThermalHandlers.h"
#include "DiagLog.h"
#include "DiagThermalClient.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
#include <cmath>
namespace Diag {
namespace MDiag {
namespace Thermal {

using diag::rbcommon::proxy::DiagThermalClient;

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadSocTemperature)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagThermalHandler] ReadSocTemperature --";
    vector_OrinTemperatureData orinTempValue;
    bool isSuccess = DiagThermalClient::getInstance().getOrinTemperature(orinTempValue);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagThermalHandler] ReadSocTemperature failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    
    std::vector<uint8_t> diagRet = {};

    uint16_t tmpRet = 0;
    for (auto& temperatureItem : orinTempValue)
    {
        DIAG_LOG_D << "[DiagThermalHandler] SensorName: " << temperatureItem.sensorName << "temp: " << temperatureItem.sensorTempValue;
        tmpRet = static_cast<uint16_t>(std::round(temperatureItem.sensorTempValue + 40.0f)); /*PRQA S 3015 ++*/ /*PRQA S 3132 ++*/ /*PRQA S 3016 # RB_DEVIATION_PJ-W3_qac_3016*/
        diagRet.push_back(static_cast<uint8_t>((tmpRet >> 8U) & 0xFFU));
        diagRet.push_back(static_cast<uint8_t>(tmpRet & 0xff));
    }
    float fsiTempVal = 0.0F; /*PRQA S 2446 #RB_DEVIATION_PJ-W3_qacpp_2446*/
    isSuccess = DiagThermalClient::getInstance().getFSITemperature(Sensor::FSI, fsiTempVal);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagThermalHandler] ReadSocTemperature FSI failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    DIAG_LOG_D << "[DiagThermalHandler] FSI temperature: " << fsiTempVal;
    tmpRet = static_cast<uint16_t>(std::round(fsiTempVal + 40.0f)); /*PRQA S 3015 ++*/ /*PRQA S 3132 ++*/ /*PRQA S 3016 # RB_DEVIATION_PJ-W3_qac_3016*/
    diagRet.push_back(static_cast<uint8_t>((tmpRet >> 8U) & 0xFFU));
    diagRet.push_back(static_cast<uint8_t>(tmpRet & 0xff));
    vendor_response.assign(diagRet.begin(), diagRet.end());
    DIAG_LOG_I << "[DiagThermalHandler] ReadSocTemperature successfully ";
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadUSSHeathStatus)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagThermalHandler] ReadUSSHeathStatus --";
    OverheatStatus status = OverheatStatus::NORMAL;
    const auto isSuccess = DiagThermalClient::getInstance().getOverheatStatus(Sensor::TB185, status);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagThermalHandler] ReadUSSHeathStatus failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    DIAG_LOG_D << "[DiagThermalHandler] ReadUSSHeathStatus successfully";
    vendor_response.push_back(static_cast<uint8_t>(status));
    return retCode;
}

} // namespace Thermal
} // namespace MDiag
} // namespace Diag
