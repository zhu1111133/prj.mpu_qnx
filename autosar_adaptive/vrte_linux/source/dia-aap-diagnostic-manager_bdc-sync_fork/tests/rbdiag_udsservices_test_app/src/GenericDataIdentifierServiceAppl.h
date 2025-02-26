/*
 * GenericDataIdentifierServiceAppl.h
 *
 *  Created on: 16.07.2020
 *      Author: SOG1WA3
 */

#ifndef ARA_DIAG_GENERIC_DATA_IDENTIFIER_SERVICE_APPL_H_
#define ARA_DIAG_GENERIC_DATA_IDENTIFIER_SERVICE_APPL_H_

#include "CancellationHandlerTest.h"
#include "DiagnosticConversationTest.h"
#include <ara/diag/generic_data_identifier.h>
namespace ara {

namespace diag {

namespace swc1 {

class GenericDataIdentifierServiceAppl
   : public ara::diag::GenericDataIdentifier
{
public:
   GenericDataIdentifierServiceAppl( ara::core::String context, DataIdentifierReentrancyType reentrancyType = { ara::diag::ReentrancyType::kNot, ara::diag::ReentrancyType::kNot, ara::diag::ReentrancyType::kNot } );

   ~GenericDataIdentifierServiceAppl() override;

   virtual ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput> Read( std::uint16_t data_identifier, const ara::diag::MetaInfo& meta_info,
                                                                                      ara::diag::CancellationHandler cancellation_handler ) override;

   virtual ara::core::Future<void> Write( std::uint16_t data_identifier, ara::core::Span<const std::uint8_t> request_data, const ara::diag::MetaInfo& meta_info,
                                          ara::diag::CancellationHandler cancellation_handler ) override;

   void setDiagnosticConversationTest( DiagnosticConversationTest* diagnostic_conversation_test )
   {
      m_diagnosticConversationTest = diagnostic_conversation_test;
   }

   //! To record the CancellationHandler status for BT
   //! Status is:
   //!   - the value of CancellationHandler.IsCanceled()
   //!   - the callback that is registered with CancellationHandler.SetNotifier() is called or not
   void setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test );

private:
   CancellationHandlerTest*    m_cancellationHandlerTest; //!< Storage class of CancellationHandler status
   DiagnosticConversationTest* m_diagnosticConversationTest;
};

} // namespace swc

}

}
#endif // include protection
