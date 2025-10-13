#ifndef IMPL_TYPE_VFAC_FUNCINFO_H
#define IMPL_TYPE_VFAC_FUNCINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_vfac_funcinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_vfac_int32.h"
#include "impl_type_vfac_string.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 9, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using VFAC_FuncInfo = struct VFAC_FuncInfo {
                         VFAC_String m_functionId;
                         VFAC_String m_functionName;
                         VFAC_Int32 m_enable;
                         VFAC_String m_notBefore;
                         VFAC_String m_notAfter;
                         VFAC_Int32 m_maxTimes;
                         VFAC_Int32 m_maxMileage;
                       };

#endif

