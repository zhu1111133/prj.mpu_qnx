#ifndef IMPL_TYPE_ADAS_STRT_TRAFFICLIGHT_H
#define IMPL_TYPE_ADAS_STRT_TRAFFICLIGHT_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_trafficlight.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_gen_val_coordinate_x.h"
#include "impl_type_gen_val_coordinate_y.h"
#include "impl_type_gen_val_coordinate_z.h"
#include "impl_type_adas_enum_trafficlightcolor.h"
#include "impl_type_adas_enum_trafficlighttype.h"
#include "impl_type_adas_val_trafficlightcountdownnumber.h"
#include "impl_type_gen_val_id.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 9, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_TrafficLight = struct ADAS_strt_TrafficLight {
                                  Gen_val_ID m_trafficLightId;
                                  ADAS_enum_TrafficLightType m_trafficLightType;
                                  ADAS_enum_TrafficLightColor m_trafficLightColor;
                                  ADAS_val_TrafficLightCountdownNumber m_remainingTime;
                                  Gen_val_Coordinate_X m_TrafficLightPosX;
                                  Gen_val_Coordinate_Y m_TrafficLightPosY;
                                  Gen_val_Coordinate_Z m_TrafficLightPosZ;
                                };

#endif

