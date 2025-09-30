#ifndef IMPL_TYPE_FRONTWIPERREQ_S_H
#define IMPL_TYPE_FRONTWIPERREQ_S_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_frontwiperreq_s.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_frontwiperreq_command.h"
#include "impl_type_frontwiperreq_priority.h"
#include "impl_type_frontwiperreq_senslevel.h"
#include "impl_type_frontwiperreq_source.h"
#include "impl_type_frontwiperreq_target.h"
#include "impl_type_frontwiperreq_wiperlevel.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 8, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using FrontWiperReq_S = struct FrontWiperReq_S {
                           FrontWiperReq_target m_target;
                           FrontWiperReq_command m_cmd;
                           FrontWiperReq_priority m_priority;
                           FrontWiperReq_source m_source;
                           FrontWiperReq_sensLevel m_sensLvl;
                           FrontWiperReq_wiperLevel m_wipLvl;
                         };

#endif

