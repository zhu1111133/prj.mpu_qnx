#ifndef IMPL_TYPE_ICC_STRT_NAVICRUISEFACILITYINFO_H
#define IMPL_TYPE_ICC_STRT_NAVICRUISEFACILITYINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_icc_strt_navicruisefacilityinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_val_distance.h"
#include "impl_type_icc_enum_cruisefacilitytype.h"
#include "impl_type_icc_enum_speedlimitunit.h"
#include "impl_type_icc_enum_speedlimitvalue.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ICC_strt_NaviCruiseFacilityInfo = struct ICC_strt_NaviCruiseFacilityInfo {
                                           ICC_val_Distance m_CameraDistance;
                                           ICC_enum_CruiseFacilityType m_CruiseFacilityType;
                                           ICC_enum_SpeedLimitValue m_CruiseSpeedLimitValue;
                                           ICC_enum_SpeedLimitUnit m_CruiseSpeedLimitUnit;
                                         };

#endif

