/*!
 * \file       dia_ServiceHandlerResponseOnEvent.h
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

#ifndef DIA_COREPLUGIN_SERVICE_HANDLER_RESPONSE_ON_EVENT_H_INCLUDED
#define DIA_COREPLUGIN_SERVICE_HANDLER_RESPONSE_ON_EVENT_H_INCLUDED

#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_GetterDefaultSession.h>
#include "dia_ResponseOnEventTypes.h"

namespace dia {

namespace roe {

class ResponseOnEventEventRequest;

class ServiceHandlerResponseOnEvent
   : public engine::ServiceHandlerUDSWithSPR,
     public engine::GetterDefaultSession
{
public:
   explicit ServiceHandlerResponseOnEvent( uint8_t f_subFun );

   ~ServiceHandlerResponseOnEvent() override;

   //! copy constructor no implementation
   ServiceHandlerResponseOnEvent( ServiceHandlerResponseOnEvent const& ) = delete;

   //! assignment operator no implementation
   ServiceHandlerResponseOnEvent& operator=( ServiceHandlerResponseOnEvent const& ) = delete;

   //! move constructor no implementation
   ServiceHandlerResponseOnEvent( ServiceHandlerResponseOnEvent&& ) = delete;

   //! move assignment operator no implementation
   ServiceHandlerResponseOnEvent& operator=( ServiceHandlerResponseOnEvent&& ) = delete;

   //! process the received request
   void vProcessRequest( std::vector<tArgsType> const& f_vecArgs ) override;

protected:
   //! validate the request
   virtual tDiaResult validateRequest() const;

   //! validate the eventTimeWindow in relation to the request type info
   static tDiaResult validateEventTimeWindow( ResponseOnEventType f_requestType, EventWindowType f_eventWindowTime );

   //! validate the storageState bit
   static tDiaResult validateStorageState( ResponseOnEventTypeWrapper f_requestType );

   //! check if the active session is the Default one
   static tDiaResult checkForDefaultSession();

   //! validate the DID value
   static tDiaResult validateDID( uint16_t f_did );

   //! build a ROERequest object (for internal use)
   virtual tDiaResult buildRequestObject( ResponseOnEventEventRequest& f_outRequest ) const;

   //! build the common data of a ROERequest object (for internal use)
   static tDiaResult buildRequestObject_commonData( engine::MessageBuffer const& f_messageBuff, ResponseOnEventEventRequest& f_outRequest );

   //! build a ROERequest object (for internal use) from the onChangeOfDataIdentifier request related data
   static void buildRequestObject_onChangeOfDataIdentifier( engine::MessageBuffer const& f_messageBuff, ResponseOnEventEventRequest& f_outRequest );

   //! function to verify if STRT(service to respond to) defines a not supported service
   static tDiaResult validateSTRT( uint8_t f_sid, uint8_t const* f_strtBuffer_p, uint32_t f_strtBufferLength );

   //! function to verify the STRT's length
   static tDiaResult validateSTRT_length( engine::EngineServer* const f_engineServer_p, uint8_t f_sid, uint32_t f_strtBufferLength );

   //! function to verify the STRT's security levels
   static tDiaResult validateSTRT_securityLevels( engine::EngineServer* const f_engineServer_p, uint8_t f_sid );

   //! function to verify if the STRT can be executed in the current session
   static tDiaResult validateSTRT_activeSession( engine::EngineServer* const f_engineServer_p, uint8_t f_sid );

   //! function to verify the STRT's suppressPosResponseMessageIndication bit
   static tDiaResult validateSTRT_suppressPosResponseBit( uint8_t f_sid, uint8_t const* f_strtBuffer_p, uint32_t f_strtBufferLength );

   //! build and send a positive response message
   void sendROEPositiveResponse() const;
};

} // roe

} // dia

#endif
