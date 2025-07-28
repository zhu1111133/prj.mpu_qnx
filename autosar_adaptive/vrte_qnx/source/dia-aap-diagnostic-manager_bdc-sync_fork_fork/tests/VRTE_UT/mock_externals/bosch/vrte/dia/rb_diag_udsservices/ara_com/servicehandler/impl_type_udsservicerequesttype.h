#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_IMPL_TYPE_UDSSERVICEREQUESTTYPE_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_IMPL_TYPE_UDSSERVICEREQUESTTYPE_H_INCLUDED

/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_udsservicerequesttype.h
 * \\authors This file was generated with VRTE DataTypes Generator
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

using UdsServiceRequestType = enum class UdsServiceRequestType:uint8_t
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
   ExecuteReset                = 13U
};

} // namespace servicehandler

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_IMPL_TYPE_UDSSERVICEREQUESTTYPE_H_INCLUDED
