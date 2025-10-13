#ifndef IMPL_TYPE_ADAS_STRT_LSSINFO_H
#define IMPL_TYPE_ADAS_STRT_LSSINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_lssinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_elkleftactivest.h"
#include "impl_type_adas_enum_elkrightactivest.h"
#include "impl_type_adas_enum_elksts.h"
#include "impl_type_adas_enum_lks_warning.h"
#include "impl_type_adas_enum_lkslefttrackingst.h"
#include "impl_type_adas_enum_lksmod.h"
#include "impl_type_adas_enum_lksrighttrackingst.h"
#include "impl_type_adas_enum_lkssts.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_LSSInfo = struct ADAS_strt_LSSInfo {
                             ADAS_enum_LKSSts m_LKSSts;
                             ADAS_enum_LKSMod m_LKSMod;
                             ADAS_enum_ELKSts m_ELKSts;
                             ADAS_enum_LKSLeftTrackingSt m_LKSLeftTrackingSt;
                             ADAS_enum_LKSRightTrackingSt m_LKSRightTrackingSt;
                             ADAS_enum_ELKLeftActiveSt m_ELKLeftActiveSt;
                             ADAS_enum_ELKRightActiveSt m_ELKRightActiveSt;
                             ADAS_enum_LKS_warning m_LKSwarning;
                           };

#endif

