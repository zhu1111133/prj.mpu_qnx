#ifndef IMPL_TYPE_ICC_STRT_VPAFCNOPERATING_H
#define IMPL_TYPE_ICC_STRT_VPAFCNOPERATING_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_icc_strt_vpafcnoperating.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_icc_enum_vpaoperationid.h"
#include "impl_type_icc_enum_vpasubmodreq.h"
#include "impl_type_icc_strt_vpaselectzoneinfo.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ICC_strt_VpaFcnOperating = struct ICC_strt_VpaFcnOperating {
                                    ICC_enum_VPAOperationId m_VPAOperationId;
                                    ICC_strt_VpaSelectZoneInfo m_VPASelectZoneInfo;
                                    ICC_enum_VPASubModReq m_VPASubModReq;
                                  };

#endif

