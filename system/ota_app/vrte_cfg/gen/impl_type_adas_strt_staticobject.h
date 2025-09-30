#ifndef IMPL_TYPE_ADAS_STRT_STATICOBJECT_H
#define IMPL_TYPE_ADAS_STRT_STATICOBJECT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_staticobject.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_gen_val_coordinate_x.h"
#include "impl_type_gen_val_coordinate_y.h"
#include "impl_type_gen_val_yaw.h"
#include "impl_type_adas_enum_staticobjecttype.h"
#include "impl_type_adas_val_laneid.h"
#include "impl_type_adas_val_timestampnsec.h"
#include "impl_type_gen_val_id.h"
#include "impl_type_gen_val_length.h"
#include "impl_type_gen_val_width.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 11, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_StaticObject = struct ADAS_strt_StaticObject {
                                  Gen_val_ID m_objectId;
                                  ADAS_enum_StaticObjectType m_objectType;
                                  Gen_val_Coordinate_X m_objectPoseX;
                                  Gen_val_Coordinate_Y m_objectPoseY;
                                  Gen_val_Yaw m_objectYaw;
                                  Gen_val_Length m_objectLength;
                                  Gen_val_Width m_objecWidth;
                                  ADAS_val_timestampnSec m_timestampnSec;
                                  ADAS_val_laneID m_laneID;
                                };

#endif

