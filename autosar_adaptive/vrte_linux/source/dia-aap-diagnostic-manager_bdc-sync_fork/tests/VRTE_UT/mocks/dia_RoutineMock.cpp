
#include <dia_core.h>
#include <dia_Routine.h>
#include <dia_RoutineCtrlTimer.h>
#include <dia_HashCalculator.h>

namespace dia {
namespace routines {

Routine::Routine (
      std::string const& name,
      uint16_t udsRoutineID, // uds subfunction
      RoutineType routineType, // short-term or long-term
      RoutineMonitoringMode monitoringMode
   )
   : ObjectWithUID( name ),
     mUdsRoutineID(udsRoutineID),
     mType(routineType),
     mStatus(RoutineStatus::UNKNOWN),
     mTimerMode(monitoringMode),
     mTimerValue(0),
     mTimerCounter(DIA_C_U16_RTCTRL_TIMER_TIMEOUT_INFINITE),
     mIsResultReady(false)
{
   DIA_TR_SCOPE();
}

Routine::Routine (
      std::string const& name,
      uint16_t udsRoutineID, // uds subfunction
      RoutineMonitoringMode monitoringMode
   )
   : ObjectWithUID( name ),
     mUdsRoutineID(udsRoutineID),
     mType(RoutineType::SHORT_TERM),
     mStatus(RoutineStatus::UNKNOWN),
     mTimerMode(monitoringMode),
     mTimerValue(0),
     mTimerCounter(DIA_C_U16_RTCTRL_TIMER_TIMEOUT_INFINITE),
     mIsResultReady(false)
{
   DIA_TR_SCOPE();
}

Routine::~Routine ( void )
{
}

uint16_t
Routine::getRoutineID ( void ) const
{
   return mUdsRoutineID;
}

RoutineType
Routine::getType ( void ) const
{
   return mType;
}

RoutineStatus
Routine::getStatus ( void ) const
{
   return mStatus;
}

void
Routine::setStatus ( RoutineStatus newStatus )
{
   mStatus = newStatus;
}

RoutineMonitoringMode
Routine::getMonitoringMode ( void ) const
{
   return mTimerMode;
}

void
Routine::setMonitoringMode ( RoutineMonitoringMode mode, uint8_t timerValue )
{
   mTimerMode  = mode;
   mTimerValue = timerValue;
}

uint8_t
Routine::getUdsTimerValue ( void ) const
{
   return mTimerValue;
}

uint8_t Routine::mapStatus2UDSResult(void) const
{
   return mapStatus2UDSResult(mStatus);
}

uint8_t Routine::mapStatus2UDSResult(RoutineStatus Status)
{
   uint8_t retVal = 0xFF;
   switch(Status)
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
   return retVal;
}

void
Routine::vInitialize ( void )
{
   mResults.clear();
   mIsResultReady = false;
}

tDiaResult
Routine::onTimerTickRoutineCtrl ( void )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_SUCCESS;

   if ( (mTimerCounter > 0) && (mTimerCounter != DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE) )
   {
      mTimerCounter--;
      if ( mTimerCounter == 0 )
      {
         // timer for this signal is elapsed
         vOnRoutineTimeout();
         retCode = DIA_E_TIMEOUT;
      }
   }

   return retCode;
}

void
Routine::vSetTimer ( uint16_t seconds )
{
   mTimerCounter = seconds;
}

void
Routine::vOnRoutineTimeout ( void )
{
    DIA_TR_INF("dia::Routine::TimerElapsed !!");

    std::vector<uint8_t> params;

    // notify the HMI to switch off the test screen and update the signal status
    (void) stop(params);
}

} // namespace routines
} // namespace dia
