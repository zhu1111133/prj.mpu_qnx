//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "GenericUdsServiceAppl.h"
#include "TestApps_fileParser.hpp"
#include <ara/core/promise.h>
#include <iostream>
#include <MetaInfoUtil.h>
#include <time.h>

namespace ara {

namespace diag {

namespace swc1 {

GenericUdsServiceAppl::GenericUdsServiceAppl( ara::core::String context )
   : GenericUDSService( ara::core::InstanceSpecifier( ara::core::StringView( context ) ) )
{
}

GenericUdsServiceAppl::~GenericUdsServiceAppl()
{
}

ara::core::Future<GenericUDSService::OperationOutput> GenericUdsServiceAppl::HandleMessage( std::uint8_t                        sid,
                                                                                            ara::core::Span<const std::uint8_t> request_data,
                                                                                            const ara::diag::MetaInfo&          meta_info,
                                                                                            ara::diag::CancellationHandler      cancellation_handler )
{
   ara::diag::swc1::MetaInfoUtil::setMetaInfoOfLastUdsRequest( meta_info );

   uint8_t idOfCancellationHandler = m_cancellationHandlerTest->assignId();

   std::cout << "GenericUdsServiceAppl::HandleMessage::idOfCancellationHandler " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;

   cancellation_handler.SetNotifier( [this, idOfCancellationHandler] ()
            {
               std::cout << "GenericUdsServiceAppl::HandleMessage::onCancelNotify() : Called" << std::endl;
               // Notify that callback registered using SetNotifier is called
               m_cancellationHandlerTest->callbackNotification( idOfCancellationHandler );
            } );

   // Notify IsCanceled value ( This request have not received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   auto testerHelper = ara::diag::test::TestAppHelper::getInstanceOfTesterHelper();

   ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise {};
   ara::diag::GenericUDSService::OperationOutput                                           operationOutput {};
   ara::diag::DiagUdsNrcErrc                                                               lResponseValue {};
   bool                                                                                    isResultPositive { false };

   switch( sid )
   {
      case 0x28:
      {
         isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue, &cancellation_handler );

         // Notify IsCanceled value ( Whether this request have received a cancellation )
         m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

         if( isResultPositive )
         {
            std::cout << "GenericUDSService: CommunicationControl 0x28 received \n" << std::endl;
            operationOutput.responseData.push_back( request_data[0] );
            promise.set_value( operationOutput );
         }
         else
         {
            std::cout << "GenericUdsServiceAppl::CommunicationControl response data : Negative Response = 0x" << std::hex
                      << static_cast<uint16_t>( lResponseValue ) << std::endl;
            promise.SetError( lResponseValue );
         }
         break;
      }

      case 0x34:
      {
         isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue );

         // Notify IsCanceled value ( Whether this request have received a cancellation )
         m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

         if( isResultPositive )
         {
            std::cout << "GenericUDSService: Request Download 0x34 received \n" << std::endl;
            testerHelper->isInitial( operationOutput.responseData, "reqDow", 0 );
            testerHelper->setElementValue( operationOutput.responseData.begin(), operationOutput.responseData.end(), "reqDow" );
            for_each( operationOutput.responseData.begin(), operationOutput.responseData.end(),
                      []( auto elem )
                     {
                        std::cout << "Generic UDS " << elem << std::endl;
                     } );
            promise.set_value( operationOutput );
         }
         else
         {
            std::cout << "GenericUdsServiceAppl::DownloadData response data : Negative Response = 0x" << std::hex
                      << static_cast<uint16_t>( lResponseValue ) << std::endl;
            promise.SetError( lResponseValue );
         }
         break;
      }

      case 0x36:
      {
         isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue );

         // Notify IsCanceled value ( Whether this request have received a cancellation )
         m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

         if( isResultPositive )
         {
            std::cout << "GenericUDSService: DownloadData 0x36 received with size " << request_data.size() << std::endl;
            operationOutput.responseData.push_back( request_data[0] );
            promise.set_value( operationOutput );
         }
         else
         {
            std::cout << "GenericUdsServiceAppl::DownloadData response data : Negative Response = 0x" << std::hex
                      << static_cast<uint16_t>( lResponseValue ) << std::endl;
            promise.SetError( lResponseValue );
         }
         break;
      }

      case 0x37:
      {
         isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue );

         // Notify IsCanceled value ( Whether this request have received a cancellation )
         m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

         if( isResultPositive )
         {
            std::cout << "GenericUDSService: Request Transfer Exit 0x37 received \n" << std::endl;
            promise.set_value( operationOutput );
         }
         else
         {
            std::cout << "GenericUdsServiceAppl::Transfer Exit response data : Negative Response = 0x" << std::hex
                      << static_cast<uint16_t>( lResponseValue ) << std::endl;
            promise.SetError( lResponseValue );
         }
         break;
      }

      case 0x38:
      {
         isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue );

         // Notify IsCanceled value ( Whether this request have received a cancellation )
         m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

         if( isResultPositive )
         {
            std::cout << "GenericUDSService: Request File Transfer 0x38 received \n" << std::endl;
            // Allocation for vector type
            testerHelper->isInitial( operationOutput.responseData, "reqFileTransfer", 0 );
            testerHelper->setElementValue( operationOutput.responseData.begin(), operationOutput.responseData.end(), "reqFileTransfer" );
            for_each( operationOutput.responseData.begin(), operationOutput.responseData.end(),
                      []( auto elem )
                     {
                        std::cout << "Generic UDS " << std::hex << static_cast<uint32_t>( elem ) << std::endl;
                     } );
            promise.set_value( operationOutput );
         }
         else
         {
            std::cout << "GenericUdsServiceAppl::Request File Transfer response data : Negative Response = 0x" << std::hex
                      << static_cast<uint16_t>( lResponseValue ) << std::endl;
            promise.SetError( lResponseValue );
         }
         break;
      }

      case 0xBE:
      {
         bool    subfunctionAvailable { false };
         uint8_t subFunction { 0U };
         bool    defaultBehavior { false };

         if( !request_data.empty() )
         {
            subFunction          = request_data[0] & 0x7FU; // mask out SPR bit
            subfunctionAvailable = true;
         }

         if( subfunctionAvailable )
         {
            constexpr uint8_t SUB_FUNC_DEFAULT { 1U };                      //!< SubfunctionID for default behavior
            //constexpr uint8_t SUB_FUNC_UNKNOWN   { 2U };                  //!< SubfunctionID reserved for unknown subfunction test
            constexpr uint8_t SUB_FUNC_WAIT_X_MS { 6U };                    //!< SubfunctionID for waiting x MilliSeconds
            constexpr uint8_t WAIT_TIME_BYTEPOS_HB { 1U };                  //!< This byte can hold a wait time [ms * 256] for an artificial delay of the request xx .. HighByte, must be used together with LowByte
            constexpr uint8_t WAIT_TIME_BYTEPOS_LB { 2U };                  //!< This byte can hold a wait time [ms] for an artificial delay of the request .. xx LowByte, must be used together with HighByte
            constexpr uint8_t WAIT_TIME_MAX_PARAMS { 4U };                  //!< Max no of parameters for wait time

            printf( "GenericUDSService: Custom Service 0xBE 0x%02X received \n", subFunction );

            std::cout << "request_data.size() = " << request_data.size() << "\n" << std::endl;

            for( auto i = request_data.begin(); i < request_data.end(); ++i )
            {
               printf( "0x%02X ", *i );
            }
            std::cout << "\n" << std::endl;

            switch( subFunction )
            {
               case SUB_FUNC_DEFAULT:
                  defaultBehavior = true;
                  break;

               case SUB_FUNC_WAIT_X_MS:
               {
                  if( WAIT_TIME_BYTEPOS_LB < request_data.size() )
                  {
                     uint16_t const waitTime_HB { request_data[WAIT_TIME_BYTEPOS_HB] };
                     uint16_t const waitTime_LB { request_data[WAIT_TIME_BYTEPOS_LB] };
                     uint16_t const waitTime { static_cast<uint16_t>(
                                                  std::min(
                                                     static_cast<int>( std::numeric_limits<uint16_t>::max() ),
                                                     ( ( waitTime_HB << 8U ) + waitTime_LB ) )
                                                  ) };

                     printf( "Wait for %dms \n", waitTime );

                     struct timespec ts;
                     ts.tv_sec  = waitTime / 1000;
                     ts.tv_nsec = ( waitTime % 1000 ) * 1000000;
                     clock_nanosleep( CLOCK_MONOTONIC, 0, &ts, NULL );

                     if( WAIT_TIME_MAX_PARAMS < request_data.size() )
                     {
                        // This logic is added to send a NRC but after the Waiting time
                        printf( "0xBE 0x06 HB LB: Too many parameters for wait time" );
                        promise.SetError( ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat );
                     }
                     else
                     {
                        operationOutput.responseData.push_back( subFunction );
                        promise.set_value( operationOutput );
                     }
                  }
                  else
                  {
                     printf( "ServiceHandlerInternalUtilities: 0xBE 0x06 HB LB: missing parameters for wait time" );
                     promise.SetError( ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat );
                  }
               }
               break;

               default:
                  printf( "Unknown subfunction:%u ", subFunction );
                  promise.SetError( ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported );
                  break;
            }
         }

         if( defaultBehavior )
         {
            isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue );

            // Notify IsCanceled value ( Whether this request have received a cancellation )
            m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

            if( isResultPositive )
            {
               std::cout << "GenericUDSService: Custom Service 0xBE received \n" << std::endl;
               // Allocation for vector type
               testerHelper->isInitial( operationOutput.responseData, "190", 0 );
               testerHelper->setElementValue( operationOutput.responseData.begin(), operationOutput.responseData.end(), "190" );
               for_each( operationOutput.responseData.begin(), operationOutput.responseData.end(),
                         []( auto elem )
                        {
                           std::cout << "Generic UDS " << std::hex << static_cast<uint32_t>( elem ) << std::endl;
                        } );
               promise.set_value( operationOutput );
            }
            else
            {
               std::cout << "GenericUdsServiceAppl::Custom Service 0xBE response data : Negative Response = 0x" << std::hex
                         << static_cast<uint16_t>( lResponseValue ) << std::endl;
               promise.SetError( lResponseValue );
            }
         }

         break;
      }

      case 0x14:
      case 0x19:
      case 0x85:
      {
         isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue );

         // Notify IsCanceled value ( Whether this request have received a cancellation )
         m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

         if( isResultPositive )
         {
            std::cout << "GenericUDSService: Custom Service 0x" << std::hex << sid << " received \n" << std::endl;
            // Allocation for vector type
            testerHelper->isInitial( operationOutput.responseData, std::to_string( sid ), 0 );
            testerHelper->setElementValue( operationOutput.responseData.begin(), operationOutput.responseData.end(), std::to_string( sid ) );
            for_each( operationOutput.responseData.begin(), operationOutput.responseData.end(),
                      []( auto elem )
                     {
                        std::cout << "Generic UDS " << std::hex << static_cast<uint32_t>( elem ) << std::endl;
                     } );
            promise.set_value( operationOutput );
         }
         else
         {
            std::cout << "GenericUdsServiceAppl::Custom Service 0x" << std::hex << sid << " response data : Negative Response = 0x" << std::hex
                      << static_cast<uint16_t>( lResponseValue ) << std::endl;
            promise.SetError( lResponseValue );
         }
         break;
      }

      default:
         break;
   }

   return promise.get_future();
}

void GenericUdsServiceAppl::setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test )
{
   m_cancellationHandlerTest = cancellation_handler_test;
}

} // namespace swc1

} // namespace diag

} // namespace ara
