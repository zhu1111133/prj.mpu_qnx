#ifndef IMPL_TYPE_ICC_STRT_NAVIINTERVALCAMERAINFO_H
#define IMPL_TYPE_ICC_STRT_NAVIINTERVALCAMERAINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_icc_strt_naviintervalcamerainfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_val_distance.h"
#include "impl_type_icc_enum_speedlimitunit.h"
#include "impl_type_icc_enum_speedlimitvalue.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ICC_strt_NaviIntervalCameraInfo = struct ICC_strt_NaviIntervalCameraInfo {
                                           ICC_enum_SpeedLimitValue m_NavigationSpeedLimitValue;
                                           ICC_enum_SpeedLimitUnit m_NavigationSpeedLimitUnit;
                                           ICC_val_Distance m_NavigationCameraDistanceEnd;
                                         };

#endif

