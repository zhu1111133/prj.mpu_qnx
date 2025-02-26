/*
 * GenericDataIdentifierServiceAppl.h
 *
 *  Created on: 16.07.2020
 *      Author: SOG1WA3
 */

#ifndef LIBS_RB_DIAG_SRC_RBA_DIA_ROUTINE_CONTROL_H_
#define LIBS_RB_DIAG_SRC_RBA_DIA_ROUTINE_CONTROL_H_

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "CancellationHandlerTest.h"
#include <ara/diag/generic_routine.h>
#include <map>
namespace ara {

namespace diag {

namespace swc1 {

#define ROUTINE_IDLE      0x00U
#define ROUTINE_STARTED   0x01U
#define ROUTINE_STOPPED   0x02U

class GenericRoutineServiceAppl
   : public ara::diag::GenericRoutine
{
public:
   GenericRoutineServiceAppl( ara::core::String context );

   ~GenericRoutineServiceAppl() override;

   virtual ara::core::Future<ara::diag::GenericRoutine::OperationOutput> Start( std::uint16_t routine_id, ara::core::Span<const std::uint8_t> request_data,
                                                                                const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

   virtual ara::core::Future<ara::diag::GenericRoutine::OperationOutput> Stop( std::uint16_t routine_id,
                                                                               ara::core::Span<const std::uint8_t> request_data, const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

   virtual ara::core::Future<ara::diag::GenericRoutine::OperationOutput> RequestResults( std::uint16_t routine_id,
                                                                                         ara::core::Span<const std::uint8_t> request_data, const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

   //! To record the CancellationHandler status for BT
   //! Status is:
   //!   - the value of CancellationHandler.IsCanceled()
   //!   - the callback that is registered with CancellationHandler.SetNotifier() is called or not
   void setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test );

private:
   CancellationHandlerTest* m_cancellationHandlerTest; //!< Storage class of CancellationHandler status

   bool StartRoutine_ValidationCheck( uint16_t, ara::core::Span<const std::uint8_t>, ara::diag::DiagUdsNrcErrc& lResponseValue, ara::diag::GenericRoutine::OperationOutput& );
   bool StopRoutine_ValidationCheck( uint16_t, ara::core::Span<const std::uint8_t>, ara::diag::DiagUdsNrcErrc& lResponseValue, ara::diag::GenericRoutine::OperationOutput& );
   bool RequestResultRoutine_ValidationCheck( uint16_t, ara::core::Span<const std::uint8_t>, ara::diag::DiagUdsNrcErrc& lResponseValue, ara::diag::GenericRoutine::OperationOutput& );

   // map of routine-id and state
   std::map<uint16_t, uint8_t> m_routineStates;
};

} // namespace swc

}

}
#endif // include protection
