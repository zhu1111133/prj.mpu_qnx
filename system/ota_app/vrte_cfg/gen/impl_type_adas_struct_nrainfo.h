#ifndef IMPL_TYPE_ADAS_STRUCT_NRAINFO_H
#define IMPL_TYPE_ADAS_STRUCT_NRAINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_struct_nrainfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_narrowroadassiststs.h"
#include "impl_type_adas_enum_narrowroadassisttextinfo.h"
#include "impl_type_adas_enum_nraprescansts.h"
#include "impl_type_adas_enum_nraquitreason.h"
#include "impl_type_adas_arr_trajectorypoint.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_struct_NRAInfo = struct ADAS_struct_NRAInfo {
                               ADAS_enum_NarrowRoadAssistSts m_NarrowRoadAssistSts;
                               ADAS_arr_TrajectoryPoint m_NRATrajectoryPoint;
                               ADAS_enum_NarrowRoadAssistTextInfo m_NarrowRoadAssistTextInfo;
                               ADAS_enum_NRAQuitReason m_NRAQuitReason;
                               ADAS_enum_NRAPreScanSts m_NRAPreScanSts;
                             };

#endif

