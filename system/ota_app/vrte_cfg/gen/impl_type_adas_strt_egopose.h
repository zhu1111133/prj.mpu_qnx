#ifndef IMPL_TYPE_ADAS_STRT_EGOPOSE_H
#define IMPL_TYPE_ADAS_STRT_EGOPOSE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_egopose.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_gen_val_coordinate_x.h"
#include "impl_type_gen_val_coordinate_y.h"
#include "impl_type_gen_val_coordinate_z.h"
#include "impl_type_gen_val_pitch.h"
#include "impl_type_gen_val_roll.h"
#include "impl_type_gen_val_yaw.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 8, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_EgoPose = struct ADAS_strt_EgoPose {
                             Gen_val_Coordinate_X m_EgoVehPoseX;
                             Gen_val_Coordinate_Y m_EgoVehPoseY;
                             Gen_val_Coordinate_Z m_EgoVehPoseZ;
                             Gen_val_Yaw m_EgoVehYaw;
                             Gen_val_Pitch m_EgoVehPitch;
                             Gen_val_Roll m_EgoVehRoll;
                           };

#endif

