/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 *
 */
#ifndef DIA_COREPLUGIN_ENGINE_DIA_MOCK_MESSAGEBUFFERUDS_WITH_MOCKED_POS_NEG_RESP_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_MOCK_MESSAGEBUFFERUDS_WITH_MOCKED_POS_NEG_RESP_H_INCLUDED

#include "gmock/gmock.h"  // Brings in Google Mock.
#include "../../dia_MessageBufferUDS.h"

namespace dia {

namespace engine {

class MockMessageBufferUDSWithMockedPosNegResp
   : public MessageBufferUDS
{
public:

   MockMessageBufferUDSWithMockedPosNegResp(
      const uint8_t     byteBuffer[],
      uint16_t          length,
      tFuncSendResponse funcResponseSend,
      enBufferState     enState                  = holds_request,
      tCookieType       cookie                   = 0,
      const bool        f_IsInternal             = false,
      const bool        f_IsValidationSuppressed = false
      )
      : MessageBufferUDS( byteBuffer, length, funcResponseSend, enState, cookie, f_IsInternal, f_IsValidationSuppressed )
   {
   }

   MockMessageBufferUDSWithMockedPosNegResp(
      const std::vector<uint8_t>& byteBuffer,
      tFuncSendResponse           funcResponseSend,
      enBufferState               enState                  = holds_request,
      tCookieType                 cookie                   = 0,
      const bool                  f_IsInternal             = false,
      const bool                  f_IsValidationSuppressed = false
      )
      : MessageBufferUDS( byteBuffer, funcResponseSend, enState, cookie, f_IsInternal, f_IsValidationSuppressed )
   {
   }

   MockMessageBufferUDSWithMockedPosNegResp(
      std::shared_ptr<ukernel::Message> f_pMsg,
      const tFuncSendResponse           pFuncResponseSend = nullptr
      )
      : MessageBufferUDS( f_pMsg, pFuncResponseSend )
   {
   }

   ~MockMessageBufferUDSWithMockedPosNegResp() override
   {
   }

   MOCK_CONST_METHOD0( isResponsePendingNRCSent, bool() );
   MOCK_CONST_METHOD0( isRequestInternal, bool() );
   MOCK_METHOD1( setConfirmationStatusType, void (enConfirmationStatusType const f_ReponseType) );
   MOCK_METHOD0( vSetPosResp, void() );
   MOCK_METHOD1( vSetNegResp, void (uint8_t const u8NegRespCode) );
};

} // namespace engine

} // namespace dia
#endif /* DIA_COREPLUGIN_ENGINE_DIA_MOCK_MESSAGEBUFFERUDS_WITH_MOCKED_POS_NEG_RESP_H_INCLUDED */
