//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "GenericRoutineControlServiceAppl.h"
#include "TestApps_fileParser.hpp"
#include <ara/core/promise.h>
#include <chrono>
#include <iostream>
#include <thread>

namespace ara {

namespace diag {

namespace swc1 {

GenericRoutineServiceAppl::GenericRoutineServiceAppl( ara::core::String context )
   : GenericRoutine( ara::core::InstanceSpecifier( ara::core::String( context ) ) )
{
   m_routineStates = { { 0xF000U, ROUTINE_IDLE } };
}

GenericRoutineServiceAppl::~GenericRoutineServiceAppl()
{
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput> GenericRoutineServiceAppl::Start( std::uint16_t routine_id,
                                                                                                ara::core::Span<const std::uint8_t> request_data, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellation_handler )
{
   ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

   std::cout << "----------------------StartRoutine-----------------" << std::endl;
   std::cout << "GenericRoutineServiceAppl::Start RID: 0x" << std::hex << routine_id << std::dec << std::endl;
   ara::diag::GenericRoutine::OperationOutput operationOutput;
   ara::diag::DiagUdsNrcErrc                  lResponseValue;
   bool                                       isResultPositive { false };

   // Store the id of cancellation_handler to identify this session(cancellation_handler API test)
   uint8_t idOfCancellationHandler = m_cancellationHandlerTest->assignId();

   auto testerAddress = metaInfo.GetValue( "kSA" ).value_or( ara::core::String {} );

   ara::diag::swc1::MetaInfoUtil::setMetaInfoOfLastUdsRequest( metaInfo );

   std::cout << "GenericRoutineServiceAppl::Start - Tester Source Address : " << testerAddress << std::endl;

   std::cout << "GenericRoutineServiceAppl::Start::idOfCancellationHandler " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;

   cancellation_handler.SetNotifier( [this, idOfCancellationHandler] ()
            {
               std::cout << "GenericRoutineServiceAppl::Start::onCancelNotify() : Called" << std::endl;
               // Notify that callback registered using SetNotifier is called
               m_cancellationHandlerTest->callbackNotification( idOfCancellationHandler );
            } );

   // Notify IsCanceled value ( This request have not received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   if( 0x0202U == routine_id )
   {
      std::cout << " Adding 800ms Second Delay for testing Pending Response " << std::endl;
      std::this_thread::sleep_for( std::chrono::milliseconds( 800 ) );
   }

   if( 0xF000U == routine_id )
   {
      std::cout << "Start_OptionRecord: " << request_data.size() << std::dec << " BYTE: ";

      for(auto byte : request_data)
      {
         std::cout << "0x" << (int) byte << std::hex << ",";
      }
      std::cout << std::endl;

      isResultPositive = StartRoutine_ValidationCheck( routine_id, request_data, lResponseValue, operationOutput );

      if( isResultPositive )
      {
         std::this_thread::sleep_for( std::chrono::milliseconds( 1000 ) );

         promise.set_value( operationOutput );
      }
      else
      {
         promise.SetError( lResponseValue );
      }
   }
   else
   {
      auto testerHelper = ara::diag::test::TestAppHelper::getInstanceOfTesterHelper();
      isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue, &cancellation_handler );

      // Notify IsCanceled value ( Whether this request have received a cancellation )
      m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

      if( isResultPositive )
      {
         testerHelper->isInitial( operationOutput.responseData, std::to_string( routine_id ), 0 );
         testerHelper->setElementValue( operationOutput.responseData.begin(), ( operationOutput.responseData.begin() + 5 ),
                                        std::to_string( routine_id ), 0 );
         std::cout << "GenericRoutineServiceAppl::Start RID : Positive Response" << std::endl;
         std::cout << "GenericRoutineServiceAppl::Start response_record(" << operationOutput.responseData.size() << "): 0x" << std::hex;

         for(auto byte : operationOutput.responseData)
         {
            std::cout << (int) byte << " ";
         }
         std::cout << std::dec << std::endl;

         promise.set_value( operationOutput );
      }
      else
      {
         std::cout << "GenericRoutineServiceAppl::Start RID : Negative Response = 0x" << std::hex << static_cast<uint16_t>( lResponseValue )
                   << std::endl;
         promise.SetError( lResponseValue );
      }
   }

   return promise.get_future();
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput> GenericRoutineServiceAppl::Stop( std::uint16_t routine_id,
                                                                                               ara::core::Span<const std::uint8_t> request_data, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellation_handler )
{
   ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

   std::cout << "------------------StopRoutine-------------------" << std::endl;
   std::stringstream outString;

   outString << "GenericRoutineServiceAppl::Stop RID: 0x" << std::hex << routine_id;
   std::cout << outString.str().c_str() << std::endl;
   ara::diag::GenericRoutine::OperationOutput operationOutput;
   ara::diag::DiagUdsNrcErrc                  lResponseValue;
   bool                                       isResultPositive { false };

   // Store the id of cancellation_handler to identify this session(cancellation_handler API test)
   uint8_t idOfCancellationHandler = m_cancellationHandlerTest->assignId();

   auto testerAddress = metaInfo.GetValue( "kSA" ).value_or( ara::core::String {} );

   std::cout << "GenericRoutineServiceAppl::Stop - Tester Source Address : " << testerAddress << std::endl;

   std::cout << "GenericRoutineServiceAppl::Stop::idOfCancellationHandler " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;

   cancellation_handler.SetNotifier( [this, idOfCancellationHandler] ()
            {
               std::cout << "GenericRoutineServiceAppl::Stop::onCancelNotify() : Called" << std::endl;
               // Notify that callback registered using SetNotifier is called
               m_cancellationHandlerTest->callbackNotification( idOfCancellationHandler );
            } );

   // Notify IsCanceled value ( This request have not received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   if( 0xF000U == routine_id )
   {
      std::cout << "Stop_OptionRecord: " << request_data.size() << " BYTE: " << std::dec << std::endl;

      for(auto byte : request_data)
      {
         std::cout << "0x" << (int) byte << std::hex << ",";
      }
      std::cout << std::endl;

      isResultPositive = StopRoutine_ValidationCheck( routine_id, request_data, lResponseValue, operationOutput );

      if( isResultPositive )
      {
         std::this_thread::sleep_for( std::chrono::milliseconds( 1500 ) );
         promise.set_value( operationOutput );
      }
      else
      {
         promise.SetError( lResponseValue );
      }
   }
   else
   {
      auto testerHelper = ara::diag::test::TestAppHelper::getInstanceOfTesterHelper();
      isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue, &cancellation_handler );

      // Notify IsCanceled value ( Whether this request have received a cancellation )
      m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

      if( isResultPositive )
      {
         testerHelper->isInitial( operationOutput.responseData, std::to_string( routine_id ), 0 );
         testerHelper->setElementValue( operationOutput.responseData.begin(), ( operationOutput.responseData.begin() + 5 ),
                                        std::to_string( routine_id ), 0 );
         std::cout << "GenericRoutineServiceAppl::Stop RID : Positive Response" << std::endl;
         std::cout << "GenericRoutineServiceAppl::Stop response_record(" << operationOutput.responseData.size() << "): 0x" << std::hex;

         for(auto byte : operationOutput.responseData)
         {
            std::cout << (int) byte << " ";
         }
         std::cout << std::dec << std::endl;

         promise.set_value( operationOutput );
      }
      else
      {
         std::cout << "GenericRoutineServiceAppl::Stop RID : Negative Response = 0x" << std::hex << static_cast<uint16_t>( lResponseValue )
                   << std::endl;
         promise.SetError( lResponseValue );
      }
   }

   return promise.get_future();;
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput> GenericRoutineServiceAppl::RequestResults( std::uint16_t routine_id,
                                                                                                         ara::core::Span<const std::uint8_t> request_data, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellation_handler )
{
   ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;

   std::cout << "----------------------RequstResult-----------------" << std::endl;
   std::cout << "GenericRoutineServiceAppl::RequestResult RID: 0x" << std::hex << routine_id << std::dec << std::endl;
   ara::diag::GenericRoutine::OperationOutput operationOutput;
   ara::diag::DiagUdsNrcErrc                  lResponseValue;
   bool                                       isResultPositive { false };

   // Store the id of cancellation_handler to identify this session(cancellation_handler API test)
   uint8_t idOfCancellationHandler = m_cancellationHandlerTest->assignId();

   auto testerAddress = metaInfo.GetValue( "kSA" ).value_or( ara::core::String {} );

   std::cout << "GenericRoutineServiceAppl::RequestResults - Tester Source Address : " << testerAddress << std::endl;

   std::cout << "GenericRoutineServiceAppl::RequestResults::idOfCancellationHandler " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;

   cancellation_handler.SetNotifier( [this, idOfCancellationHandler] ()
            {
               std::cout << "GenericRoutineServiceAppl::RequestResults::onCancelNotify() : Called" << std::endl;
               // Notify that callback registered using SetNotifier is called
               m_cancellationHandlerTest->callbackNotification( idOfCancellationHandler );
            } );

   // Notify IsCanceled value ( This request have not received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   if( 0xF000U == routine_id )
   {
      std::cout << "Req.Result_OptionRecord: " << request_data.size() << " BYTE: " << std::dec;

      for(auto byte : request_data)
      {
         std::cout << "0x" << (int) byte << std::hex << ",";
      }
      std::cout << std::endl;

      isResultPositive = RequestResultRoutine_ValidationCheck( routine_id, request_data, lResponseValue, operationOutput );

      if( isResultPositive )
      {
         std::this_thread::sleep_for( std::chrono::milliseconds( 2000 ) );
         promise.set_value( operationOutput );
      }
      else
      {
         promise.SetError( lResponseValue );
      }
   }
   else
   {
      auto testerHelper = ara::diag::test::TestAppHelper::getInstanceOfTesterHelper();
      isResultPositive = testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue, &cancellation_handler );

      // Notify IsCanceled value ( Whether this request have received a cancellation )
      m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

      if( isResultPositive )
      {
         testerHelper->isInitial( operationOutput.responseData, std::to_string( routine_id ), 0 );
         testerHelper->setElementValue( operationOutput.responseData.begin(), ( operationOutput.responseData.begin() + 5 ),
                                        std::to_string( routine_id ), 0 );
         std::cout << "GenericRoutineServiceAppl::RequestResult RID : Positive Response" << std::endl;
         std::cout << "GenericRoutineServiceAppl::RequestResult response_record(" << operationOutput.responseData.size() << "): 0x" << std::hex;

         for(auto byte : operationOutput.responseData)
         {
            std::cout << (int) byte << " ";
         }
         std::cout << std::dec << std::endl;

         promise.set_value( operationOutput );
      }
      else
      {
         std::cout << "GenericRoutineServiceAppl::RequestResult RID : Negative Response = 0x" << std::hex << static_cast<uint16_t>( lResponseValue )
                   << std::endl;
         promise.SetError( lResponseValue );
      }
   }

   return promise.get_future();
}

//Validation checks are only designed for RID 0xf000.
bool GenericRoutineServiceAppl::StartRoutine_ValidationCheck( uint16_t routineId, ara::core::Span<const std::uint8_t> requestData,
                                                              ara::diag::DiagUdsNrcErrc& lResponseValue, ara::diag::GenericRoutine::OperationOutput& operationOutput )
{
   bool                 isResult { false };
   std::vector<uint8_t> optionRecord;

   optionRecord.clear();
   optionRecord.insert( optionRecord.begin(), requestData.begin(), requestData.end() );

   if( optionRecord.empty() )
   {
      lResponseValue = ara::diag::DiagUdsNrcErrc::kRequestOutOfRange;
      std::cout << "ERROR: Option Records are empty for Start Routine of 0x" << std::hex << routineId << std::endl;
      std::cout << "Start RID : Negative Response = 0x" << std::hex << static_cast<uint16_t>( lResponseValue ) << std::endl;
   }
   else if( 0xFFU != optionRecord.front() )
   {
      lResponseValue = ara::diag::DiagUdsNrcErrc::kRequestOutOfRange;
      std::cout << "ERROR: Option Records byte 1 is invalid Start Routine of 0x" << std::hex << routineId << std::endl;
      std::cout << "Start RID : Negative Response = 0x" << std::hex << static_cast<uint16_t>( lResponseValue ) << std::endl;
   }
   else if( ROUTINE_STARTED == m_routineStates.at( routineId ) )
   {
      lResponseValue = ara::diag::DiagUdsNrcErrc::kRequestSequenceError;
      std::cout << "ERROR: Routine is already started RID 0x" << std::hex << routineId << std::endl;
      std::cout << "Start RID : Negative Response = 0x" << std::hex << static_cast<uint16_t>( lResponseValue ) << std::endl;
   }
   else
   {
      isResult                        = true;
      m_routineStates.at( routineId ) = ROUTINE_STARTED;
      lResponseValue                  = (ara::diag::DiagUdsNrcErrc) 0U;
      operationOutput.responseData    = { { 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U } };

      std::cout << "Start Response Data: ";

      for(auto byte : operationOutput.responseData)
      {
         std::cout << "0x" << (int) byte << " ";
      }
      std::cout << std::hex << std::endl;

      std::cout << "OK: Routine is started successfully 0x" << std::hex << routineId << std::endl;
   }

   return isResult;
}

bool GenericRoutineServiceAppl::StopRoutine_ValidationCheck( uint16_t routineId, ara::core::Span<const std::uint8_t> requestData,
                                                             ara::diag::DiagUdsNrcErrc& lResponseValue, ara::diag::GenericRoutine::OperationOutput& operationOutput )
{
   bool                 isResult { false };
   std::vector<uint8_t> optionRecord;

   optionRecord.clear();
   optionRecord.insert( optionRecord.begin(), requestData.begin(), requestData.end() );

   if( optionRecord.empty() )
   {
      lResponseValue = ara::diag::DiagUdsNrcErrc::kRequestOutOfRange;
      std::cout << "ERROR: Option Records are empty for Start Routine of 0x" << std::hex << routineId << std::endl;
      std::cout << "Stop RID : Negative Response = 0x" << std::hex << static_cast<uint16_t>( lResponseValue )
                << std::endl;
   }
   else if( 0xFFU != optionRecord.front() )
   {
      lResponseValue = ara::diag::DiagUdsNrcErrc::kRequestOutOfRange;
      std::cout << "ERROR: Option Records byte 1 is invalid Start Routine of 0x" << std::hex << routineId << std::endl;
      std::cout << "Stop RID : Negative Response = 0x" << std::hex << static_cast<uint16_t>( lResponseValue )
                << std::endl;
   }
   else if( ROUTINE_IDLE == m_routineStates.at( routineId ) )
   {
      lResponseValue = ara::diag::DiagUdsNrcErrc::kRequestSequenceError;
      std::cout << "ERROR: Invalid Sequence of calls. Routine is not started yet 0x" << std::hex << routineId << std::endl;
      std::cout << "Stop RID : Negative Response = 0x" << std::hex << static_cast<uint16_t>( lResponseValue )
                << std::endl;
   }
   else if( ROUTINE_STOPPED == m_routineStates.at( routineId ) )
   {
      lResponseValue = ara::diag::DiagUdsNrcErrc::kRequestSequenceError;
      std::cout << "ERROR: Invalid Sequence of calls. Routine is already stopped 0x" << std::hex << routineId << std::endl;
      std::cout << "Stop RID : Negative Response = 0x" << std::hex << static_cast<uint16_t>( lResponseValue )
                << std::endl;
   }
   else
   {
      isResult                        = true;
      m_routineStates.at( routineId ) = ROUTINE_STOPPED;
      lResponseValue                  = (ara::diag::DiagUdsNrcErrc) 0U;
      operationOutput.responseData    = { { 0x00U, 0x00U } };

      std::cout << "Stop Response Data: ";

      for(auto byte : operationOutput.responseData)
      {
         std::cout << "0x" << (int) byte << std::hex << " ";
      }
      std::cout << std::hex << std::endl;

      std::cout << "OK: Routine is stopped successfully 0x" << std::hex << routineId << std::endl;
   }

   return isResult;
}

bool GenericRoutineServiceAppl::RequestResultRoutine_ValidationCheck( uint16_t routineId, ara::core::Span<const std::uint8_t> requestData,
                                                                      ara::diag::DiagUdsNrcErrc& lResponseValue, ara::diag::GenericRoutine::OperationOutput& operationOutput )
{
   bool isResult { false };

   (void) requestData;

   if( ROUTINE_IDLE == m_routineStates.at( routineId ) )
   {
      lResponseValue = ara::diag::DiagUdsNrcErrc::kRequestSequenceError;
      std::cout << "ERROR: Invalid Sequence of calls. Routine was never started. 0x" << std::hex << routineId << std::endl;
      std::cout << "Req.Result RID : Negative Response = 0x" << std::hex << static_cast<uint16_t>( lResponseValue ) << std::endl;
   }
   else
   {
      isResult                        = true;
      m_routineStates.at( routineId ) = ( ROUTINE_STOPPED == m_routineStates.at( routineId ) ) ? ROUTINE_IDLE : m_routineStates.at( routineId );
      lResponseValue                  = (ara::diag::DiagUdsNrcErrc) 0U;
      operationOutput.responseData.clear();
      operationOutput.responseData = { { 0x00U, 0x00U } };

      std::cout << "Req.Result Response Data: ";

      for(auto byte : operationOutput.responseData)
      {
         std::cout << "0x" << (int) byte << std::hex << " ";
      }
      std::cout << std::endl;

      std::cout << "OK: Request routine result is called successfully. 0x" << std::hex << routineId << std::endl;
   }

   return isResult;
}

void GenericRoutineServiceAppl::setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test )
{
   m_cancellationHandlerTest = cancellation_handler_test;
}

} // namespace swc

}

}
