#ifndef IMPL_TYPE_ADAS_STRT_EGOFUSIONPOSE_H
#define IMPL_TYPE_ADAS_STRT_EGOFUSIONPOSE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_egofusionpose.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_ego_vehiclespd.h"
#include "impl_type_adas_val_altitude.h"
#include "impl_type_adas_val_heading.h"
#include "impl_type_adas_val_latitude.h"
#include "impl_type_adas_val_longitude.h"
#include "impl_type_adas_val_standarddeviation.h"
#include "impl_type_adas_val_timestampmsec.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 12, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_EgoFusionPose = struct ADAS_strt_EgoFusionPose {
                                   ADAS_val_longitude m_longitude;
                                   ADAS_val_latitude m_latitude;
                                   ADAS_val_altitude m_altitude;
                                   ADAS_val_heading m_heading;
                                   ADAS_ego_vehicleSpd m_vehicleSpeed;
                                   ADAS_val_StandardDeviation m_FusionlocalizationSD;
                                   ADAS_val_StandardDeviation m_altitudeSD;
                                   ADAS_val_StandardDeviation m_headingSD;
                                   ADAS_val_StandardDeviation m_vehicleSpeedSD;
                                   ADAS_val_timestampmSec m_timestampmSec;
                                 };

#endif

