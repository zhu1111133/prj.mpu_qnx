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
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_core.h>
#include <dia_Routine.h>
#include <dia_RoutineCtrlTimer.h>
#include <dia_HashCalculator.h>

namespace dia {

namespace routines {

////////////////////////////////////////////////////////////////////////////////
//
//
//
////////////////////////////////////////////////////////////////////////////////

Routine::Routine(
   const std::string&    name,
   uint16_t              udsRoutineID, // uds subfunction
//      RoutineID /*routineID */, // unique internal identifier
   RoutineType           routineType,  // short-term or long-term
   RoutineMonitoringMode monitoringMode
   )
   : ObjectWithUID( name ),
     routines::RoutineCtrlTimerClient(),
     mUdsRoutineID( udsRoutineID ),
     mType( routineType ),
     mStatus( RoutineStatus::UNKNOWN ),
     mTimerMode( monitoringMode ),
     mTimerValue( 0 ),
     mTimerCounter( DIA_C_U16_RTCTRL_TIMER_TIMEOUT_INFINITE ),
     mIsResultReady( false )
{
   DIA_TR_SCOPE();
//   mUID = dia_getHashCodeFromString(mName);
}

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
//   mUID = dia_getHashCodeFromString(mName);
}

//dia_Routine::dia_Routine ( const std::string& name, uint16_t udsID, dia_eRoutineType routineType, dia_eRoutineCtrlMonitoringMode monitoringMode )
//   : mName(name.c_str()),
//     mUdsID(udsID),
//     mType(routineType),
//     mStatus(DIA_EN_RTCTRL_STATUS_UNKNOWN),
//     mTimerMode(monitoringMode),
//     mTimerValue(0),
//     mTimerCounter(DIA_C_U16_RTCTRL_TIMER_TIMEOUT_INFINITE),
//     mIsResultReady(false)
//{
//   DIA_TR_SCOPE();
//   mUID = dia_getHashCodeFromString(mName);
//}

//-----------------------------------------------------------------------------

Routine::~Routine()
{
//   mName = 0;
}

//-----------------------------------------------------------------------------

//const char*
//Routine::getName ( void ) const
//{
//   return mName;
//}

//-----------------------------------------------------------------------------

uint16_t Routine::getRoutineID() const
{
   return mUdsRoutineID;
}

//-----------------------------------------------------------------------------

//UID
//Routine::getUID ( void ) const
//{
//   return mUID;
//}

//-----------------------------------------------------------------------------

RoutineType Routine::getType() const
{
   return mType;
}

//-----------------------------------------------------------------------------

RoutineStatus Routine::getStatus() const
{
   DIA_TR_INF( "getStatus: %u", static_cast<uint32_t>( mStatus ) );

   return mStatus;
}

//-----------------------------------------------------------------------------

void Routine::setStatus( RoutineStatus newStatus )
{
   DIA_TR_INF( "setStatus: %u->%u", static_cast<uint32_t>( mStatus ), static_cast<uint32_t>( newStatus ) );
   mStatus = newStatus;
}

//-----------------------------------------------------------------------------

RoutineMonitoringMode Routine::getMonitoringMode() const
{
   return mTimerMode;
}

//-----------------------------------------------------------------------------

void Routine::setMonitoringMode( RoutineMonitoringMode mode, uint8_t timerValue )
{
   mTimerMode  = mode;
   mTimerValue = timerValue;
}

//------------------------------------------------------------------------------

uint8_t Routine::getUdsTimerValue() const
{
   return mTimerValue;
}

//-----------------------------------------------------------------------------

//bool
//Routine::bIsResultReady ( void ) const
//{
//   return mIsResultReady;
//}

//-----------------------------------------------------------------------------

uint8_t Routine::mapStatus2UDSResult() const
{
   return mapStatus2UDSResult( mStatus );
}

//-----------------------------------------------------------------------------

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

//-----------------------------------------------------------------------------

void Routine::vInitialize()
{
   mResults.clear();
   mIsResultReady = false;
}

//------------------------------------------------------------------------------

tDiaResult Routine::onTimerTickRoutineCtrl()
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_SUCCESS;

   if( ( mTimerCounter > 0 ) && ( mTimerCounter != DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) )
   {
      mTimerCounter--;

      if( mTimerCounter == 0 )
      {
         // timer for this signal is elapsed
         vOnRoutineTimeout();
         retCode = DIA_E_TIMEOUT;
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

void Routine::vSetTimer( uint16_t seconds )
{
   mTimerCounter = seconds;
}

//------------------------------------------------------------------------------

void Routine::vOnRoutineTimeout()
{
   DIA_TR_INF( "dia::Routine::TimerElapsed !!" );

   std::vector<uint8_t> params;

   // notify the HMI to switch off the test screen and update the signal status
   (void) stop( params );
}

} // namespace routines

} // namespace dia
