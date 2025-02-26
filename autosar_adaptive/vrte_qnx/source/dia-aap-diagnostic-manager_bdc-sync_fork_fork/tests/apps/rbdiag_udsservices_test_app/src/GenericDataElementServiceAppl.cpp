//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "GenericDataElementServiceAppl.h"
#include "TestApps_fileParser.hpp"
#include <MetaInfoUtil.h>
#include <ara/com/types.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <iostream>
#include <string>


namespace ara {

namespace diag {

namespace swc1 {

GenericDataElementServiceAppl::GenericDataElementServiceAppl( ara::core::String context, ara::diag::ReentrancyType reentrancyType )
   : GenericDataElement( ara::core::InstanceSpecifier( ara::core::String( context ) ), reentrancyType )
{
   m_dataElementInstanceSpecifier = std::string( context.data(), context.size() );
}

GenericDataElementServiceAppl::~GenericDataElementServiceAppl()
{
}

ara::core::Future<bosch::vrte::dia::GenericDataElement::OperationOutput> GenericDataElementServiceAppl::ReadGenericDataElement( const ara::diag::MetaInfo&     f_meta_info,
                                                                                                                                ara::diag::CancellationHandler f_cancellation_handler )
{
   ara::core::Promise<bosch::vrte::dia::GenericDataElement::OperationOutput, ara::core::ErrorCode> promise;
   bosch::vrte::dia::GenericDataElement::OperationOutput                                           operationOutput;
   ara::diag::DiagUdsNrcErrc                                                                       lResponseValue { DiagUdsNrcErrc::kGeneralReject };
   auto                                                                                            testerHelper { ara::diag::test::TestAppHelper::getInstanceOfTesterHelper() };
   bool                                                                                            isResultPositive { false };

   // Store the id of cancellation_handler to identify this session(cancellation_handler API test)
   uint8_t idOfCancellationHandler = m_cancellationHandlerTest->assignId();

   std::cout << "GenericDataElementServiceAppl::idOfCancellationHandler " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;

   ara::diag::swc1::MetaInfoUtil::setMetaInfoOfLastUdsRequest( f_meta_info );

   f_cancellation_handler.SetNotifier( [this, idOfCancellationHandler]()
            {
               std::cout << "GenericDataElementServiceAppl::onCancelNotify() : Called:: idOfCancellationHandler " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;
               // Notify that callback registered using SetNotifier is called
               m_cancellationHandlerTest->callbackNotification( idOfCancellationHandler );
            } );

   // Notify IsCanceled value ( This request has not received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, f_cancellation_handler.IsCanceled() );

   isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue, &f_cancellation_handler );

   // Notify IsCanceled value ( Whether this request have received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, f_cancellation_handler.IsCanceled() );

   if( isResultPositive )
   {
      std::cout << "GenericDataElementServiceAppl::ReadGenericDataElement m_dataElementInstanceSpecifier " << m_dataElementInstanceSpecifier << std::endl;
      testerHelper->isInitial( operationOutput.responseData, m_dataElementInstanceSpecifier, 0 );
      testerHelper->setElementValue( operationOutput.responseData.begin(), operationOutput.responseData.begin() + 4,
                                     m_dataElementInstanceSpecifier, 0 );
      std::cout << "GenericDataElementServiceAppl::Read response data(" << operationOutput.responseData.size() << "): 0x" << std::hex;

      for(auto byte : operationOutput.responseData)
      {
         std::cout << (int) byte << " ";
      }
      std::cout << std::dec << std::endl;
      promise.set_value( operationOutput );
   }
   else
   {
      std::cout << "GenericDataElementServiceAppl::Read data_Element : Negative Response = 0x" << std::hex
                << static_cast<uint16_t>( lResponseValue ) << std::endl;
      promise.SetError( lResponseValue );
   }

   return promise.get_future();
}

void GenericDataElementServiceAppl::setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test )
{
   m_cancellationHandlerTest = cancellation_handler_test;
}

} //namespace ara

} //namespace diag

} //namespace swc1
