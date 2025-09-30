#ifndef IMPL_TYPE_HORNREQ_S_H
#define IMPL_TYPE_HORNREQ_S_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_hornreq_s.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_hornreq_cmd.h"
#include "impl_type_hornreq_cycle.h"
#include "impl_type_hornreq_interval.h"
#include "impl_type_hornreq_offtime.h"
#include "impl_type_hornreq_ontime.h"
#include "impl_type_hornreq_priority.h"
#include "impl_type_hornreq_source.h"
#include "impl_type_hornreq_target.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 10, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using HornReq_S = struct HornReq_S {
                     HornReq_target m_target;
                     HornReq_Cmd m_Cmd;
                     HornReq_Ontime m_Ontime;
                     HornReq_Offtime m_Offtime;
                     HornReq_Cycle m_Cycle;
                     HornReq_Interval m_Interval;
                     HornReq_Priority m_Priority;
                     HornReq_Source m_Source;
                   };

#endif

