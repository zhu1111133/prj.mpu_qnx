/**
 * \file    dia_Routine.h
 *
 * \brief   TBD
 *
 * \author  gib2hi
 * \date    2012/04/11
 */

#ifndef __INCLUDED_DIA_ROUTINE__
#define __INCLUDED_DIA_ROUTINE__

#include <dia_routines.h>
#include <vector>
#include <gmock/gmock.h>

namespace dia {

namespace ukernel {

class Message;

}

namespace routines {

class Routine
{
public:
   Routine( void ) = delete;

   //! class constructor
   Routine(
      const std::string&,
      uint16_t,
      RoutineType, // short-term or long-term
      RoutineMonitoringMode
      )
   {
   }

   //! class destructor
   virtual ~Routine()
   {
   }

   virtual tDiaResult setup()
   {
      return DIA_SUCCESS;
   }

   virtual tDiaResult shutdown()
   {
      return DIA_SUCCESS;
   }

   void setStatus( RoutineStatus /*newStatus*/ )
   {
      // stub
   }

   virtual tDiaResult getErrorCode() const
   {
      // not implemented
      return DIA_SUCCESS;
   }

//   //! retrieve the levels name
//   virtual const char* getName ( void ) const;
   //! return the type of the signal
   MOCK_METHOD0( getRoutineID, uint16_t( void ) );
//   virtual uint16_t getRoutineID ( ) const;
   //! start the specified routine
   virtual dia::tDiaResult start( std::vector<uint8_t>& params, uint8_t timerValue = routines::DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) = 0;

//   virtual tDiaResult start ( std::vector<uint8_t>& params, uint8_t timerValue=DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) = 0; //lint !e1735 Info: verified that subclasses use same default parameter
   //! stop the specified routine
   virtual dia::tDiaResult stop( std::vector<uint8_t>& params ) = 0;

//   virtual tDiaResult stop ( std::vector<uint8_t>& /*params*/ ) { return DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED; }
   //! return control back to the ECU for the specified signal
   virtual dia::tDiaResult requestResultWithOptionRecord( std::vector<uint8_t>& params ) = 0;

//   virtual tDiaResult requestResult ( ) { return DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED; }
   //! return control back to the ECU for the specified signal
   virtual dia::tDiaResult requestResult( std::vector<uint8_t>& results ) = 0;

//   virtual tDiaResult requestResult ( std::vector<uint8_t>& results ) = 0;
   //! check if the result of the request is available
   MOCK_METHOD1( setResultReady, void (bool mode) );
//   virtual void setResultReady ( bool mode=true ) { mIsResultReady = mode; }
   virtual void vOnServiceCancel() = 0;

protected:
//   //! name of the routine
//   const char* mName;
   //! uds identifier
   uint16_t mUdsRoutineID;
   //! routine results
   std::vector<uint8_t> mResults;
   //! flag to indicate if we are waiting for a result (e.g. from a component)
   bool mIsResultReady;
};

} // namespace routines

} // namespace dia
#endif /* __INCLUDED_DIA_ROUTINE__ */
