//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "GenericDataIdentifierServiceAppl.h"
#include <MetaInfoUtil.h>
#include "TestApps_fileParser.hpp"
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

GenericDataIdentifierServiceAppl::GenericDataIdentifierServiceAppl( ara::core::String context, DataIdentifierReentrancyType reentrancyType )
   : GenericDataIdentifier( ara::core::InstanceSpecifier( ara::core::String( context ) ), reentrancyType )
{
}

GenericDataIdentifierServiceAppl::~GenericDataIdentifierServiceAppl()
{
}

ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput> GenericDataIdentifierServiceAppl::Read( std::uint16_t data_identifier,
                                                                                                             const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler )
{
   ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> promise {};
   ara::diag::GenericDataIdentifier::OperationOutput                                           operationOutput {};

   std::cout << "GenericDataIdentifierServiceAppl::Read data_identifier: 0x" << std::hex << data_identifier << std::dec << std::endl;

   auto  testerHelper { ara::diag::test::TestAppHelper::getInstanceOfTesterHelper() };
   auto& ROETestHelper { testerHelper->getROETestHelper() };

   if( ROETestHelper.isEnabled() )
   {
      auto didData { ROETestHelper.getDIDData( data_identifier ) };

      if( !didData.empty() )
      {
         std::cout << "[ROE] Read DID " << data_identifier << "!" << std::endl;

         operationOutput.responseData = std::move( didData );
         promise.set_value( operationOutput );

         return promise.get_future();
      }
      else
      {
         std::cout << "[ROE] Read DID [Not found!]" << std::endl;
      }
   }

   // Store the id of cancellation_handler to identify this session(cancellation_handler API test)
   uint8_t idOfCancellationHandler = m_cancellationHandlerTest->assignId();

   std::cout << "GenericDataIdentifierServiceAppl::idOfCancellationHandler " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;

   cancellation_handler.SetNotifier( [this, idOfCancellationHandler] ()
            {
               std::cout << "GenericDataIdentifierServiceAppl::onCancelNotify()::Read Called" << std::endl;
               // Notify that callback registered using SetNotifier is called
               m_cancellationHandlerTest->callbackNotification( idOfCancellationHandler );
            } );

   // Notify IsCanceled value ( This request have not received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   if( ( m_diagnosticConversationTest != nullptr ) && ( data_identifier == 0xF186 ) )
   {
      operationOutput.responseData.resize( 1 );
      // the active session should be the same for all conversations, so get it from the first one
      operationOutput.responseData[0] = m_diagnosticConversationTest->getDiagSessionFromCallback( 0U );
      promise.set_value( operationOutput );

      return promise.get_future();
   }
   else if( ( data_identifier > 0xF175 ) && ( data_identifier < 0xF17E ) )
   {
      operationOutput.responseData.resize( 8192UL );

      for(uint16_t i = 0; i < 8192UL; i++ )
      {
         operationOutput.responseData[i] = static_cast<uint8_t>( 0x01 );
      }
      promise.set_value( operationOutput );

      return promise.get_future();
   }
   else if( data_identifier == 0xF1AE )
   {
      //If the object contains a value, it will return that value. If the object is empty, it will return the default value provided as an argument which in this case is an empty ara::core::String
      auto testerAddress = meta_info.GetValue( "kSA" ).value_or( ara::core::String {} );
      operationOutput.responseData.resize( testerAddress.length() );

      for(size_t i = 0; i < testerAddress.length(); i++)
      {
         operationOutput.responseData[i] = static_cast<uint8_t>( testerAddress [i] );
      }
      promise.set_value( operationOutput );

      std::cout << "Read called for DID 0xF1AE. MetaInfo set for RDBI request." << std::endl;
      ara::diag::swc1::MetaInfoUtil::setMetaInfoOfLastUdsRequest( meta_info );

      return promise.get_future();
   }
   else if( data_identifier == 0xF190 )
   {
      std::cout << "Read called for DID 0xF190. MetaInfo set for RDBI request." << std::endl;
      ara::diag::swc1::MetaInfoUtil::setMetaInfoOfLastUdsRequest( meta_info );
   }

   ara::diag::DiagUdsNrcErrc lResponseValue {};
   bool                      isResultPositive { testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue, &cancellation_handler ) };

   // Notify IsCanceled value ( Whether this request have received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   if( isResultPositive )
   {
      testerHelper->isInitial( operationOutput.responseData, std::to_string( data_identifier ), 0 );
      testerHelper->setElementValue( operationOutput.responseData.begin(), operationOutput.responseData.end(),
                                     std::to_string( data_identifier ), 0 );
      std::stringstream ss;
      ss << "GenericDataIdentifierServiceAppl::Read() Called for DID: " << std::to_string( data_identifier ) << " ResponseData: " << std::string( operationOutput.responseData.begin(), operationOutput.responseData.end() );
      std::cout << ss.str() << std::endl;
      promise.set_value( operationOutput );
   }
   else
   {
      std::cout << "GenericDataIdentifierServiceAppl::Read data_identifier: Negative Response = 0x" << std::hex
                << static_cast<uint16_t>( lResponseValue ) << std::endl;
      promise.SetError( lResponseValue );
   }

   return promise.get_future();
}

ara::core::Future<void> GenericDataIdentifierServiceAppl::Write( std::uint16_t data_identifier, ara::core::Span<const std::uint8_t> request_data,
                                                                 const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler )
{
   std::cout << "GenericDataIdentifierServiceAppl::Write data_identifier: 0x" << std::hex << data_identifier << std::dec << std::endl;
   std::cout << "GenericDataIdentifierServiceAppl::Write request_data(" << request_data.size() << "): 0x" << std::hex;
   ara::diag::swc1::MetaInfoUtil::setMetaInfoOfLastUdsRequest( meta_info );

   ara::core::Promise<void, ara::core::ErrorCode> promise {};

   auto  testerHelper { ara::diag::test::TestAppHelper::getInstanceOfTesterHelper() };
   auto& ROETestHelper { testerHelper->getROETestHelper() };

   if( ROETestHelper.isEnabled() )
   {
      std::vector<uint8_t> request_data_copy {};
      request_data_copy.resize( request_data.size() );

      for( size_t i = 0; i < request_data.size(); ++i )
      {
         request_data_copy[i] = request_data[i];
      }

      ROETestHelper.setDIDData( data_identifier, std::move( request_data_copy ) );

      promise.set_value();

      return promise.get_future();
   }

   for( auto byte : request_data )
   {
      std::cout << (int) byte << " ";
   }
   std::cout << std::dec << std::endl;

   // Store the id of cancellation_handler to identify this session(cancellation_handler API test)
   uint8_t idOfCancellationHandler = m_cancellationHandlerTest->assignId();

   std::cout << "GenericDataIdentifierServiceAppl::Write::idOfCancellationHandler " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;

   cancellation_handler.SetNotifier( [this, idOfCancellationHandler] ()
            {
               std::cout << "GenericDataIdentifierServiceAppl::Write::onCancelNotify() : Called" << std::endl;
               // Notify that callback registered using SetNotifier is called
               m_cancellationHandlerTest->callbackNotification( idOfCancellationHandler );
            } );

   // Notify IsCanceled value ( This request have not received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   ara::diag::DiagUdsNrcErrc lResponseValue {};
   bool                      isResultPositive { testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue, &cancellation_handler ) };

   // Notify IsCanceled value ( Whether this request have received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   if( isResultPositive )
   {
      std::cout << "GenericDataIdentifierServiceAppl::Write data_identifier : Positive Response" << std::endl;
      promise.set_value();
   }
   else
   {
      std::cout << "GenericDataIdentifierServiceAppl::Write data_identifier : Negative Response = 0x" << std::hex
                << static_cast<uint16_t>( lResponseValue ) << std::endl;
      promise.SetError( lResponseValue );
   }

   return promise.get_future();
}

void GenericDataIdentifierServiceAppl::setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test )
{
   m_cancellationHandlerTest = cancellation_handler_test;
}

} // namespace swc

}

}
