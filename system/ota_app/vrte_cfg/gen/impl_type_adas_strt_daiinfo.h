#ifndef IMPL_TYPE_ADAS_STRT_DAIINFO_H
#define IMPL_TYPE_ADAS_STRT_DAIINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_daiinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_daireminder.h"
#include "impl_type_adas_enum_daists.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 4, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_DAIInfo = struct ADAS_strt_DAIInfo {
                             ADAS_enum_DAISts m_DAISts;
                             ADAS_enum_DAIReminder m_DAIReminder;
                           };

#endif

