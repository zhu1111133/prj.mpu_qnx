/*!
 * \file       dia_ServiceHandlerResponseOnEvent.cpp
 *
 * \brief      ResponseOnEvent ServiceHandler class
 *
 * \details    ResponseOnEvent ServiceHandler class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "dia_ServiceHandlerResponseOnEvent.h"

#include <dia_defsUds.h>
#include <dia_MessageBufferUDS.h>
#include <dia_MessageBufferUDSWrapper.h>
#include <dia_EngineManager.h>
#include <dia_EngineServer.h>
#include <dia_EngineServerConfiguration.h>
#include <dia_ServiceAccessInfo.h>
#include <dia_LookupKey.h>
#include <dia_SecurityLevel.h>
#include <dia_ISecurityManager.h>
#include <dia_InterfaceManager.h>

#include "dia_ResponseOnEventManager.h"

namespace dia {

namespace roe {

constexpr uint32_t DIA_C_ROE_REQUEST_EVENTWINDOWTIME_POSITION  = 2U;
constexpr uint32_t DIA_C_ROE_REQUEST_DID_BYTE_1_POSITION       = 3U;
constexpr uint32_t DIA_C_ROE_REQUEST_DID_BYTE_2_POSITION       = 4U;
constexpr uint32_t DIA_C_ROE_REQUEST_STRT_SID_POSITION         = 5U;
constexpr uint32_t DIA_C_ROE_REQUEST_STRT_PARAMS_LIST_POSITION = 6U;

constexpr uint32_t DIA_C_ROE_REQUEST_ONCHANGEOFDATAIDENTIFIER_MIN_LENGTH = 6U;
constexpr uint32_t DIA_C_ROE_REQUEST_STARTRESPONSEONEVENT_LENGTH         = 3U;
constexpr uint32_t DIA_C_ROE_REQUEST_STOPRESPONSEONEVENT_LENGTH          = 3U;
constexpr uint32_t DIA_C_ROE_REQUEST_CLEARRESPONSEONEVENT_LENGTH         = 3U;

constexpr uint16_t DIA_C_ROE_REQUEST_NOT_ACCEPTED_DID_RANGE_MIN = 0xF200U;
constexpr uint16_t DIA_C_ROE_REQUEST_NOT_ACCEPTED_DID_RANGE_MAX = 0xF3FFU;

constexpr uint8_t DIA_C_ROE_ACCEPTED_STRT = 0x22U; //!< ROE_Invariant_1

ServiceHandlerResponseOnEvent::ServiceHandlerResponseOnEvent( uint8_t f_subFun )
   : Object(),
     engine::ServiceHandlerUDSWithSPR( "ServiceHandler_ResponseOnEvent", dia::engine::defsUds::DIA_C_U8_UDS_SID_RESPONSE_ON_EVENT, f_subFun )
{
   DIA_TR_SCOPE();
}

ServiceHandlerResponseOnEvent::~ServiceHandlerResponseOnEvent()
{
   DIA_TR_SCOPE();
}

tDiaResult ServiceHandlerResponseOnEvent::validateRequest() const
{
   DIA_TR_SCOPE();
   engine::MessageBuffer& msgBuffer { oDiagMsgBuffer() };

   const ResponseOnEventTypeWrapper requestType { msgBuffer.u8GetSubServiceId() };
   const uint8_t                    eventTimeWindow { msgBuffer.getDataU8( DIA_C_ROE_REQUEST_EVENTWINDOWTIME_POSITION ) };

   tDiaResult validateResult { DIA_SUCCESS };

   switch( requestType.getType() )
   {
      case ResponseOnEventType::stopResponseOnEvent:
      {
         if( DIA_C_ROE_REQUEST_STOPRESPONSEONEVENT_LENGTH != msgBuffer.u32GetDataLength() )
         {
            validateResult = DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
            break;
         }

         // validate storageState [14229-1-2020: Table 148]
         validateResult = validateStorageState( requestType );
      } break;

      case ResponseOnEventType::onChangeOfDataIdentifier:
      {
         if( msgBuffer.u32GetDataLength() < DIA_C_ROE_REQUEST_ONCHANGEOFDATAIDENTIFIER_MIN_LENGTH )
         {
            validateResult = DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
            break;
         }

         // validate storageState [14229-1-2020: Table 148]
         validateResult = validateStorageState( requestType );

         if( DIA_SUCCESS != validateResult )
         {
            break;
         }

         // validate eventTimeWindow [14229-1-2020: Table 148]
         validateResult = validateEventTimeWindow( requestType.getType(), static_cast<EventWindowType>( eventTimeWindow ) );

         if( DIA_SUCCESS != validateResult )
         {
            break;
         }

         // validate DID [14229-1-2020: Table 148]
         const uint8_t  didByte1 { msgBuffer.getDataU8( DIA_C_ROE_REQUEST_DID_BYTE_1_POSITION ) };
         const uint8_t  didByte2 { msgBuffer.getDataU8( DIA_C_ROE_REQUEST_DID_BYTE_2_POSITION ) };
         const uint16_t did { static_cast<uint16_t>( static_cast<uint16_t>( ( static_cast<uint16_t>( didByte1 ) << 8U ) ) | static_cast<uint16_t>( didByte2 ) ) };
         validateResult = validateDID( did );

         if( DIA_SUCCESS != validateResult )
         {
            break;
         }

         // validate STRT [14229-1-2020: Table 148]
         const uint8_t  sid { msgBuffer.getDataU8( DIA_C_ROE_REQUEST_STRT_SID_POSITION ) };
         const uint32_t strtBufferLength { msgBuffer.u32GetDataLength() - DIA_C_ROE_REQUEST_STRT_SID_POSITION };
         const uint8_t* strtBuffer_p { msgBuffer.u8GetBuffer() + DIA_C_ROE_REQUEST_STRT_SID_POSITION };

         validateResult = validateSTRT( sid, strtBuffer_p, strtBufferLength );
      } break;

      case ResponseOnEventType::startResponseOnEvent:
      {
         if( DIA_C_ROE_REQUEST_STARTRESPONSEONEVENT_LENGTH != msgBuffer.u32GetDataLength() )
         {
            validateResult = DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
            break;
         }

         // validate storageState [14229-1-2020: Table 148]
         validateResult = validateStorageState( requestType );
      } break;

      case ResponseOnEventType::clearResponseOnEvent:
      {
         if( DIA_C_ROE_REQUEST_CLEARRESPONSEONEVENT_LENGTH != msgBuffer.u32GetDataLength() )
         {
            validateResult = DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
            break;
         }

         // validate storageState [14229-1-2020: Table 148]
         validateResult = validateStorageState( requestType );
      } break;

      default:
      {
         DIA_TR_ERR( "Invalid request!" );

         validateResult = DIA_E_SUBFUNCTION_NOT_SUPPORTED;
      } break;
   }

   return validateResult;
}

tDiaResult ServiceHandlerResponseOnEvent::validateEventTimeWindow( ResponseOnEventType f_requestType, EventWindowType f_eventWindowTime )
{
   DIA_TR_SCOPE();

   // do not evaluate eventWindowTime if the eventType is equal to a ROE control SubFunction [14229-1-2020: Table 144]
   bool const needsValidation { ( ResponseOnEventType::onDTCStatusChange == f_requestType ) ||
                                ( ResponseOnEventType::onChangeOfDataIdentifier == f_requestType ) ||
                                ( ResponseOnEventType::onComparisonOfValues == f_requestType ) };

   if( !needsValidation )
   {
      return DIA_SUCCESS;
   }

   std::shared_ptr<ResponseOnEventManager const> const roeManager_sp { getInstanceOfResponseOnEventManager() };

   if( nullptr == roeManager_sp )
   {
      DIA_TR_ERR( "Failed to retrieve the ROEManager instance!" );

      return DIA_E_GENERAL_REJECT;
   }

   bool isWindowTimeConfigured { roeManager_sp->getConfiguration().m_isEventWindowTimeConfigured };

   // configured in DEXT: the only value supported is the one from configuration
   if( isWindowTimeConfigured && ( roeManager_sp->getConfiguration().m_eventWindowTime != f_eventWindowTime ) )
   {
      DIA_TR_ERR( "validateEventTimeWindow f_eventWindowTime:%u does not match configuration:%u",
                  static_cast<uint8_t>( f_eventWindowTime ),
                  static_cast<uint8_t>( roeManager_sp->getConfiguration().m_eventWindowTime ) );

      return DIA_E_OUT_OF_RANGE;
   }
   // not configured in DEXT: the only values supported are infiniteTimeToResponse and powerWindowTime
   else if( !isWindowTimeConfigured &&
            ( EventWindowType::infiniteTimeToResponse != f_eventWindowTime ) &&
            ( EventWindowType::powerWindowTime != f_eventWindowTime ) )
   {
      return DIA_E_OUT_OF_RANGE;
   }
   else
   {
      DIA_DBG_TR_INF( "EventWindowTime %u is supported by configuration", static_cast<uint8_t>( f_eventWindowTime ) );
   }

   EventWindowType const currentWindowTime { roeManager_sp->getWindowTime() };

   // reject the request in case there is a pending start with store event
   // and the last received windowTime is not infinite
   if( ( roeManager_sp->getStorageState() ) &&
       ( EventWindowType::unknownWindowTime == currentWindowTime ) &&
       ( EventWindowType::infiniteTimeToResponse != f_eventWindowTime ) )
   {
      return DIA_E_OUT_OF_RANGE;
   }

   return DIA_SUCCESS;
}

tDiaResult ServiceHandlerResponseOnEvent::validateStorageState( ResponseOnEventTypeWrapper f_requestType )
{
   DIA_TR_SCOPE();

   // nothing to check for doNotStoreEvent
   if( false == f_requestType.getStorageState() )
   {
      return DIA_SUCCESS;
   }

   // storeEvent is only allowed for subfunction = startResponseOnEvent
   if( ResponseOnEventType::startResponseOnEvent != f_requestType.getType() )
   {
      return DIA_E_OUT_OF_RANGE;
   }

   // check the active session
   tDiaResult result { checkForDefaultSession() };

   if( DIA_SUCCESS != result )
   {
      return result;
   }

   // check if a finite windowTime has been previously set
   std::shared_ptr<ResponseOnEventManager const> const roeManager_sp { getInstanceOfResponseOnEventManager() };

   if( nullptr != roeManager_sp )
   {
      EventWindowType const currentWindowTime { roeManager_sp->getWindowTime() };

      if( EventWindowType::powerWindowTime == currentWindowTime )
      {
         return DIA_E_OUT_OF_RANGE;
      }
   }
   else
   {
      DIA_TR_ERR( "Failed to get the ROEManager instance!" );

      return DIA_E_GENERAL_REJECT;
   }

   return DIA_SUCCESS;
}

tDiaResult ServiceHandlerResponseOnEvent::checkForDefaultSession()
{
   DIA_TR_SCOPE();

   engine::EngineManager* engineManager_p { engine::getInstanceOfEngineManager() };

   if( nullptr == engineManager_p )
   {
      DIA_TR_ERR( "Failed to get the engine manager!" );

      return DIA_E_GENERAL_REJECT;
   }

   engine::EngineServer* engine_p { nullptr };

   if( ( DIA_SUCCESS == engineManager_p->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engine_p ) ) &&
       ( nullptr != engine_p ) )
   {
      if( getDefaultSessionId() != engine_p->getActiveSessionID() )
      {
         // storeEvent is only allowed in Default session
         return DIA_E_OUT_OF_RANGE;
      }
   }
   else
   {
      DIA_TR_ERR( "Failed to get the customer uds engine!" );

      return DIA_E_GENERAL_REJECT;
   }

   return DIA_SUCCESS;
}

tDiaResult ServiceHandlerResponseOnEvent::validateDID( uint16_t f_did )
{
   DIA_TR_SCOPE();

   //ISO 14229-1-2020: Table 148
   // We dont check if the DID is dynamic (DDDID) as this range conincides with the range
   // of all possible DDDIDs (DynamicDefinedDID)
   if( ( f_did >= DIA_C_ROE_REQUEST_NOT_ACCEPTED_DID_RANGE_MIN ) &&
       ( f_did <= DIA_C_ROE_REQUEST_NOT_ACCEPTED_DID_RANGE_MAX ) )
   {
      DIA_TR_ERR( "Invalid DID value: %hu", f_did );

      return DIA_E_OUT_OF_RANGE;
   }

   std::shared_ptr<ResponseOnEventManager const> const roeManager_sp { getInstanceOfResponseOnEventManager() };

   if( nullptr == roeManager_sp )
   {
      return DIA_E_GENERAL_REJECT;
   }

   const uint32_t didLength { roeManager_sp->getDIDMaximumLength( f_did ) };

   if( ( 0U == didLength ) || ( didLength > roeManager_sp->getConfiguration().m_maxSupportedDIDLength ) )
   {
      DIA_TR_ERR( "DID(%hu) not configured or its length(%u) is exceeding the maximum accepted length(%u)"
                  , f_did
                  , didLength
                  , roeManager_sp->getConfiguration().m_maxSupportedDIDLength );

      return DIA_E_OUT_OF_RANGE;
   }

   return DIA_SUCCESS;
}

tDiaResult ServiceHandlerResponseOnEvent::validateSTRT( uint8_t f_sid, uint8_t const* f_strtBuffer_p, uint32_t f_strtBufferLength )
{
   DIA_TR_SCOPE();

   // ROE_Invariant_1
   bool isServiceAccepted = ( 0U != f_sid ) && ( DIA_C_ROE_ACCEPTED_STRT == f_sid );

   if( !isServiceAccepted || ( nullptr == f_strtBuffer_p ) || ( 0U == f_strtBufferLength ) )
   {
      DIA_TR_ERR( "Invalid STRT [SID: %hu, ParamsBytesCount: %u], accepting only SID: %hu"
                  , static_cast<uint16_t>( f_sid )
                  , f_strtBufferLength - 1U
                  , static_cast<uint16_t>( DIA_C_ROE_ACCEPTED_STRT ) );

      return DIA_E_OUT_OF_RANGE;
   }

   engine::EngineManager* engineManager_p { engine::getInstanceOfEngineManager() };
   engine::EngineServer*  engine_p { nullptr };

   if( ( nullptr != engineManager_p ) &&
       ( DIA_SUCCESS == engineManager_p->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engine_p ) ) &&
       ( nullptr != engine_p ) )
   {
      // STRT length validation
      tDiaResult validateResult { validateSTRT_length( engine_p, f_sid, f_strtBufferLength ) };

      if( DIA_SUCCESS != validateResult )
      {
         return validateResult;
      }

      // validate STRT's security levels
      validateResult = validateSTRT_securityLevels( engine_p, f_sid );

      if( DIA_SUCCESS != validateResult )
      {
         return validateResult;
      }

      // validate if the STRT can be executed in current session
      validateResult = validateSTRT_activeSession( engine_p, f_sid );

      if( DIA_SUCCESS != validateResult )
      {
         return validateResult;
      }
   }
   else
   {
      DIA_TR_ERR( "Could no get the customer uds engine!" );

      return DIA_E_GENERAL_REJECT;
   }

   // the last check is the validation of the STRT's suppressPosResponseMessageIndication bit
   return validateSTRT_suppressPosResponseBit( f_sid, f_strtBuffer_p, f_strtBufferLength );
}

tDiaResult ServiceHandlerResponseOnEvent::validateSTRT_length( engine::EngineServer* const f_engineServer_p, uint8_t f_sid, uint32_t f_strtBufferLength )
{
   DIA_TR_SCOPE();

   if( nullptr == f_engineServer_p )
   {
      DIA_TR_ERR( "Engine server is null!" );

      return DIA_E_GENERAL_REJECT;
   }

   std::shared_ptr<engine::ServiceAccessInfo> serviceConfig_sp { f_engineServer_p->getServerConfiguration().getServiceConfiguration( f_sid ) };

   if( nullptr == serviceConfig_sp )
   {
      DIA_TR_ERR( "STRT: SID not configured %hu", static_cast<uint16_t>( f_sid ) );

      return DIA_E_OUT_OF_RANGE;
   }

   // STRT length validation
   if( ( f_strtBufferLength < serviceConfig_sp->getMinBytes() ) ||
       ( f_strtBufferLength > serviceConfig_sp->getMaxBytes() ) )
   {
      DIA_TR_ERR( "STRT: Invalid length" );

      return DIA_E_OUT_OF_RANGE;
   }

   return DIA_SUCCESS;
}

tDiaResult ServiceHandlerResponseOnEvent::validateSTRT_securityLevels( engine::EngineServer* const f_engineServer_p, uint8_t f_sid )
{
   DIA_TR_SCOPE();

   if( nullptr == f_engineServer_p )
   {
      DIA_TR_ERR( "Engine server is null!" );

      return DIA_E_GENERAL_REJECT;
   }

   std::list<std::shared_ptr<security::SecurityLevel>> activeSecurityLevels {};
   security::ISecurityManager*                         secMgr_p { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryInterface<security::ISecurityManager>( &secMgr_p ) ) && ( nullptr != secMgr_p ) )
   {
      secMgr_p->getActiveLevels( activeSecurityLevels );
   }
   else
   {
      DIA_TR_WRN( "Processing: queryInterface failed." );

      return DIA_E_GENERAL_REJECT;
   }

   // STRT security levels validation
   std::shared_ptr<engine::ServiceAccessInfo> serviceConfig_sp { f_engineServer_p->getServerConfiguration().getServiceConfiguration( f_sid ) };

   if( ( nullptr != serviceConfig_sp ) && ( serviceConfig_sp->checkSecurityLevels( activeSecurityLevels ) ) )
   {
      return DIA_SUCCESS;
   }
   else
   {
      DIA_TR_ERR( "STRT: SID not configured %hu or unaccepted security levels!", static_cast<uint16_t>( f_sid ) );

      return DIA_E_OUT_OF_RANGE;
   }
}

tDiaResult ServiceHandlerResponseOnEvent::validateSTRT_activeSession( engine::EngineServer* const f_engineServer_p, uint8_t f_sid )
{
   DIA_TR_SCOPE();

   if( nullptr == f_engineServer_p )
   {
      DIA_TR_ERR( "Engine server is null!" );

      return DIA_E_GENERAL_REJECT;
   }

   const uint8_t activeSessionID { f_engineServer_p->getActiveSessionID() };

   std::shared_ptr<engine::ServiceAccessInfo> serviceConfig_sp { f_engineServer_p->getServerConfiguration().getServiceConfiguration( f_sid ) };

   // STRT session validation
   if( ( nullptr != serviceConfig_sp ) && ( serviceConfig_sp->checkSession( activeSessionID ) ) )
   {
      return DIA_SUCCESS;
   }
   else
   {
      DIA_TR_ERR( "STRT: SID not configured %hu or cannot be executed in current session %d!"
                  , static_cast<uint16_t>( f_sid )
                  , static_cast<int32_t>( activeSessionID ) );

      return DIA_E_OUT_OF_RANGE;
   }
}

tDiaResult ServiceHandlerResponseOnEvent::validateSTRT_suppressPosResponseBit( uint8_t f_sid, uint8_t const* f_strtBuffer_p, uint32_t f_strtBufferLength )
{
   DIA_TR_SCOPE();

   const engine::MessageBufferUDS        strtMessageBuffer { f_strtBuffer_p, f_strtBufferLength };
   const engine::MessageBufferUDSWrapper strtMessageBufferWrapper { &strtMessageBuffer };
   const bool                            bHasSubFunction { strtMessageBufferWrapper.getServiceHasSubfunction( f_sid ) };

   // validate "suppressPosResponseMessageIndicationBit" == false [if any]
   if( !bHasSubFunction )
   {
      return DIA_SUCCESS;
   }

   if( 2U > f_strtBufferLength )
   {
      DIA_TR_ERR( "No subfunction byte specified!" );

      return DIA_FAILED;
   }

   const uint32_t pos { 2U };
   const uint8_t  subFunction { f_strtBuffer_p[pos] };

   /*
       ISO 14229-1:2020(E) h)
       The "suppressPosResponseMessageIndicationBit" = "yes" should only be used by the client for the
       eventType = stopResponseOnEvent, startResponseOnEvent or clearResponseOnEvent. The server
       shall always return a response to the event-triggered response when the specified event is
       detected.
       -> For the serviceToRespondToRecord the "suppressPosResponseMessageIndicationBit"
       shall always be set to 0.
    */

   const bool suppressPosResponseMessageIndicationBit {
      ( ( subFunction& engine::defsUds::DIA_C_U8_UDS_SUPPRESS_POS_RESPONSE_MASK ) == engine::defsUds::DIA_C_U8_UDS_SUPPRESS_POS_RESPONSE_MASK )
   };

   if( true == suppressPosResponseMessageIndicationBit )
   {
      DIA_TR_ERR( "STRT cannot have [suppressPosResponseMessageIndicationBit] = 1!" );

      return DIA_E_OUT_OF_RANGE;
   }

   return DIA_SUCCESS;
}

tDiaResult ServiceHandlerResponseOnEvent::buildRequestObject( ResponseOnEventEventRequest& f_outRequest ) const
{
   DIA_TR_SCOPE();

   engine::MessageBuffer& msgBuffer { oDiagMsgBuffer() };

   // extract the data that is common between all ROE requests
   tDiaResult result { buildRequestObject_commonData( msgBuffer, f_outRequest ) };

   if( DIA_SUCCESS != result )
   {
      return result;
   }

   DIA_TR_INF( "SubFunctionValue: %d type %d EventWindowTime: %d TesterAddress: %hu TesterPriority: %hu"
               , static_cast<int32_t>( f_outRequest.getSubfunctionID() )
               , static_cast<int32_t>( f_outRequest.getType() )
               , static_cast<int32_t>( f_outRequest.getEventWindowTime() )
               , static_cast<uint16_t>( f_outRequest.getRequesterTesterSA() )
               , static_cast<uint16_t>( f_outRequest.getRequesterPriority() ) );

   switch( f_outRequest.getType() )
   {
      case ResponseOnEventType::startResponseOnEvent:
      case ResponseOnEventType::stopResponseOnEvent:
      case ResponseOnEventType::clearResponseOnEvent:
      {
         // nothing to do
      } break;

      case ResponseOnEventType::onChangeOfDataIdentifier:
      {
         buildRequestObject_onChangeOfDataIdentifier( msgBuffer, f_outRequest );
      } break;

      default:
      {
         DIA_TR_ERR( "Unsupported subfunction!" );

         result = DIA_E_SUBFUNCTION_NOT_SUPPORTED;
      } break;
   }

   return result;
}

tDiaResult ServiceHandlerResponseOnEvent::buildRequestObject_commonData( engine::MessageBuffer const& f_messageBuff, ResponseOnEventEventRequest& f_outRequest )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Message> message_sp { f_messageBuff.getMessage() };

   if( nullptr == message_sp )
   {
      DIA_TR_ERR( "No message object pressent on the message buffer!" );

      return DIA_E_OUT_OF_RANGE;
   }

   // get tester source address
   uint64_t testerAddress;

   if( DIA_SUCCESS != message_sp->getPropertyUInt64( std::string( "TesterAddress" ), testerAddress ) )
   {
      DIA_TR_ERR( "Could not get the tester source address from the message buffer!" );

      return DIA_E_OUT_OF_RANGE;
   }
   f_outRequest.setRequesterTesterSA( static_cast<TesterSA>( testerAddress ) );

   // get tester priority
   uint64_t testerPriority;

   if( DIA_SUCCESS != message_sp->getPropertyUInt64( std::string( "TesterPriority" ), testerPriority ) )
   {
      DIA_TR_ERR( "Could not get the tester priority from the message buffer!" );

      return DIA_E_OUT_OF_RANGE;
   }
   f_outRequest.setRequesterPriority( static_cast<::dia::roe::TesterPriority>( testerPriority ) );

   // set the event type and event window time
   f_outRequest.setSubfunctionID( f_messageBuff.u8GetSubServiceId() );
   f_outRequest.setEventWindowTime( f_messageBuff.getDataU8( DIA_C_ROE_REQUEST_EVENTWINDOWTIME_POSITION ) );

   return DIA_SUCCESS;
}

void ServiceHandlerResponseOnEvent::buildRequestObject_onChangeOfDataIdentifier( engine::MessageBuffer const& f_messageBuff, ResponseOnEventEventRequest& f_outRequest )
{
   DIA_TR_SCOPE();

   // get the DID bytes
   const uint8_t didByte1 { f_messageBuff.getDataU8( DIA_C_ROE_REQUEST_DID_BYTE_1_POSITION ) };
   const uint8_t didByte2 { f_messageBuff.getDataU8( DIA_C_ROE_REQUEST_DID_BYTE_2_POSITION ) };

   f_outRequest.addNewEventParameter( didByte1 );
   f_outRequest.addNewEventParameter( didByte2 );

   // get the SRTR(service to respond to)
   const uint8_t  sid { f_messageBuff.getDataU8( DIA_C_ROE_REQUEST_STRT_SID_POSITION ) };
   const uint32_t strtParametersCount { f_messageBuff.u32GetDataLength() - DIA_C_ROE_REQUEST_STRT_PARAMS_LIST_POSITION };

   ResponseOnEventServiceToRespondToRecord strtRecord { sid, {} };

   for( uint32_t i = 0U; i < strtParametersCount; ++i )
   {
      strtRecord.addParameter( f_messageBuff.getDataU8( DIA_C_ROE_REQUEST_STRT_PARAMS_LIST_POSITION + i ) );
   }
   f_outRequest.setSTRT( std::move( strtRecord ) );

   DIA_TR_INF( "[onChangeOfDataIdentifier] DID[ %d %d ] STRT[ SID: %d paramCount: %d ]"
               , static_cast<int32_t>( didByte1 )
               , static_cast<int32_t>( didByte2 )
               , static_cast<int32_t>( sid )
               , static_cast<int32_t>( strtParametersCount ) );
}

void ServiceHandlerResponseOnEvent::sendROEPositiveResponse() const
{
   DIA_TR_SCOPE();

   engine::MessageBuffer& msgBuffer { oDiagMsgBuffer() };

   // extract the data from the active message
   uint8_t const* messageBuffer_p = msgBuffer.u8GetBuffer();

   if( nullptr != messageBuffer_p )
   {
      constexpr uint8_t    ROE_MSG_DATA_OFFSET { 2U };
      std::vector<uint8_t> responseData {};

      uint32_t responseLength = msgBuffer.u32GetDataLength() - ROE_MSG_DATA_OFFSET;

      responseData.reserve( static_cast<size_t>( responseLength ) );
      (void) std::copy( ( messageBuffer_p + ROE_MSG_DATA_OFFSET ), &messageBuffer_p[msgBuffer.u32GetDataLength()], std::back_inserter( responseData ) );

      // according to the ISO: the response to reportActivatedEvents subfunctions shall not contain the numberOfIdentifiedEvents byte
      if( ResponseOnEventType::reportActivatedEvents != static_cast<ResponseOnEventType>( msgBuffer.u8GetSubServiceId() ) )
      {
         // add a zero for the numberOfIdentifiedEvents byte in the initial positive response message
         (void) responseData.insert( responseData.begin(), 0U );
      }

      oDiagMsgBuffer().vSetPosResp();
      oDiagMsgBuffer().vSetDataLength( static_cast<uint32_t>( responseData.size() + ROE_MSG_DATA_OFFSET ) );

      // set the new data for the response message
      (void) oDiagMsgBuffer().setDataArray( ROE_MSG_DATA_OFFSET, responseData.size(), responseData.begin() );
   }

   vResReadyAndQuit();
}

// RULECHECKER_comment(1, 1, check_parameter_name_match, "f_vecArgs is not used here, see PWI #27098", false);
void ServiceHandlerResponseOnEvent::vProcessRequest( std::vector<tArgsType> const& /*f_vecArgs*/ )
{
   DIA_TR_SCOPE();

   tDiaResult result { validateRequest() };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Invalid ROE request!" );
      vSendErrorCodeAsNRC( result );

      return;
   }

   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   if( nullptr != roeManager_sp )
   {
      ResponseOnEventEventRequest roeRequestObject;
      result = buildRequestObject( roeRequestObject );

      if( DIA_SUCCESS == result )
      {
         result = roeManager_sp->processRequest( std::move( roeRequestObject ) );

         if( DIA_SUCCESS == result )
         {
            sendROEPositiveResponse();
         }
         else
         {
            vSendErrorCodeAsNRC( result );
         }
      }
      else
      {
         vSendErrorCodeAsNRC( result );
      }
   }
   else
   {
      vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
   }
}

} // roe

} // dia
