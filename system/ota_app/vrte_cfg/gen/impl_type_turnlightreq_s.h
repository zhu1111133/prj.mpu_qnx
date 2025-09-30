#ifndef IMPL_TYPE_TURNLIGHTREQ_S_H
#define IMPL_TYPE_TURNLIGHTREQ_S_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_turnlightreq_s.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_turnlightreq_cmd.h"
#include "impl_type_turnlightreq_cycle.h"
#include "impl_type_turnlightreq_interval.h"
#include "impl_type_turnlightreq_offtime.h"
#include "impl_type_turnlightreq_ontime.h"
#include "impl_type_turnlightreq_priority.h"
#include "impl_type_turnlightreq_source.h"
#include "impl_type_turnlightreq_target.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using TurnLightReq_S = struct TurnLightReq_S {
                          TurnLightReq_Target m_Target;
                          TurnLightReq_Cmd m_Cmd;
                          TurnLightReq_Ontime m_Ontime;
                          TurnLightReq_Offtime m_Offtime;
                          TurnLightReq_Cycle m_Cycle;
                          TurnLightReq_Interval m_Interval;
                          TurnLightReq_Priority m_Priority;
                          TurnLightReq_Source m_Source;
                        };

#endif

