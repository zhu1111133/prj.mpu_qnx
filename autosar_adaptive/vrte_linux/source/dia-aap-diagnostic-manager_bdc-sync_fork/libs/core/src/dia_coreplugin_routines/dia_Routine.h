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
#ifndef __INCLUDED_DIA_ROUTINE__
#define __INCLUDED_DIA_ROUTINE__

#include <dia_core.h>
#include <dia_routines.h>
#include <dia_RoutineCtrlTimerClient.h>
#include <vector>

namespace dia {

namespace routines {

constexpr uint32_t DIA_C_U32_ROUTINE_CONTROL_MAX_PROCESSING_TIME_DEFAULT = 10000U;

////////////////////////////////////////////////////////////////////////////////
//
//
//
////////////////////////////////////////////////////////////////////////////////

class Routine
   : public ukernel::ObjectWithUID,
     public RoutineCtrlTimerClient
{
public:
   Routine( void ) = delete;

   //! class constructor
   Routine(
      const std::string&    name,
      uint16_t              udsRoutineID,
//      dia_eRoutineID ID, // unique internal identifier
      RoutineType           routineType = RoutineType::SHORT_TERM, // short-term or long-term
      RoutineMonitoringMode monitoring  = RoutineMonitoringMode::NOT_SUPPORTED
      );

   Routine(
      const std::string&    name,
      uint16_t              udsRoutineID, // uds subfunction
//      dia_eRoutineType routineType=DIA_EN_RTCTRL_TYPE_SHORT_TERM, // short-term or long-term
      RoutineMonitoringMode monitoring = RoutineMonitoringMode::NOT_SUPPORTED
      );

//   dia_Routine (
//      const std::string& name,
//      uint16_t udsID, // uds subfunction
//      dia_eRoutineType routineType=DIA_EN_RTCTRL_TYPE_SHORT_TERM, // short-term or long-term
//      dia_eRoutineCtrlMonitoringMode monitoring=NOT_SUPPORTED
//      );

   //! class destructor
   ~Routine() override;

   virtual tDiaResult setup()
   {
      return DIA_SUCCESS;
   }

   virtual tDiaResult shutdown()
   {
      return DIA_SUCCESS;
   }

//   //! retrieve the levels name
//   virtual const char* getName ( void ) const;
   //! return the type of the signal
   virtual uint16_t getRoutineID() const;

   //! return the type of the signal
//   //virtual dia_eRoutineID eGetID ( void ) const;

   //! return the type of the signal
   virtual RoutineType getType() const;

   //! return true if the subfunction RequestResult is supported as UDS request
   virtual bool isSubfunctionRequestResultSupported() const
   {
      return mType != RoutineType::SHORT_TERM;
   }

   //! return true if the subfunction Stop is supported as UDS request
   virtual bool isSubfunctionStopSupported() const
   {
      return mType != RoutineType::SHORT_TERM;
   }

   //! get the status of the IOCtrl signal
   virtual RoutineStatus getStatus() const;

   //! set the status of the IOCtrl signal
   virtual void setStatus( RoutineStatus newStatus );

   //! return the timer mode for the signal
   virtual RoutineMonitoringMode getMonitoringMode() const;

   //! set the control mode for the signal
   virtual void setMonitoringMode( RoutineMonitoringMode mode, uint8_t timerValue = DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE );

   //! retrieve the value of the maximum processing time in ms
   virtual uint32_t getMaxProcessingTime() const
   {
      return DIA_C_U32_ROUTINE_CONTROL_MAX_PROCESSING_TIME_DEFAULT;
   }

   //! start the specified routine
   virtual tDiaResult start( std::vector<uint8_t>& params, uint8_t timerValue = DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) = 0; //lint !e1735 Info: verified that subclasses use same default parameter

   //! stop the specified routine
   virtual tDiaResult stop( std::vector<uint8_t>& /*params*/ )
   {
      return DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED;
   }

   //! return control back to the ECU for the specified signal
   virtual tDiaResult requestResultWithOptionRecord( std::vector<uint8_t>& /*params*/ )
   {
      return DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED;
   }

   //! return control back to the ECU for the specified signal
   virtual tDiaResult requestResult( std::vector<uint8_t>& results ) = 0;

   //! check if the routine specific timer is elapsed
// virtual bool bIsTimerElapsed ( void ) const;

   //! return the timer value for this routine
   virtual uint8_t getUdsTimerValue() const;

   //! overloaded method called by the timer after a timer tick (resolution 1s)
   tDiaResult onTimerTickRoutineCtrl() override;

   //! handle the elapsed short term adjustment timer
   virtual void vOnRoutineTimeout();

   //! handle timeout from UDS session object
   virtual void vOnServiceTimeout()
   {
      DIA_TR_SCOPE();
   }

   //! \brief Cancel serivice
   //!
   //! \details handle cancellation from UDS session object
   virtual void vOnServiceCancel()
   {
      DIA_TR_SCOPE();
   }

   //! check if the result of the request is available
//   virtual bool bIsResultReady ( void ) const;
   //! check if the result of the request is available
   virtual bool isResultReady() const
   {
      return mIsResultReady;
   }

   //! check if the result of the request is available
   virtual void setResultReady( bool mode = true )
   {
      mIsResultReady = mode;
   }

   //! set the timer for this signal (specified in seconds
   virtual void vSetTimer( uint16_t seconds );

   //! get the status of the routine control
//   RoutineStatus getStatus ( void ) const { return getStatus(); }
//   //! set the status of the routine control
//   virtual void setStatus ( RoutineStatus newStatus ) { return setStatus(newStatus); }


protected:
   //! initialize the routine before we start processing
   virtual void vInitialize();

   //! Map the routines current mStatus to an UDS result code
   virtual uint8_t mapStatus2UDSResult() const;

   //! Map the given status to an UDS result code
   static uint8_t mapStatus2UDSResult( RoutineStatus status );

protected:
//   //! name of the routine
//   const char* mName;
   //! uds identifier
   uint16_t mUdsRoutineID;
   //! unique internal identifier
   //dia_eRoutineID mID;
   //! unique ioctrl identifier
//   UID mUID;
   //! type of the signal
   RoutineType mType;
   //! status of the signal
   RoutineStatus mStatus;
   //! specifies if remote control is only used for a short term adjustment
   RoutineMonitoringMode mTimerMode;
   //! timer value delivered via the UDS request
   uint8_t mTimerValue;
   //! timer counter decremented by the IOCtrlTimer
   uint16_t mTimerCounter;
   //! routine results
   std::vector<uint8_t> mResults;
   //! flag to indicate if we are waiting for a result (e.g. from a component)
   bool mIsResultReady;
};

} // namespace routines

} // namespace dia
#endif /* __INCLUDED_DIA_ROUTINE__ */
