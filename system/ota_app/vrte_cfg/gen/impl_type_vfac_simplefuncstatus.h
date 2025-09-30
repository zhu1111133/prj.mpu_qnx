#ifndef IMPL_TYPE_VFAC_SIMPLEFUNCSTATUS_H
#define IMPL_TYPE_VFAC_SIMPLEFUNCSTATUS_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_vfac_simplefuncstatus.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_vfac_string.h"
#include "impl_type_vfac_baseinfo.h"
#include "impl_type_vfac_commonresult.h"
#include "impl_type_vfac_funcinfolist.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using VFAC_SimpleFuncStatus = struct VFAC_SimpleFuncStatus {
                                 VFAC_CommonResult m_result;
                                 VFAC_String m_timestamp;
                                 VFAC_BaseInfo m_baseinfo;
                                 VFAC_FuncInfoList m_functionInfos;
                               };

#endif

