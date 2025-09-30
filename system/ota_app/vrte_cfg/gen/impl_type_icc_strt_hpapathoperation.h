#ifndef IMPL_TYPE_ICC_STRT_HPAPATHOPERATION_H
#define IMPL_TYPE_ICC_STRT_HPAPATHOPERATION_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_icc_strt_hpapathoperation.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_enum_pathoperationid.h"
#include "impl_type_icc_enum_setpathlabel.h"
#include "impl_type_icc_uint8_pathid.h"
#include "impl_type_icc_string_setpathname.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 6, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ICC_strt_HPAPathOperation = struct ICC_strt_HPAPathOperation {
                                     ICC_enum_PathOperationId m_PathOperationId;
                                     ICC_uint8_PathId m_PathId;
                                     ICC_string_SetPathName m_SetPathName;
                                     ICC_enum_SetPathLabel m_SetPathLabel;
                                   };

#endif

