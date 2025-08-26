/*!
 * \file
 *
 * \brief      Event Record Debounce Strategy Interface
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */
#include "dia_DemEventRecordDebounceStrategy_TimerBased_Default.h"

namespace dia {
namespace dem {

bool DebounceStrategy_TimerBased_Default::fail( )
{
   DIA_TR_SCOPE( );
   return true;
}

bool DebounceStrategy_TimerBased_Default::prefail( )
{
   DIA_TR_SCOPE( );
   return true;
}

bool DebounceStrategy_TimerBased_Default::pass( )
{
   DIA_TR_SCOPE( );
   return true;
}

bool DebounceStrategy_TimerBased_Default::prepass( )
{
   DIA_TR_SCOPE( );
   return true;
}

} // namespace dem
} // namespace dia
