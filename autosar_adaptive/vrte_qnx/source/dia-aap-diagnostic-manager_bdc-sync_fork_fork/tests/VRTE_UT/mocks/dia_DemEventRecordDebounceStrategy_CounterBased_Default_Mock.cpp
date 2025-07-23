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
#include "dia_DemEventRecordDebounceStrategy_CounterBased_Default.h"

namespace dia {
namespace dem {

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

// AUTOSAR R19-03: SWS_DM_00021
bool DebounceStrategy_CounterBased_Default::fail( )
{
   DIA_TR_SCOPE( );

   m_Counter = m_CounterFailedThreshold;

   return true;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

// AUTOSAR R19-03: SWS_DM_00019, SWS_DM_00022, SWS_DM_00025
// ISO 14229-1 2013: m_Counter will never be bigger than m_CounterFailedThreshold
bool DebounceStrategy_CounterBased_Default::prefail( )
{
   DIA_TR_SCOPE( );
   bool retValue{ false };

   // check if we should set our counter to Up value
   if ( m_CounterJumpUp )
   {
      if ( m_Counter < m_CounterJumpUpValue )
      {
         m_Counter = m_CounterJumpUpValue;
      }
   }

   m_Counter = m_Counter + m_CounterIncrementStepSize;

   // If internal debounce counter is greater or equal to m_CounterFailedThreshold, we shall process the event as FAILED.
   // m_Counter should never be bigger than m_CounterFailedThreshold
   if ( m_CounterFailedThreshold <= m_Counter )
   {
      m_Counter = m_CounterFailedThreshold;
      retValue  = true;
   }

   DIA_TR_INF( "m_Counter = %d, returning %d", m_Counter, retValue );
   return retValue;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

// AUTOSAR R19-03: SWS_DM_00029
bool DebounceStrategy_CounterBased_Default::pass( )
{
   DIA_TR_SCOPE( );

   m_Counter = m_CounterPassedThreshold;

   return true;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

// AUTOSAR R19-03: SWS_DM_00020, SWS_DM_00023, SWS_DM_00025
// ISO 14229-1 2013: m_Counter will never be smaller than m_CounterPassedThreshold
bool DebounceStrategy_CounterBased_Default::prepass( )
{
   DIA_TR_SCOPE( );
   bool retValue{ false };

   // check if we should set our counter to Down value
   if ( m_CounterJumpDown )
   {
      if ( m_Counter > m_CounterJumpDownValue )
      {
         m_Counter = m_CounterJumpDownValue;
      }
   }

   m_Counter = m_Counter - m_CounterDecrementStepSize;

   // If internal debounce counter is smaller or equal to m_CounterPassedThreshold, we shall process the event as PASSED
   // m_Counter should never be smaller than m_CounterPassedThreshold
   if ( m_CounterPassedThreshold >= m_Counter )
   {
      m_Counter = m_CounterPassedThreshold;
      retValue  = true;
   }

   DIA_TR_INF( "m_Counter = %d, returning %d", m_Counter, retValue );
   return retValue;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

int8_t DebounceStrategy_CounterBased_Default::getFaultDetectionCounter( ) const
{
   DIA_TR_SCOPE( );

   // Map the m_Counter (our internal counter) to the corresponding UDS FDC.
   //  - map from [m_CounterFailedThreshold, m_CounterPassedThreshold] to [m_UDSTestThresholdPrePassed (-128), m_UDSTestThresholdPreFailed (127)].
   int32_t const range{ m_CounterFailedThreshold - m_CounterPassedThreshold };

   int32_t const temp{ m_UDSTestThresholdRange * ( ( m_Counter - static_cast<int32_t>( m_CounterPassedThreshold ) ) ) +
                       ( static_cast<int32_t>( m_UDSTestThresholdPrePassed ) * range ) };

   int8_t returnValue{ 0 };

   // check to prevent division be 0
   if ( 0 != range )
   {
      returnValue = static_cast<int8_t>( temp / range );
   }
   else
   {
      // to prevent division by 0, we will return max value or min value
      if ( 0 <= temp )
      {
         returnValue = m_UDSTestThresholdPreFailed;
      }
      else
      {
         returnValue = m_UDSTestThresholdPrePassed;
      }
   }

   return returnValue;
}

} // namespace dem
} // namespace dia
