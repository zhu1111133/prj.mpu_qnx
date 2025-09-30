#ifndef IMPL_TYPE_ADAS_STRT_SPEEDBUMPINFO_H
#define IMPL_TYPE_ADAS_STRT_SPEEDBUMPINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_speedbumpinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_gen_val_coordinate_x.h"
#include "impl_type_gen_val_coordinate_y.h"
#include "impl_type_gen_val_coordinate_z.h"
#include "impl_type_gen_val_height.h"
#include "impl_type_gen_val_id.h"
#include "impl_type_gen_val_length.h"
#include "impl_type_gen_val_width.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 9, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_SpeedBumpInfo = struct ADAS_strt_SpeedBumpInfo {
                                   Gen_val_ID m_SpeedBumpId;
                                   Gen_val_Coordinate_X m_SpeedBumpPoseX;
                                   Gen_val_Coordinate_Y m_SpeedBumpPoseY;
                                   Gen_val_Coordinate_Z m_SpeedBumpPoseZ;
                                   Gen_val_Length m_SpeedBumpLength;
                                   Gen_val_Width m_SpeedBumpWidth;
                                   Gen_val_Height m_SpeedBumpHeight;
                                 };

#endif

