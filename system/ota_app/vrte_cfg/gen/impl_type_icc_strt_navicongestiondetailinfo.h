#ifndef IMPL_TYPE_ICC_STRT_NAVICONGESTIONDETAILINFO_H
#define IMPL_TYPE_ICC_STRT_NAVICONGESTIONDETAILINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_icc_strt_navicongestiondetailinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_boolean_scopeflag.h"
#include "impl_type_icc_enum_congestionstatus.h"
#include "impl_type_icc_navi_gpspoint.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ICC_strt_NaviCongestionDetailInfo = struct ICC_strt_NaviCongestionDetailInfo {
                                             ICC_boolean_scopeFlag m_scopeFlag;
                                             ICC_enum_CongestionStatus m_CongestionStatus;
                                             ICC_Navi_GpsPoint m_beginExactPoint;
                                             ICC_Navi_GpsPoint m_endExactPoint;
                                           };

#endif

