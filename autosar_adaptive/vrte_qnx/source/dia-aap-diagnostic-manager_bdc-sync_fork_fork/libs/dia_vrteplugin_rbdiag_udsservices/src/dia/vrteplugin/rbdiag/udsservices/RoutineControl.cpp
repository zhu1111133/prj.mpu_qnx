//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "RoutineControl.h"
#include <dia_defsUds.h>
#include <dia_EngineManager.h>
#include <dia_EngineServer.h>
#include <dia_IRoutineControl.h>
#include "VrteInternalNrcMapping.hpp"

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

RoutineControl::RoutineControl( const std::string& routineName, std::uint16_t rid, routines::RoutineType routineType,
                                std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier,
                                std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesRespLengthMap )
   : routines::Routine( routineName, rid, routineType, routines::RoutineMonitoringMode::NOT_SUPPORTED ),
     mErrorCode( DIA_SUCCESS ),
     processProxy( process_proxy ),
     araDiagInstanceSpecifier( ara_diag_instance_specifier ),
     bytesRespLengthMap( bytesRespLengthMap )
{
}

RoutineControl::~RoutineControl()
{
}

dia::tDiaResult RoutineControl::activate()
{
   routines::RoutineCtrlManager* routingCtrlMgr = routines::getInstanceOfRoutineControlManager();

   return routingCtrlMgr->addRoutine( this->getptr() );
}

dia::tDiaResult RoutineControl::deactivate()
{
   // TODO
   // There is noengine_server->bRemoveServiceHandler(this).
   // => Will leak or maybeaccesses after deletion.
   // Needs tobe clarified how this can beavoided.
   return dia::DIA_SUCCESS;
}

dia::tDiaResult RoutineControl::start( std::vector<uint8_t>& routineControlArg, uint8_t, const std::shared_ptr<ukernel::Message>& f_message_sp )
{
   DIA_TR_SCOPE();

   // store shared ptr to message for stop and timeout of routine (this is mandatory for all derivations of method "start")
   m_message_sp = f_message_sp;

   uint16_t routineId = getRoutineID();

   mResults.clear();
   setResultReady( false ); // Reset the result ready flag
   routineControlArg.insert( routineControlArg.begin(), (uint8_t) routineId );
   routineControlArg.insert( routineControlArg.begin(), ( uint8_t ) ( routineId >> 8 ) );
   routineControlType = bosch::vrte::dia::rb_diag_udsservices::RoutineControlType::RoutineControlStart;
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart, ara::core::Span<const std::uint8_t>( routineControlArg ), m_message_sp );

   processProxy->process( this, araDiagInstanceSpecifier, udsServiceRequest );

   return DIA_SUCCESS;
}

dia::tDiaResult RoutineControl::stop( std::vector<uint8_t>& routineControlArg )
{
   DIA_TR_SCOPE();
   uint16_t routineId = getRoutineID();

   mResults.clear();
   setResultReady( false ); // Reset the result ready flag
   routineControlArg.insert( routineControlArg.begin(), (uint8_t) routineId );
   routineControlArg.insert( routineControlArg.begin(), ( uint8_t ) ( routineId >> 8 ) );
   routineControlType = bosch::vrte::dia::rb_diag_udsservices::RoutineControlType::RoutineControlStop;
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop, ara::core::Span<const std::uint8_t>( routineControlArg ), m_message_sp );

   processProxy->process( this, araDiagInstanceSpecifier, udsServiceRequest );

   return DIA_SUCCESS;
}

dia::tDiaResult RoutineControl::requestResultWithOptionRecord( std::vector<uint8_t>& routineControlArg )
{
   DIA_TR_SCOPE();
   uint16_t routineId = getRoutineID();

   setResultReady( false ); // Reset the result ready flag
   routineControlArg.insert( routineControlArg.begin(), (uint8_t) routineId );
   routineControlArg.insert( routineControlArg.begin(), ( uint8_t ) ( routineId >> 8 ) );
   routineControlType = bosch::vrte::dia::rb_diag_udsservices::RoutineControlType::RoutineControlRequestResult;
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult, ara::core::Span<const std::uint8_t>( routineControlArg ), m_message_sp );

   processProxy->process( this, araDiagInstanceSpecifier, udsServiceRequest );

   return DIA_SUCCESS;
}

dia::tDiaResult RoutineControl::requestResult( std::vector<uint8_t>& results )
{
   DIA_TR_SCOPE();
   results.clear();

   if( DIA_SUCCESS == mErrorCode )
   {
      std::copy( mResults.begin(), mResults.end(), std::back_inserter( results ) );
   }
   setResultReady( false ); // Reset the result ready flag

   return mErrorCode;
}

void RoutineControl::onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse )
{
   DIA_TR_SCOPE();
   mResults.clear();

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse == serviceResponse.getResponseCode() )
   {
      const ara::core::Vector<uint8_t>& responseData  = serviceResponse.getResponseData();
      std::uint32_t                     payloadLength = static_cast<uint32_t>( responseData.size() );

      if( bytesRespLengthMap.size() > 0 )
      {
         //If routineControlType is not found then it will assign the defaul value 0 which is expected behaviour (i.e. no any response byte configured) such that response length will be checked against 0 size.
         std::uint32_t minRespLength = bytesRespLengthMap[static_cast<std::uint16_t>( routineControlType )].first;
         std::uint32_t maxRespLength = bytesRespLengthMap[static_cast<std::uint16_t>( routineControlType )].second;
         DIA_TR_INF( " RoutineControl::onServiceResponse :  minRespLength: %d , maxRespLength: %d ", minRespLength, maxRespLength );

         //Condition to check if DID contains Variable size data element and Pyload Length is either less than or greater than configured value.
         if( ( minRespLength != maxRespLength ) && ( ( payloadLength < minRespLength ) || ( payloadLength > maxRespLength ) ) )
         {
            if( payloadLength < minRespLength )
            {
               DIA_TR_INF( "RoutineControl::onServiceResponse: Response length is less than MinResponse Length Configured" );
               mErrorCode = VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
            }
            else
            {
               DIA_TR_INF( "RoutineControl::onServiceResponse: Response length is greater than MaxResponse Length Configured" );
               mErrorCode = VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong );
            }
         }
         //Condition to check if DID has only FIXED size data elements and Pyload Length is not equal to configured value.
         else if( ( minRespLength == maxRespLength ) && ( payloadLength != maxRespLength ) )
         {
            DIA_TR_INF( "RoutineControl::onServiceResponse: Response length is less than MinResponse Length Configured" );
            mErrorCode = VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
         }
         else
         {
            DIA_TR_INF( "RoutineControl::onServiceResponse: Positive response received" );
            std::copy( responseData.begin(), responseData.end(), std::back_inserter( mResults ) );
            mErrorCode = DIA_SUCCESS;
         }
      }
      else
      {
         DIA_TR_INF( "RoutineControl::onServiceResponse: map containing Min and Max response length values is empty" );
         mErrorCode = VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
      }
   }
   else
   {
      mErrorCode = VrteNrcInternalMapping::getInternalNrc( serviceResponse.getResponseCode() );
   }
   setResultReady( true );

   auto routineCtrlManagerptr = routines::getInstanceOfRoutineControlManager();

   routineCtrlManagerptr->vOnRoutineUpdate( *this );
}

void RoutineControl::vOnServiceCancel()
{
   DIA_TR_SCOPE();
   processProxy->cancel( araDiagInstanceSpecifier );

   auto routineCtrlManagerptr { routines::getInstanceOfRoutineControlManager() };

   routineCtrlManagerptr->vOnRoutineCanceled( *this );
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
