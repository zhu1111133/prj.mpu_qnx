#ifndef IMPL_TYPE_ADAS_STRT_DYNAMICOBJECT_H
#define IMPL_TYPE_ADAS_STRT_DYNAMICOBJECT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_dynamicobject.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_val_vehiclespd.h"
#include "impl_type_gen_val_coordinate_x.h"
#include "impl_type_gen_val_coordinate_y.h"
#include "impl_type_gen_val_yaw.h"
#include "impl_type_adas_enum_dynamicobjecttype.h"
#include "impl_type_adas_enum_lightstatus.h"
#include "impl_type_adas_enum_objectcolor.h"
#include "impl_type_adas_val_laneid.h"
#include "impl_type_adas_val_timestampnsec.h"
#include "impl_type_gen_val_id.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 13, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_DynamicObject = struct ADAS_strt_DynamicObject {
                                   Gen_val_ID m_objectId;
                                   ADAS_enum_DynamicObjectType m_objectType;
                                   ADAS_enum_LightStatus m_lightStatus;
                                   Gen_val_Coordinate_X m_objectPoseX;
                                   Gen_val_Coordinate_Y m_objectPoseY;
                                   Gen_val_Yaw m_objectYaw;
                                   ADAS_enum_ObjectColor m_objectColor;
                                   ADAS_val_vehicleSpd m_objectVelocityX;
                                   ADAS_val_vehicleSpd m_objectVelocityY;
                                   ADAS_val_timestampnSec m_timestampnSec;
                                   ADAS_val_laneID m_laneID;
                                 };

#endif

