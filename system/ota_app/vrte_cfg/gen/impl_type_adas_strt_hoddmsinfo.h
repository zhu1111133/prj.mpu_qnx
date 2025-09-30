#ifndef IMPL_TYPE_ADAS_STRT_HODDMSINFO_H
#define IMPL_TYPE_ADAS_STRT_HODDMSINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_hoddmsinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_dmswarning.h"
#include "impl_type_adas_enum_driverhandsoffwarning.h"
#include "impl_type_adas_enum_handsonreq.h"
#include "impl_type_adas_enum_hodwarnsettingstfb.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_HodDmsInfo = struct ADAS_strt_HodDmsInfo {
                                ADAS_enum_DriverHandsoffWarning m_DriverhandsoffWarning;
                                ADAS_enum_DMSWarning m_DMSWarning;
                                ADAS_enum_HandsOnReq m_HandsOnReq;
                                ADAS_enum_HODWarnSettingStFb m_HODWarnSettingStFb;
                              };

#endif

