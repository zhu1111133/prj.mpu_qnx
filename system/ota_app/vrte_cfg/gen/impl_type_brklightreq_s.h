#ifndef IMPL_TYPE_BRKLIGHTREQ_S_H
#define IMPL_TYPE_BRKLIGHTREQ_S_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_brklightreq_s.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_brklightreq_cmd.h"
#include "impl_type_brklightreq_cycle.h"
#include "impl_type_brklightreq_interval.h"
#include "impl_type_brklightreq_offtime.h"
#include "impl_type_brklightreq_ontime.h"
#include "impl_type_brklightreq_priority.h"
#include "impl_type_brklightreq_source.h"
#include "impl_type_brklightreq_target.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using BrkLightReq_S = struct BrkLightReq_S {
                         BrkLightReq_target m_target;
                         BrkLightReq_Cmd m_Cmd;
                         BrkLightReq_Ontime m_Ontime;
                         BrkLightReq_Offtime m_Offtime;
                         BrkLightReq_Cycle m_Cycle;
                         BrkLightReq_Interval m_Interval;
                         BrkLightReq_Priority m_Priority;
                         BrkLightReq_Source m_Source;
                       };

#endif

