#ifndef IMPL_TYPE_HIGHBEAMREQ_S_H
#define IMPL_TYPE_HIGHBEAMREQ_S_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_highbeamreq_s.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_highbeamreq_cmd.h"
#include "impl_type_highbeamreq_priority.h"
#include "impl_type_highbeamreq_source.h"
#include "impl_type_highbeamreq_target.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using HighBeamReq_S = struct HighBeamReq_S {
                         HighBeamReq_target m_target;
                         HighBeamReq_Cmd m_Cmd;
                         HighBeamReq_Priority m_Priority;
                         HighBeamReq_Source m_Source;
                       };

#endif

