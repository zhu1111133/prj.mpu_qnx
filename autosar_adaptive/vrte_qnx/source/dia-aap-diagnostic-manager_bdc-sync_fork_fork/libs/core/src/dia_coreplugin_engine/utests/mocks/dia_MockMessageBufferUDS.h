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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 *
 */
#ifndef DIA_COREPLUGIN_ENGINE_DIA_MOCK_MESSAGEBUFFERUDS_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_MOCK_MESSAGEBUFFERUDS_H_INCLUDED

#include "gmock/gmock.h"  // Brings in Google Mock.
#include "../../dia_MessageBufferUDS.h"

namespace dia {

namespace engine {

class MockMessageBufferUDS
   : public MessageBufferUDS
{
public:

   MockMessageBufferUDS(
      const uint8_t     f_byteBuffer[],
      uint16_t          f_length,
      tFuncSendResponse f_funcResponseSend,
      enBufferState     f_enState                = holds_request,
      tCookieType       f_cookie                 = 0,
      const bool        f_IsInternal             = false,
      const bool        f_IsValidationSuppressed = false
      )
      : MessageBufferUDS( f_byteBuffer, f_length, f_funcResponseSend, f_enState, f_cookie, f_IsInternal, f_IsValidationSuppressed )
   {
      //set default behavior
      // ON_CALL( *this, needToSuppressResponse ).WillByDefault( [this]( ) -> bool
      // {
      //    return mock_call_nonmock_needToSuppressResponse( );
      // } );
   }

   MockMessageBufferUDS(
      const std::vector<uint8_t>& f_byteBuffer,
      tFuncSendResponse           f_funcResponseSend,
      enBufferState               f_enState                = holds_request,
      tCookieType                 f_cookie                 = 0,
      const bool                  f_IsInternal             = false,
      const bool                  f_IsValidationSuppressed = false
      )
      : MessageBufferUDS( f_byteBuffer, f_funcResponseSend, f_enState, f_cookie, f_IsInternal, f_IsValidationSuppressed )
   {
      //set default behavior
      // ON_CALL( *this, needToSuppressResponse ).WillByDefault( [this]( ) -> bool
      // {
      //    return mock_call_nonmock_needToSuppressResponse( );
      // } );
   }

   MockMessageBufferUDS(
      std::shared_ptr<ukernel::Message> f_msg_sp,
      const tFuncSendResponse           f_funcSendResponse_p = nullptr
      )
      : MessageBufferUDS( f_msg_sp, f_funcSendResponse_p )
   {
   }

   ~MockMessageBufferUDS() override
   {
   }

   void setBufferToNullptr()
   {
      m_buffer_p = nullptr;
   }

   MOCK_CONST_METHOD0( isResponsePendingNRCSent, bool() );
   MOCK_CONST_METHOD0( isRequestInternal, bool() );
   MOCK_METHOD1( setConfirmationStatusType, void (enConfirmationStatusType const f_ReponseType) );
   //MOCK_CONST_METHOD0( needToSuppressResponse, bool() );

   //MOCK_CONST_METHOD0(isFunctionalAddressed, bool());
   //MOCK_CONST_METHOD1(getDataU8, uint8_t(uint32_t const));
   //MOCK_CONST_METHOD0(u32GetDataLength, uint32_t());

   bool mock_call_nonmock_needToSuppressResponse()
   {
      return MessageBufferUDS::needToSuppressResponse();
   }
};

} // namespace engine

} // namespace dia
#endif /* DIA_COREPLUGIN_ENGINE_DIA_MOCK_MESSAGEBUFFERUDS_H_INCLUDED */
