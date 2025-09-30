#ifndef IMPL_TYPE_ADAS_STRT_UNOPFUNCTIONINFO_H
#define IMPL_TYPE_ADAS_STRT_UNOPFUNCTIONINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_unopfunctioninfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_enum_intersectiondribehavior.h"
#include "impl_type_adas_enum_sidepassconfirmreq.h"
#include "impl_type_adas_enum_sidepassst.h"
#include "impl_type_adas_enum_unopscenariosreminder.h"
#include "impl_type_adas_enum_unopsts.h"
#include "impl_type_gen_enum_onoffsts.h"
#include "impl_type_adas_arr_trafficlight.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 9, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_UNOPfunctionInfo = struct ADAS_strt_UNOPfunctionInfo {
                                      ADAS_enum_UNOPSts m_UNOPSts;
                                      ADAS_enum_SidePassConfirmReq m_SidePassConfirmReq;
                                      ADAS_enum_SidePassSt m_SidePassSt;
                                      ADAS_enum_IntersectionDriBehavior m_IntersectionDriBehavior;
                                      ADAS_enum_UNOPScenariosReminder m_UNOPScenariosReminder;
                                      ADAS_arr_TrafficLight m_UrbanTrafficLight;
                                      Gen_enum_OnOffSts m_TLRFcnSts;
                                    };

#endif

