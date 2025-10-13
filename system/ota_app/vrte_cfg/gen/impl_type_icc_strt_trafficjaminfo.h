#ifndef IMPL_TYPE_ICC_STRT_TRAFFICJAMINFO_H
#define IMPL_TYPE_ICC_STRT_TRAFFICJAMINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_icc_strt_trafficjaminfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_val_distance.h"
#include "impl_type_icc_val_id.h"
#include "impl_type_icc_val_time.h"
#include "impl_type_icc_str_navicongestionextend.h"
#include "impl_type_icc_arr_navicongestiondetailinfo.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ICC_strt_TrafficJamInfo = struct ICC_strt_TrafficJamInfo {
                                   ICC_val_ID m_JamID;
                                   ICC_val_Time m_TimeOfSeconds;
                                   ICC_val_Distance m_RemianDistance;
                                   ICC_arr_NaviCongestionDetailInfo m_NaviCongestionDetailInfo;
                                   ICC_str_NaviCongestionExtend m_NaviCongestionExtend;
                                 };

#endif

