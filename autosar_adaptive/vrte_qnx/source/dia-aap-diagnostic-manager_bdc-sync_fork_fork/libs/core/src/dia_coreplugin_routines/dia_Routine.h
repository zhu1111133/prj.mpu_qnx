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
#ifndef DIA_COREPLUGINROUTINES_DIA_ROUTINE_H_INCLUDED
#define DIA_COREPLUGINROUTINES_DIA_ROUTINE_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_routines.h>
#include <dia_RoutineCtrlTimerClient.h>

// C++ standard library headers
#include <vector>

namespace dia {

namespace ukernel {

class Message;

}

namespace routines {

constexpr uint32_t DIA_C_U32_ROUTINE_CONTROL_MAX_PROCESSING_TIME_DEFAULT { 10000U };

class Routine
   : public ukernel::ObjectWithUID,
     public RoutineCtrlTimerClient
{
public:
   Routine( void ) = delete;

   //! class constructor
   Routine(
      const std::string&    f_name,
      uint16_t              f_udsRoutineId,
      RoutineType           f_routineType = RoutineType::SHORT_TERM, // short-term or long-term
      RoutineMonitoringMode f_monitoring  = RoutineMonitoringMode::NOT_SUPPORTED
      );

   Routine(
      const std::string&    f_name,
      uint16_t              f_udsRoutineId, // uds subfunction
      RoutineMonitoringMode f_monitoring = RoutineMonitoringMode::NOT_SUPPORTED
      );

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

   //! return the type of the signal
   virtual uint16_t getRoutineID() const;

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

   //! Returns if the routine is active and could be stopped
   virtual bool isActive() const;

   //! set the status of the IOCtrl signal
   virtual void setStatus( RoutineStatus f_newStatus );

   virtual void setStartIsPending( bool const f_value )
   {
      DIA_TR_SCOPE();
      m_startIsPending = f_value;
   }

   virtual bool getStartIsPending() const
   {
      return m_startIsPending;
   }

   virtual void setTimeOutOccurred( bool const f_value )
   {
      DIA_TR_SCOPE();
      m_timeOutOccurred = f_value;
   }

   virtual bool getTimeOutOccurred() const
   {
      return m_timeOutOccurred;
   }

   virtual void setStopIsPending( bool const f_value )
   {
      DIA_TR_SCOPE();
      m_stopIsPending = f_value;
   }

   virtual bool getStopIsPending() const
   {
      return m_stopIsPending;
   }

   //! return the timer mode for the signal
   virtual RoutineMonitoringMode getMonitoringMode() const;

   //! set the control mode for the signal
   virtual void setMonitoringMode( RoutineMonitoringMode f_mode, uint8_t f_timerValue = DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE );

   //! retrieve the value of the maximum processing time in ms
   virtual uint32_t getMaxProcessingTime() const
   {
      return DIA_C_U32_ROUTINE_CONTROL_MAX_PROCESSING_TIME_DEFAULT;
   }

   //! start the specified routine
   virtual tDiaResult start( std::vector<uint8_t>& f_params, uint8_t f_timerValue = DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) = 0; //lint !e1735 Info: verified that subclasses use same default parameter

   //! stop the specified routine
   virtual tDiaResult stop( std::vector<uint8_t>& /*params*/ )
   {
      mStatus = RoutineStatus::STOPPED;
      return DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED;
   }

   //! return control back to the ECU for the specified signal
   virtual tDiaResult requestResultWithOptionRecord( std::vector<uint8_t>& /*params*/ )
   {
      return DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED;
   }

   //! return control back to the ECU for the specified signal
   virtual tDiaResult requestResult( std::vector<uint8_t>& f_results ) = 0;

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
   virtual bool isResultReady() const
   {
      return mIsResultReady;
   }

   //! check if the result of the request is available
   virtual void setResultReady( bool f_mode = true )
   {
      mIsResultReady = f_mode;
   }

   //! set the timer for this signal (specified in seconds
   virtual void vSetTimer( uint16_t f_seconds );

   //! return an error code if start or stop of routine failed, otherwise DIA_SUCCESS

   //! \brief Get error code
   //!
   //! \details Getter for ErrorCode
   //!
   //! \return ErrorCode
   //! \retval DIA_SUCCESS - no error occurred
   //! \retval any other error code - an error occurred
   virtual tDiaResult getErrorCode() const
   {
      DIA_TR_SCOPE();
      DIA_TR_WRN( "Using default implementation of getErrorCode() returns always DIA_SUCCESS, please implement in derived class." );

      return DIA_SUCCESS;
   }

   virtual RoutineMultipleStartTriggerSupport getMultipleStartTriggerSupported();

   virtual void setMultipleStartTriggerSupported( RoutineMultipleStartTriggerSupport f_option );

protected:
   //! initialize the routine before we start processing
   virtual void vInitialize();

   //! Map the routines current mStatus to an UDS result code
   virtual uint8_t mapStatus2UDSResult() const;

   //! Map the given status to an UDS result code
   static uint8_t mapStatus2UDSResult( RoutineStatus f_status );

protected:
   //! uds identifier
   uint16_t mUdsRoutineID;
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

   // pointer to message, must be stored on start of routine for the stop/timeout use case
   std::shared_ptr<ukernel::Message> m_message_sp { nullptr };
private:
   bool                               m_startIsPending { false };
   bool                               m_stopIsPending { false };
   bool                               m_timeOutOccurred { false };
   RoutineMultipleStartTriggerSupport m_multipleStartTriggerSupported { RoutineMultipleStartTriggerSupport::DISABLED };
};

} // namespace routines

} // namespace dia
#endif // DIA_COREPLUGINROUTINES_DIA_ROUTINE_H_INCLUDED
