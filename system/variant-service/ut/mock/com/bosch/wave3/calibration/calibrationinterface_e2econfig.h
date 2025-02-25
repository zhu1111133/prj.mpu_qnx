/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file  calibrationinterface_e2econfig.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for CalibrationInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_E2ECONFIG_HPP_INCLUDED
#define COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_E2ECONFIG_HPP_INCLUDED

#include "e2e/E2EFactory.hpp"
#include "e2e/E2EProfiles.hpp"
#include "ara/com/types.h"
#include "ara/core/string.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace calibration {

class CalibrationInterfaceE2EConfig
{
public:

    static ::com::e2e::IE2EChecker* getChecker(uint16_t instanceId, const ara::core::String& eventName)
    {
        static_cast<void>(instanceId);
        static_cast<void>(eventName);
        
        // If this point is reached, either there was no configuration or something went wrong
        return ::com::e2e::getE2EChecker(::com::e2e::ProfileConfig_Disabled());
    }
    
    static ::com::e2e::IE2EProtector* getProtector(uint16_t instanceId, const ara::core::String& eventName)
    {
        static_cast<void>(instanceId);
        static_cast<void>(eventName);
        
        // If this point is reached, either there was no configuration or something went wrong
        return ::com::e2e::getE2EProtector(::com::e2e::ProfileConfig_Disabled());
    }

    static ::com::e2e::IE2EChecker* getMethodChecker(uint16_t instanceId, const ara::core::String& methodName, const ara::core::String& processName)
    {
        static_cast<void>(instanceId);
        static_cast<void>(methodName);
        static_cast<void>(processName);
        
        // If this point is reached, either there was no configuration or something went wrong
        return ::com::e2e::getE2EChecker(::com::e2e::ProfileConfig_Disabled());
    }

    static ::com::e2e::IE2EProtector* getMethodProtector(uint16_t instanceId, const ara::core::String& methodName, const ara::core::String& processName)
    {
        static_cast<void>(instanceId);
        static_cast<void>(methodName);
        static_cast<void>(processName);
        
        // If this point is reached, either there was no configuration or something went wrong
        return ::com::e2e::getE2EProtector(::com::e2e::ProfileConfig_Disabled());
    }

    static bool hasE2EMethods(uint16_t instanceId, const ara::core::String& processName)
    {
        static_cast<void>(instanceId);
        static_cast<void>(processName);
        return false;
    }
};

} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
