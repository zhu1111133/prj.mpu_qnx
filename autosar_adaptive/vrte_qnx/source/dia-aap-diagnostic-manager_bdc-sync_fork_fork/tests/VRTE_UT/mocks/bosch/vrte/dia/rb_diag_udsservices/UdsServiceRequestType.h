//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_UDSSERVICEREQUESTTYPE_INCLUDED
#define TESTS_VRTE_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_UDSSERVICEREQUESTTYPE_INCLUDED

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

enum class RoutineControlType : uint8_t
{
   RoutineControlStart         = 1U,
   RoutineControlStop          = 2U,
   RoutineControlRequestResult = 3U
};

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection


#endif // TESTS_VRTE_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_UDSSERVICEREQUESTTYPE_INCLUDED
