//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef DIA_MESSAGEBUFFER_MOCK_H_
#define DIA_MESSAGEBUFFER_MOCK_H_

#include <dia_core.h>
#include <dia_Message.h>

extern uint8_t len;

namespace dia {

namespace engine {

class MessageBuffer
{
public:
   enum enBufferState
   {
      holds_request = 0,
      holds_request_internal,
      holds_response
   };

   // function pointer to functions used to send responses via the communication channel to the external tester
   typedef void (* tFuncSendResponse) ( MessageBuffer const* const f_pMsgBuffer );

   MessageBuffer()
   {
   }

   //! class constructor
   MessageBuffer(
      const uint8_t*,
      const uint32_t,
      const tFuncSendResponse f_pFuncResponseSend      = 0,
      const tCookieType       f_Cookie                 = tCookieType (nullptr),
      const bool              f_IsInternal             = false,
      const bool              f_IsValidationSuppressed = false
      )
   {
      (void) f_pFuncResponseSend;
      (void) f_Cookie;
      (void) f_IsInternal;
      (void) f_IsValidationSuppressed;
   }

   //! class constructor
   MessageBuffer(
      const uint8_t*,
      const uint32_t,
      const tFuncSendResponse,
      const dia_enProtocol f_Protocol               = DIA_EN_PROTOCOL_UDS,
      const enBufferState  f_State                  = holds_request,
      const tCookieType    f_Cookie                 = tCookieType (nullptr),
      const bool           f_IsInternal             = false,
      const bool           f_IsValidationSuppressed = false
      )
   {
      (void) f_Protocol;
      (void) f_State;
      (void) f_Cookie;
      (void) f_IsInternal;
      (void) f_IsValidationSuppressed;
   }

   MessageBuffer(
      const std::vector<uint8_t>&,
      const tFuncSendResponse,
      const dia_enProtocol f_Protocol               = DIA_EN_PROTOCOL_UDS,
      const enBufferState  f_State                  = holds_request,
      const tCookieType    f_Cookie                 = tCookieType (nullptr),
      const bool           f_IsInternal             = false,
      const bool           f_IsValidationSuppressed = false
      )
   {
      (void) f_Protocol;
      (void) f_State;
      (void) f_Cookie;
      (void) f_IsInternal;
      (void) f_IsValidationSuppressed;
   }

   //! class constructor
   MessageBuffer(
      std::shared_ptr<ukernel::Message>,
      const tFuncSendResponse f_pFuncResponseSend = nullptr
      )
   {
      (void) f_pFuncResponseSend;
   }

   virtual ~MessageBuffer( void )
   {
   }

   virtual uint8_t* u8GetBuffer( void )
   {
      uint8_t* tmp = new uint8_t( 1 );

      return tmp;
   }

   virtual uint8_t const* u8GetBuffer() const
   {
      uint8_t* tmp = new uint8_t( 1 );

      return tmp;
   }

   dia_enProtocol getProtocol( void ) const
   {
      return DIA_EN_PROTOCOL_UDS;
   }

   virtual uint8_t getDataU8( uint16_t ) const
   {
      return 0x00;
   }

   const std::shared_ptr<ukernel::Message> getMessage() const
   {
      return m_message_sp;
   }

   virtual void vSetPosResp( void )
   {
   }

   virtual void vSetDataLength( uint16_t )
   {
   }

   virtual tDiaResult setDataU8( uint16_t, uint8_t )
   {
      return DIA_SUCCESS;
   }

   virtual tDiaResult vSetDataU8( uint16_t, uint8_t )
   {
      return DIA_SUCCESS;
   }

   virtual uint32_t u32GetDataLength( void ) const
   {
      return len;
   }

   virtual bool bIsInternalRequest( void ) const
   {
      return false;
   }

   bool isRequestInternal( void ) const
   {
      return false;
   }

   virtual void vSendResponse( void )
   {
   }

private:
   std::shared_ptr<ukernel::Message> m_message_sp { nullptr };
};

}

}
#endif // include protection
