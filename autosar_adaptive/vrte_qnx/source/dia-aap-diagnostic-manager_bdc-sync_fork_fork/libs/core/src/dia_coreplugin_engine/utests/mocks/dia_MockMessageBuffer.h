/*!
 * \file
 *
 * \brief      Mock for MessageBuffer
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_ENGINE_DIA_MOCK_MESSAGE_BUFFER_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_MOCK_MESSAGE_BUFFER_H_INCLUDED

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_MessageBuffer.h>

namespace dia {

namespace engine {

class MockMessageBuffer
   : public MessageBuffer
{
public:
   MockMessageBuffer( std::vector<uint8_t> const& f_byteBuffer, const MessageBuffer::tFuncSendResponse f_funcSendResponse_p )
      : MessageBuffer( f_byteBuffer, f_funcSendResponse_p )
   {
   }

   MockMessageBuffer( std::shared_ptr<ukernel::Message> f_msg_sp, MessageBuffer::tFuncSendResponse const f_funcSendResponse_p )
      : MessageBuffer( f_msg_sp, f_funcSendResponse_p )
   {
   }

   // Prototypes for Message responses
   void vSetNegResp( uint8_t /*u8NegRespCode*/ ) override
   {
   }

   uint8_t u8GetServiceId() const override
   {
      return m_TestServiceId;
   }

   uint16_t u16GetDID() const override
   {
      return 0xFFFFU;
   }

   uint16_t u16GetRoutineIdentifier() const override
   {
      return 0xFFFFU;
   }

   MOCK_METHOD( uint8_t, u8GetSubServiceId, ( bool const f_maskOutSprBit ), ( const, override ) );
   MOCK_METHOD( bool, isWithSubfunction, ( ), ( const, override ) );
   MOCK_METHOD( uint32_t, u32GetDataLength, ( ), ( const, override ) );
   MOCK_METHOD( uint8_t, getDataU8, ( uint32_t const pos ), ( const, override ) );
   MOCK_METHOD( void, vSetPosResp, ( ), ( override ) );

   uint8_t m_TestServiceId { 0xFFU };
};

} // namespace engine

} // namespace dia
#endif // DIA_COREPLUGIN_ENGINE_DIA_MOCK_MESSAGE_BUFFER_H_INCLUDED
