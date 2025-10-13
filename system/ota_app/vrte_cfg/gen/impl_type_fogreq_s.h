#ifndef IMPL_TYPE_FOGREQ_S_H
#define IMPL_TYPE_FOGREQ_S_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_fogreq_s.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_fogreq_cmd.h"
#include "impl_type_fogreq_priority.h"
#include "impl_type_fogreq_source.h"
#include "impl_type_fogreq_target.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using FogReq_S = struct FogReq_S {
                    FogReq_target m_target;
                    FogReq_Cmd m_Cmd;
                    FogReq_Priority m_Priority;
                    FogReq_Source m_Source;
                  };

#endif

