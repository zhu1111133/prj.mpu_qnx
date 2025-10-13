#ifndef IMPL_TYPE_ADAS_STRT_HPATRAININGPATHINFO_H
#define IMPL_TYPE_ADAS_STRT_HPATRAININGPATHINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_hpatrainingpathinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_val_parkingdist.h"
#include "impl_type_adas_enum_pathlabel.h"
#include "impl_type_gen_val_id.h"
#include "impl_type_adas_string_pathname.h"
#include "impl_type_adas_arr_pathpoint.h"
#include "impl_type_adas_arr_hpaspeedbumpinfo.h"
#include "impl_type_adas_arr_hpapathslot.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_HPATrainingPathInfo = struct ADAS_strt_HPATrainingPathInfo {
                                         Gen_val_ID m_HpaTrainingPathID;
                                         ADAS_string_PathName m_TrainingPathName;
                                         ADAS_val_ParkingDist m_HPAtrainingPathCurrentDist;
                                         ADAS_val_ParkingDist m_TrainingPathLength;
                                         ADAS_arr_PathPoint m_TrainingLinePoint;
                                         ADAS_arr_HPAPathslot m_HPATrainingPathSlotInfo;
                                         ADAS_arr_HPASpeedBumpInfo m_HPASpeedBumpInfo;
                                         ADAS_enum_PathLabel m_TrainingPathLabel;
                                       };

#endif

