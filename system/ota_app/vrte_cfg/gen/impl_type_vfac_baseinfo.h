#ifndef IMPL_TYPE_VFAC_BASEINFO_H
#define IMPL_TYPE_VFAC_BASEINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_vfac_baseinfo.h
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
// RULECHECKER_comment(1, 8, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using VFAC_BaseInfo = struct VFAC_BaseInfo {
                         VFAC_Int32 m_version;
                         VFAC_String m_licenseId;
                         VFAC_String m_vin;
                         VFAC_String m_appGoupId;
                         VFAC_String m_appGroupName;
                         VFAC_Int32 m_checkType;
                       };

#endif

