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
 * \\file  crbdiagmonitor_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CRbDiagMonitor
 *
 */
#ifndef SERVICE_CRBDIAGMONITOR_H_INCLUDED
#define SERVICE_CRBDIAGMONITOR_H_INCLUDED

#include <stdint.h>
#include <stdio.h>
#include <vector>
#include <string>
#include "ara/com/types.h"
#include "ara/com/exceptions.hpp"
//------------------
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/impl_type_einitmonitorreason.h"
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/impl_type_erbdiagmonitoraction.h"


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace monitor {

class CRbDiagMonitor
{
public:
   static const ara::com::ServiceIdentifier& GetServiceIdentifier()
   {
      static const ara::com::ServiceIdentifier identifier = "crbdiagmonitor";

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

} // namespace monitor

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
