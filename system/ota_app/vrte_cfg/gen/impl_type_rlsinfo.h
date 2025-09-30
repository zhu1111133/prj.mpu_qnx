#ifndef IMPL_TYPE_RLSINFO_H
#define IMPL_TYPE_RLSINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_rlsinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_ambientlightbrightness.h"
#include "impl_type_humidsensorvalue.h"
#include "impl_type_infraredlightbrightness.h"
#include "impl_type_infraredlighttransmittance.h"
#include "impl_type_rlsrainfallinfo.h"
#include "impl_type_rlsrainfallst.h"
#include "impl_type_solarsensorvalue.h"
#include "impl_type_tempdewpoint.h"
#include "impl_type_tempsensorvalue.h"
#include "impl_type_visblelighttransmittance.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 13, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using RLSInfo = struct RLSInfo {
                   HumidSensorValue m_WindShieldHum;
                   TempSensorValue m_WindShieldTemp;
                   SolarSensorValue m_ValueSolarRightSens;
                   SolarSensorValue m_ValueSolarLeftSens;
                   TempDewPoint m_TempDewPoint;
                   VisbleLightTransmittance m_VisbleLightTransmittance;
                   InfraredLightTransmittance m_InfraredLightTransmittance;
                   RLSRainFallSt m_RLSRainFallSt;
                   RLSRainFallInfo m_RLSRainFallInfo;
                   AmbientLightBrightness m_AmbientLightBrightness;
                   InfraredLightBrightness m_InfraredLightBrightness;
                 };

#endif

