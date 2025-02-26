/*
 * dia_Routine.h
 *
 *  Created on: 15.04.2019
 *      Author: FEB6SI
 */

#ifndef TEST_VRTE_UT_MOCKS_DIA_ROUTINE_H_
#define TEST_VRTE_UT_MOCKS_DIA_ROUTINE_H_

#include <dia_core.h>
#include <dia_routines.h>
#include <vector>

using namespace dia::routines;

namespace dia {

class Routine
{
public:
   Routine(
      const std::string&,
      uint16_t,
      //      dia_eRoutineID ID, // unique internal identifier
      RoutineType           routineType = RoutineType::SHORT_TERM, // short-term or long-term
      RoutineMonitoringMode monitoring  = RoutineMonitoringMode::NOT_SUPPORTED
      )
   {
      (void) routineType;
      (void) monitoring;
   };

   Routine(
      const std::string&,
      uint16_t,         // uds subfunction
      //      dia_eRoutineType routineType=DIA_EN_RTCTRL_TYPE_SHORT_TERM, // short-term or long-term
      RoutineMonitoringMode monitoring = RoutineMonitoringMode::NOT_SUPPORTED
      )
   {
      (void) monitoring;
   };

   virtual ~Routine()
   {
   };
   virtual bool isSubfunctionRequestResultSupported( void ) const
   {
      return mType != RoutineType::SHORT_TERM;
   }

   virtual tDiaResult start( std::vector<uint8_t>& params, const std::shared_ptr<ukernel::Message>& f_message_sp, uint8_t timerValue = DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) = 0; //lint !e1735 Info: verified that subclasses use same default parameter

   //! stop the specified routine
   virtual tDiaResult stop( std::vector<uint8_t>& /*params*/ )
   {
      return DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED;
   }

   //! return control back to the ECU for the specified signal
   virtual tDiaResult requestResultWithOptionRecord( std::vector<uint8_t>& )
   {
      return DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED;
   }

   //! return control back to the ECU for the specified signal
   virtual tDiaResult requestResult( std::vector<uint8_t>& results ) = 0;

   virtual bool isResultReady( void ) const
   {
      return mIsResultReady;
   }

   //! check if the result of the request is available
   virtual void setResultReady( bool mode = true )
   {
      mIsResultReady = mode;
   }

protected:
   RoutineType          mType;
   std::vector<uint8_t> mResults;
   //! flag to indicate if we are waiting for a result (e.g. from a component)
   bool mIsResultReady;
};

}


#endif /* TEST_VRTE_UT_MOCKS_DIA_ROUTINE_H_ */
