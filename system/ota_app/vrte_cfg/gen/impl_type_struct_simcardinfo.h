#ifndef IMPL_TYPE_STRUCT_SIMCARDINFO_H
#define IMPL_TYPE_STRUCT_SIMCARDINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_simcardinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_enum_network.h"
#include "impl_type_strvar_msisdn.h"
#include "impl_type_strvar_sim_iccid.h"
#include "impl_type_strvar_sim_imsi.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_SIMCardinfo = struct Struct_SIMCardinfo {
                              Enum_Network m_Network;
                              StrVar_SIM_ICCID m_SIM_ICCID;
                              StrVar_SIM_IMSI m_SIM_IMSI;
                              StrVar_MSISDN m_MSISDN;
                            };

#endif

