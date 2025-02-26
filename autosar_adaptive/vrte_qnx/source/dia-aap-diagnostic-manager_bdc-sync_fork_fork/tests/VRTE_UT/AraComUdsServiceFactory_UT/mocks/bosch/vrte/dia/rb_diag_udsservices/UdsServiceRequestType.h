//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_RBA_DIA_UDSSERVICEREQUESTTYPE_H_
#define LIBS_RB_DIAG_SRC_RBA_DIA_UDSSERVICEREQUESTTYPE_H_

#include <cstdint>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

enum class UdsServiceRequestType : uint8_t
{
   ReadDataByIdentifier        = 1U,
   WriteDataByIdentifier       = 2U,
   RoutineControlStart         = 3U,
   RoutineControlStop          = 4U,
   RoutineControlRequestResult = 5U,
   GenericService              = 6U,
   GetSeed                     = 7U,
   CompareKey                  = 8U,
   Validate                    = 9U,
   Confirmation                = 10U,
   ReadDataElement             = 11U,
   EcuResetRequest             = 12U,
   ExecuteReset                = 13U,
   EnableRapidShutdown         = 14U,
   Authentication              = 15U
};

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
