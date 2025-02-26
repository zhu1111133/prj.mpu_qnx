/*!
 * \file
 *
 * \brief      MOCK for class ara::engine::MessageBufferUDS
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_core.h>
#include <dia_MessageBufferUDS.h>
#include <dia_MessageBuffer.h>
#include <dia_Message.h>

namespace dia {

namespace engine {

MessageBufferUDS::MessageBufferUDS(
   const uint8_t     f_ByteBuffer[],
   uint32_t          f_Length,
   tFuncSendResponse f_pFuncResponseSend,
   enBufferState     f_EnState,
   tCookieType       f_pCookie,
   const bool        f_IsInternal,
   const bool        f_IsValidationSuppressed
)
   : MessageBuffer( f_ByteBuffer, f_Length, f_pFuncResponseSend, DIA_EN_PROTOCOL_UDS, f_EnState, f_pCookie, f_IsInternal, f_IsValidationSuppressed )
{
}

MessageBufferUDS::MessageBufferUDS(
   const std::vector<uint8_t>& f_ByteBuffer,
   tFuncSendResponse           f_pFuncResponseSend,
   enBufferState               f_EnState,
   tCookieType                 f_pCookie,
   const bool                  f_IsInternal,
   const bool                  f_IsValidationSuppressed
)
   : MessageBuffer( f_ByteBuffer, f_pFuncResponseSend, DIA_EN_PROTOCOL_UDS, f_EnState, f_pCookie, f_IsInternal, f_IsValidationSuppressed )
{
}

MessageBufferUDS::MessageBufferUDS(
   std::shared_ptr<ukernel::Message> f_pMsg,
   const tFuncSendResponse           f_pFuncResponseSend
)
   : MessageBuffer( f_pMsg, f_pFuncResponseSend )
{
}

MessageBufferUDS::~MessageBufferUDS() noexcept
{
}

void MessageBufferUDS::vSendResponse()
{
}

void MessageBufferUDS::vSetNegResp( uint8_t )
{
}

void MessageBufferUDS::vSetPosResp()
{
}

uint8_t MessageBufferUDS::u8GetServiceId() const
{
   return 1U;
}

uint8_t MessageBufferUDS::u8GetSubServiceId() const
{
   return 1U;
}

bool MessageBufferUDS::isWithSubfunction() const
{
   return false;
}

uint16_t MessageBufferUDS::u16GetDID() const
{
   return 1U;
}

uint16_t MessageBufferUDS::u16GetRoutineIdentifier() const
{
   return 1U;
}

uint8_t MessageBufferUDS::u8GetRequestServiceId() const
{
   return 1U;
}

bool MessageBufferUDS::isResponsePendingNRCSent() const
{
   return false;
}

} // namespace engine

} // namespace dia
