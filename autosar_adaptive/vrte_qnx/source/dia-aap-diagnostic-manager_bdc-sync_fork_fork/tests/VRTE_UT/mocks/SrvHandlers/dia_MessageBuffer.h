/*!
 * \file    dia_MessageBuffer.h
 *
 * \class   MessageBuffer
 *
 * \brief   Mock for MessageBuffer Class
 *
 * \ingroup  mock
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_MESSAGEBUFFER_MOCK_H_
#define DIA_MESSAGEBUFFER_MOCK_H_

#include "gmock/gmock.h"
#include <dia_core.h>
#include <dia_Message.h>

namespace dia {

namespace engine {

class MessageBuffer
{
   enum enBufferState
   {
      holds_request = 0,
      holds_request_internal,
      holds_response
   };

   // function pointer to functions used to send responses via the communication channel to the external tester
   typedef void (* tFuncSendResponse) ( MessageBuffer const* const f_pMsgBuffer );

public:
   MessageBuffer()
   {
   }

   MessageBuffer( const dia::engine::MessageBuffer& )
   {
   }

   //! class constructor
   MessageBuffer(
      const uint8_t*,
      const uint32_t,
      const tFuncSendResponse pFuncResponseSend        = 0,
      const tCookieType       cookie                   = tCookieType (nullptr),
      const bool              f_IsInternal             = false,
      const bool              f_IsValidationSuppressed = false
      )
   {
      (void) pFuncResponseSend;
      (void) cookie;
      (void) f_IsInternal;
      (void) f_IsValidationSuppressed;
   }

   //! class constructor
   MessageBuffer(
      const uint8_t*,
      const uint32_t,
      const tFuncSendResponse,
      const dia_enProtocol protocol                 = DIA_EN_PROTOCOL_UDS,
      const enBufferState  state                    = holds_request,
      const tCookieType    cookie                   = tCookieType (nullptr),
      const bool           f_IsInternal             = false,
      const bool           f_IsValidationSuppressed = false
      )
   {
      (void) protocol;
      (void) state;
      (void) cookie;
      (void) f_IsInternal;
      (void) f_IsValidationSuppressed;
   }

   MessageBuffer(
      const std::vector<uint8_t>&,
      const tFuncSendResponse,
      const dia_enProtocol protocol                 = DIA_EN_PROTOCOL_UDS,
      const enBufferState  state                    = holds_request,
      const tCookieType    cookie                   = tCookieType (nullptr),
      const bool           f_IsInternal             = false,
      const bool           f_IsValidationSuppressed = false
      )
   {
      (void) protocol;
      (void) state;
      (void) cookie;
      (void) f_IsInternal;
      (void) f_IsValidationSuppressed;
   }

   //! class constructor
   MessageBuffer(
      std::shared_ptr<ukernel::Message>,
      const tFuncSendResponse pFuncResponseSend = nullptr
      )
   {
      (void) pFuncResponseSend;
   }

   virtual ~MessageBuffer( void )
   {
   }

   MOCK_METHOD0( u8GetBuffer, uint8_t * ( void ) );
   MOCK_CONST_METHOD0( u8GetBuffer, uint8_t const* ( void ) );
   MOCK_CONST_METHOD0( u32GetDataLength, uint32_t( void ) );
   MOCK_METHOD0( vSetPosResp, void (void) );
   MOCK_METHOD1( vSetDataLength, void (uint32_t) );
   MOCK_METHOD2( vSetDataU8, tDiaResult( uint32_t, uint8_t ) );
   MOCK_METHOD3( setDataArray, tDiaResult( std::size_t const, std::size_t const, std::vector<uint8_t>::iterator ) );
   MOCK_METHOD( const std::shared_ptr<ukernel::Message>, getMessage, ( ) );
};

} // namespace engine

} // namespace dia
#endif /* DIA_MESSAGEBUFFER_MOCK_H_ */
