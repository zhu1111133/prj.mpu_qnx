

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
 * \\file  thermalinfo_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ThermalInfo
 *
 */
#ifndef COM_BOSCH_WAVE3_THERMAL_THERMALINFO_H_INCLUDED
#define COM_BOSCH_WAVE3_THERMAL_THERMALINFO_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_overheatstatus.h"
#include "impl_type_sensor.h"
#include "impl_type_vector_orintemperaturedata.h"


namespace com {
namespace bosch {
namespace wave3 {
namespace thermal {

/**
 * Definition of output structures for methods.
 */
/** Output structure for GetOverheatStatus. **/
using OutputGetOverheatStatus = struct OutputGetOverheatStatus {
	  OverheatStatus status{};
	};
/** Output structure for GetFSITemperature. **/
using OutputGetFSITemperature = struct OutputGetFSITemperature {
	  float fsiTempVal{};
	};
/** Output structure for GetOrinTemperature. **/
using OutputGetOrinTemperature = struct OutputGetOrinTemperature {
	  vector_OrinTemperatureData orinTempValue{};
	};

class ThermalInfo
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.wave3.thermal.ThermalInfo")};
        return identifier;
    }
};

} // namespace thermal
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
