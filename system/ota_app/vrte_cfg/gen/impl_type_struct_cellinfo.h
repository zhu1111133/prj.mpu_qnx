#ifndef IMPL_TYPE_STRUCT_CELLINFO_H
#define IMPL_TYPE_STRUCT_CELLINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_struct_cellinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_cid.h"
#include "impl_type_count.h"
#include "impl_type_enum_result.h"
#include "impl_type_lac.h"
#include "impl_type_strvar_mcc.h"
#include "impl_type_strvar_mnc.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 8, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using Struct_Cellinfo = struct Struct_Cellinfo {
                           Count m_Count;
                           StrVar_MCC m_MCC;
                           StrVar_MNC m_MNC;
                           LAC m_LAC;
                           CID m_CID;
                           Enum_Result m_Result;
                         };

#endif

