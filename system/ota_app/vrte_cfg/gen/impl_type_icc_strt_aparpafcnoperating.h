#ifndef IMPL_TYPE_ICC_STRT_APARPAFCNOPERATING_H
#define IMPL_TYPE_ICC_STRT_APARPAFCNOPERATING_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_icc_strt_aparpafcnoperating.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_enum_apamodereq.h"
#include "impl_type_icc_enum_apaoperationid.h"
#include "impl_type_icc_enum_apapocdirection.h"
#include "impl_type_icc_uint16_selectslotid.h"
#include "impl_type_icc_strt_apafreeslotinfo.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ICC_strt_ApaRpaFcnOperating = struct ICC_strt_ApaRpaFcnOperating {
                                       ICC_enum_ApaOperationId m_ApaOperationId;
                                       ICC_enum_ApaModeReq m_ApaModeReq;
                                       ICC_uint16_SelectSlotID m_ApaSelectSlotID;
                                       ICC_enum_ApaPocDirection m_ApaPocDirection;
                                       ICC_strt_ApaFreeSlotInfo m_ApaFreeSlotInfo;
                                     };

#endif

