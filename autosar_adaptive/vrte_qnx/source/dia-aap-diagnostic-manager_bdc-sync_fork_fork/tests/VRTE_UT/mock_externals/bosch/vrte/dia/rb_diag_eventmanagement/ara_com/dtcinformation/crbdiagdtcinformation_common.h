/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */
/**
 * \\file  crbdiagdtcinformation_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CRbDiagDTCInformation
 *
 */
#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_DTCINFORMATION_CRBDIAGDTCINFORMATION_COMMON_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_DTCINFORMATION_CRBDIAGDTCINFORMATION_COMMON_H_INCLUDED

#include <stdint.h>
#include <stdio.h>
#include <vector>
#include <string>
#include "ara/com/types.h"
//------------------
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/impl_type_common.h"
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/impl_type_dtctype.h"
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/impl_type_dtcgrouptype.h"
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/impl_type_udsdtcstatusbytetype.h"
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/impl_type_dtcstatuschangedtype.h"
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/impl_type_snapshotrecordupdatedtype.h"


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace dtcinformation {

/**
 * Definition of output structures for methods
 */
/** Output structure for GetCurrentStatus **/
using OutputGetCurrentStatus = struct OutputGetCurrentStatus
{
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::UdsDTCStatusByteType f_udsDTCStatusByte;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::Common               f_applicationErrorSet;
};

/** Output structure for Clear. **/
using OutputClear = struct OutputClear
{
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::Common f_applicationErrorSet;
};


class CRbDiagDTCInformation
{
public:
   static uint64_t GetServiceIdentifier()
   {
      uint64_t identifier = 0U;

      return identifier;
   }

   static const ara::com::ServiceIdentifier& GetServiceVersion()
   {
      static const ara::com::ServiceVersion version = "0.0";

      return version;
   }

   static bool IsSerialized()
   {
      return false;
   }
};

} // namespace dtcinformation

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_DTCINFORMATION_CRBDIAGDTCINFORMATION_COMMON_H_INCLUDED
