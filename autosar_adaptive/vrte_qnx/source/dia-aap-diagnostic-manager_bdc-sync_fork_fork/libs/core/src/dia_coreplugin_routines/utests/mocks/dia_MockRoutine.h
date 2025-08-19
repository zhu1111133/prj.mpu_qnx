/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_MOCKROUTINE_H_
#define DIA_MOCKROUTINE_H_

#include <stdint.h>

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_Routine.h>

namespace dia {

namespace routines {

class MockRoutine
   : public Routine
{
public:
   MockRoutine
   (
      const std::string&    name,
      uint16_t              udsRoutineID,
      RoutineType           routineType = RoutineType::SHORT_TERM,
      RoutineMonitoringMode monitoring  = RoutineMonitoringMode::NOT_SUPPORTED
   )
      : Routine( name, udsRoutineID, routineType, monitoring )
   {
   }

   MockRoutine
   (
      const std::string&    name,
      uint16_t              udsRoutineID,
      RoutineMonitoringMode monitoring = RoutineMonitoringMode::NOT_SUPPORTED
   )
      : Routine( name, udsRoutineID, monitoring )
   {
   }

   virtual ~MockRoutine()
   {
   }

   MOCK_METHOD3( start, tDiaResult( std::vector<uint8_t>& params, uint8_t timerValue, const std::shared_ptr<ukernel::Message>& f_message_sp ) );
   MOCK_METHOD1( stop, tDiaResult( std::vector<uint8_t>& params ) );
   MOCK_METHOD1( requestResultWithOptionRecord, tDiaResult( std::vector<uint8_t>& params ) );
   MOCK_METHOD1( requestResult, tDiaResult( std::vector<uint8_t>& results ) );
   MOCK_CONST_METHOD0( getMaxProcessingTime, uint32_t() );
   MOCK_CONST_METHOD0( isResultReady, bool() );
   MOCK_METHOD1( setStatus, void (RoutineStatus newStatus) );
   MOCK_METHOD( bool, isActive, ( ), ( const ) );
   MOCK_METHOD( RoutineStatus, getStatus, ( ), ( const ) );
   MOCK_CONST_METHOD0( getMonitoringMode, RoutineMonitoringMode( void ) );
   MOCK_METHOD2( setMonitoringMode, void ( RoutineMonitoringMode mode, uint8_t timerValue ) );
   MOCK_METHOD0( vOnServiceTimeout, void() );
   MOCK_METHOD0( vOnServiceCancel, void() );
   MOCK_CONST_METHOD0( isSubfunctionStopSupported, bool() );
   MOCK_CONST_METHOD0( isSubfunctionRequestResultSupported, bool() );
   MOCK_METHOD( tDiaResult, getErrorCode, ( ), ( const ) );

   MOCK_METHOD( void, setStopIsPending, ( bool const f_value ), ( override ) );
   MOCK_METHOD( bool, getStopIsPending, ( ), ( const, override ) );

   MOCK_METHOD( void, setStartIsPending, ( bool const f_value ), ( override ) );
   MOCK_METHOD( bool, getStartIsPending, ( ), ( const, override ) );

   void mock_setStatus( RoutineStatus newStatus )
   {
      Routine::setStatus( newStatus );
   }

//   void mock_start ( std::vector<uint8_t>& params, uint8_t timerValue  ) { dia_Routine::start(params,timerValue); }
//   void mock_setStatus ( dia_eRoutineStatus newStatus ) { dia_Routine::setStatus(newStatus); }
};

} // namespace routines

} // namespace dia

#endif /* DIA_MOCKROUTINE_H_ */

//class dia_Routine
//   : public virtual dia_Object,
//     public dia_RoutineCtrlTimerClient
//{
//public:
//   //! start the specified routine
//   virtual tDiaResult  ( =DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) = 0; //lint !e1735 Info: verified that subclasses use same default parameter
//   //! stop the specified routine
//   virtual tDiaResult  (  ) { return DIA_E_NOT_IMPLEMENTED; }
//   //! return control back to the ECU for the specified signal
//   virtual tDiaResult  ( void ) { return DIA_E_NOT_IMPLEMENTED; }
//   //! return control back to the ECU for the specified signal
//   virtual tDiaResult  ( std::vector<uint8_t>& results ) = 0;

//! check if the routine specific timer is elapsed
// virtual bool bIsTimerElapsed ( void ) const;

//   //! return the timer value for this routine
//   virtual uint8_t getUdsTimerValue ( void ) const;
//
//   //! overloaded method called by the timer after a timer tick (resolution 1s)
//   virtual bool vOnRoutineCtrlTimerTick ( void );
//
//   //! handle the elapsed short term adjustment timer
//   virtual void vOnRoutineTimeout ( void );
//   //! handle timeout from UDS session object
//   virtual void vOnServiceTimeout ( void ) {}
//
//   //! check if the result of the request is available
//   virtual bool bIsResultReady ( void ) const;
//
//   //! set the timer for this signal (specified in seconds
//   virtual void vSetTimer ( uint16_t seconds );

//   //! deprecated default constructor
//   dia_Routine ( void ) = delete;
//
//protected:
//   //! initialize the routine before we start processing
//   virtual void vInitialize ( void );
//
//protected:
//   //! name of the routine
//   const char* mName;
//   //! uds identifier
//   uint16_t mUdsID;
//   //! unique internal identifier
//   dia_eRoutineID mID;
//   //! type of the signal
//   dia_eRoutineType mType;
//   //! status of the signal
//   dia_eRoutineStatus mStatus;
//   //! specifies if remote control is only used for a short term adjustment
//   dia_eRoutineCtrlMonitoringMode mTimerMode;
//   //! timer value delivered via the UDS request
//   uint8_t  mTimerValue;
//   //! timer counter decremented by the IOCtrlTimer
//   uint16_t mTimerCounter;
//   //! routine results
//   std::vector<uint8_t> mResults;
//   //! flag to indicate if we are waiting for a result (e.g. from a component)
//   bool mIsResultReady;
//};
