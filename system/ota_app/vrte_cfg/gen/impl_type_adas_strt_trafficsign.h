#ifndef IMPL_TYPE_ADAS_STRT_TRAFFICSIGN_H
#define IMPL_TYPE_ADAS_STRT_TRAFFICSIGN_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_trafficsign.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_gen_val_coordinate_x.h"
#include "impl_type_gen_val_coordinate_y.h"
#include "impl_type_gen_val_coordinate_z.h"
#include "impl_type_adas_enum_trafficsigntype.h"
#include "impl_type_adas_enum_tsrst.h"
#include "impl_type_gen_val_id.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 8, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_TrafficSign = struct ADAS_strt_TrafficSign {
                                 ADAS_enum_TSRSt m_TSRSt;
                                 Gen_val_ID m_TrafficSignId;
                                 ADAS_enum_TrafficSignType m_TrafficSignType;
                                 Gen_val_Coordinate_X m_TrafficSignPosX;
                                 Gen_val_Coordinate_Y m_TrafficSignPosY;
                                 Gen_val_Coordinate_Z m_TrafficSignPosZ;
                               };

#endif

