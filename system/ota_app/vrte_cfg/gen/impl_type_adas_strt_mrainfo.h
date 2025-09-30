#ifndef IMPL_TYPE_ADAS_STRT_MRAINFO_H
#define IMPL_TYPE_ADAS_STRT_MRAINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_mrainfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_val_parkingdist.h"
#include "impl_type_adas_enum_mrachecksts.h"
#include "impl_type_adas_enum_mrasts.h"
#include "impl_type_adas_enum_parkingoperationresp.h"
#include "impl_type_gen_enum_availablests.h"
#include "impl_type_adas_arr_trajectorypoint.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 9, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_MRAInfo = struct ADAS_strt_MRAInfo {
                             ADAS_enum_MRASts m_MRASts;
                             ADAS_val_ParkingDist m_MRATrajRecordDist;
                             ADAS_enum_MRACheckSts m_MRACheckSts;
                             ADAS_val_ParkingDist m_MRATrajRemainingDist;
                             Gen_enum_AvailableSts m_MRAAvaliableStatus;
                             ADAS_arr_TrajectoryPoint m_MRATrajectory;
                             ADAS_enum_ParkingOperationResp m_MraOperationResp;
                           };

#endif

