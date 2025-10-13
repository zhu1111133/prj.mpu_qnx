#ifndef IMPL_TYPE_ADAS_STRT_SDMAPINFO_H
#define IMPL_TYPE_ADAS_STRT_SDMAPINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_sdmapinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_val_distance.h"
#include "impl_type_icc_enum_navicountryid.h"
#include "impl_type_icc_enum_navigationsts.h"
#include "impl_type_icc_enum_naviroadtype.h"
#include "impl_type_icc_enum_speedlimitvalue.h"
#include "impl_type_icc_arr_navicamerares.h"
#include "impl_type_icc_arr_navicruisefacilityinfo.h"
#include "impl_type_icc_arr_naviintervalcamerainfo.h"
#include "impl_type_icc_arr_weatherinfo.h"
#include "impl_type_icc_arr_trafficjaminfo.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 12, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_SDmapInfo = struct ADAS_strt_SDmapInfo {
                               ICC_enum_NavigationSts m_NavigationSts;
                               ICC_enum_NaviCountryID m_NavigationCountryID;
                               ICC_enum_NaviRoadType m_NavigationCurrenrtRoadType;
                               ICC_val_Distance m_NaviRampOutDistance;
                               ICC_arr_NaviIntervalCameraInfo m_NaviIntervalCameraInfo;
                               ICC_arr_NaviCameraRes m_NaviCameraRes;
                               ICC_arr_NaviCruiseFacilityInfo m_NaviCruiseFacilityInfo;
                               ICC_enum_SpeedLimitValue m_NaviRoadSpeed;
                               ICC_arr_WeatherInfo m_WeatherInfo;
                               ICC_arr_TrafficJamInfo m_TrafficJamInfo;
                             };

#endif

