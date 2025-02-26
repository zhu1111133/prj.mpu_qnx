/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_core.h>
#include <dia_Routine.h>
#include <dia_RoutineCtrlTimer.h>
#include <dia_HashCalculator.h>

namespace dia {

namespace routines {

// ------------------------------------------------------------------------------------------------

Routine::Routine(
   const std::string&    f_name,
   uint16_t              f_udsRoutineId, // uds subfunction
   RoutineType           f_routineType,  // short-term or long-term
   RoutineMonitoringMode f_monitoringMode
   )
   : ObjectWithUID( f_name ),
     routines::RoutineCtrlTimerClient(),
     mUdsRoutineID( f_udsRoutineId ),
     mType( f_routineType ),
     mStatus( RoutineStatus::UNKNOWN ),
     mTimerMode( f_monitoringMode ),
     mTimerValue( 0 ),
     mTimerCounter( DIA_C_U16_RTCTRL_TIMER_TIMEOUT_INFINITE ),
     mIsResultReady( false )
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

Routine::Routine(
   const std::string&    name,
   uint16_t              udsRoutineID, // uds subfunction
   RoutineMonitoringMode monitoringMode
   )
   : ObjectWithUID( name ),
     routines::RoutineCtrlTimerClient(),
     mUdsRoutineID( udsRoutineID ),
     mType( RoutineType::SHORT_TERM ),
     mStatus( RoutineStatus::UNKNOWN ),
     mTimerMode( monitoringMode ),
     mTimerValue( 0 ),
     mTimerCounter( DIA_C_U16_RTCTRL_TIMER_TIMEOUT_INFINITE ),
     mIsResultReady( false )
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

Routine::~Routine()
{
}

// ------------------------------------------------------------------------------------------------

uint16_t Routine::getRoutineID() const
{
   return mUdsRoutineID;
}

// ------------------------------------------------------------------------------------------------

RoutineType Routine::getType() const
{
   return mType;
}

// ------------------------------------------------------------------------------------------------

RoutineStatus Routine::getStatus() const
{
   return mStatus;
}

// ------------------------------------------------------------------------------------------------

bool Routine::isActive() const
{
   return( ( mStatus == RoutineStatus::IN_PROGRESS ) );
}

// ------------------------------------------------------------------------------------------------

void Routine::setStatus( RoutineStatus newStatus )
{
   static std::map<RoutineStatus, std::string> s_translationTable {
      { RoutineStatus::ABORTED, "ABORTED" },
      { RoutineStatus::COMPLETED_AND_NOK, "COMPLETED_AND_NOK" },
      { RoutineStatus::COMPLETED_AND_OK, "COMPLETED_AND_OK" },
      { RoutineStatus::IDLE, "IDLE" },
      { RoutineStatus::IN_PROGRESS, "IN_PROGRESS" },
      { RoutineStatus::TIMED_OUT, "TIMED_OUT" },
      { RoutineStatus::UNKNOWN, "UNKNOWN" }
   };

   if
   (
      ( s_translationTable.end() != s_translationTable.find( mStatus ) ) &&
      ( s_translationTable.end() != s_translationTable.find( newStatus ) )
   )
   {
      DIA_TR_INF( "set routine status from %s->%s for Routine 0x%04x", s_translationTable[mStatus], s_translationTable[newStatus], getRoutineID() );
   }
   else
   {
      DIA_TR_INF( "set routine status from  %u->%u for Routine 0x%04x", static_cast<uint32_t>( mStatus ), static_cast<uint32_t>( newStatus ), getRoutineID() );
   }

   mStatus = newStatus;
}

// ------------------------------------------------------------------------------------------------

RoutineMonitoringMode Routine::getMonitoringMode() const
{
   return mTimerMode;
}

// ------------------------------------------------------------------------------------------------

void Routine::setMonitoringMode( RoutineMonitoringMode mode, uint8_t timerValue )
{
   mTimerMode  = mode;
   mTimerValue = timerValue;
}

// ------------------------------------------------------------------------------------------------

uint8_t Routine::getUdsTimerValue() const
{
   return mTimerValue;
}

// ------------------------------------------------------------------------------------------------

uint8_t Routine::mapStatus2UDSResult() const
{
   return mapStatus2UDSResult( mStatus );
}

// ------------------------------------------------------------------------------------------------

uint8_t Routine::mapStatus2UDSResult( RoutineStatus Status )
{
   uint8_t retVal = 0xFF;

   switch( Status )
   {
      case RoutineStatus::UNKNOWN:
         retVal = 0xFF;
         break;

      case RoutineStatus::IDLE:
         retVal = 0xFF;
         break;

      case RoutineStatus::IN_PROGRESS:
         retVal = 0x03;
         break;

      case RoutineStatus::COMPLETED_AND_OK:
         retVal = 0x00;
         break;

      case RoutineStatus::COMPLETED_AND_NOK:
         retVal = 0x01;
         break;

      case RoutineStatus::ABORTED:
         retVal = 0x02;
         break;

      case RoutineStatus::STOPPED:
         retVal = 0x04;
         break;

      case RoutineStatus::TIMED_OUT:
         retVal = 0xFF;
         break;

      default:
         retVal = 0xFF;
         break;
   }
   DIA_TR_INF( "status=%u uds=0x%02x", static_cast<uint32_t>( Status ), retVal );

   return retVal;
}

// ------------------------------------------------------------------------------------------------

void Routine::vInitialize()
{
   mResults.clear();
   mIsResultReady = false;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Routine::onTimerTickRoutineCtrl()
{
   DIA_TR_SCOPE();
   tDiaResult retCode = DIA_SUCCESS;

   if( ( mTimerCounter > 0U ) && ( mTimerCounter != DIA_C_U16_RTCTRL_TIMER_TIMEOUT_INFINITE ) )
   {
      mTimerCounter--;

      if( 0U == mTimerCounter )
      {
         // timer for this signal is elapsed
         vOnRoutineTimeout();
         retCode = DIA_E_TIMEOUT;
      }
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

void Routine::vSetTimer( uint16_t seconds )
{
   mTimerCounter = seconds;
}

// ------------------------------------------------------------------------------------------------

void Routine::vOnRoutineTimeout()
{
   DIA_TR_INF( "dia::Routine::TimerElapsed !!" );

   std::vector<uint8_t> params;

   // notify the HMI to switch off the test screen and update the signal status
   (void) stop( params );
}

// ------------------------------------------------------------------------------------------------

RoutineMultipleStartTriggerSupport Routine::getMultipleStartTriggerSupported()
{
   return m_multipleStartTriggerSupported;
}

// ------------------------------------------------------------------------------------------------

void Routine::setMultipleStartTriggerSupported( RoutineMultipleStartTriggerSupport f_option )
{
   DIA_TR_INF( "Routine 0x%02X multiple start trigger is %s", mUdsRoutineID, ( ( f_option == RoutineMultipleStartTriggerSupport::DISABLED ) ? "disabled" : "enabled" ) );
   m_multipleStartTriggerSupported = f_option;
}

// ------------------------------------------------------------------------------------------------

} // namespace routines

} // namespace dia
