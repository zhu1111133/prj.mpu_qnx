/*!
 * \file       dia_Message.h
 *
 * \brief      General purpose message class with the ability to store meta
 *             information for a shared byte buffer resource
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_DIA_MESSAGE_BUFFER_UDS_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIA_MESSAGE_BUFFER_UDS_H_INCLUDED


#include "gmock/gmock.h"
#include "dia_MessageBufferUDS.h"

using namespace dia::engine;

class MockMessageBufferUDS
{
public:
   MOCK_METHOD1( vSetNegResp, void( uint8_t ) );
   MOCK_METHOD0( vSetPosResp, void( ) );
   MOCK_CONST_METHOD0( containsNRC, bool( ) );
   MOCK_CONST_METHOD0( getNRC, uint8_t( ) );
   MOCK_CONST_METHOD0( u8GetServiceId, uint8_t( ) );
   MOCK_CONST_METHOD0( u8GetSubServiceId, uint8_t( ) );
   MOCK_CONST_METHOD0( u8GetRequestServiceId, uint8_t( ) );
   MOCK_METHOD1( setAddressingMode, void( const MessageBufferUDS::AddressingMode& ) );
   MOCK_CONST_METHOD0( getAddressingMode, MessageBufferUDS::AddressingMode( ) );
   MOCK_CONST_METHOD0( isFunctionalAddressed, bool( ) );
   MOCK_CONST_METHOD0( u16GetDID, uint16_t( ) );
   MOCK_CONST_METHOD0( u16GetRoutineIdentifier, uint16_t( ) );
   MOCK_METHOD0( vSendResponse, void( ) );
   MOCK_METHOD1( suppressPosResponse, void( bool ) );
   MOCK_CONST_METHOD0( needToSuppressPosResponse, bool( ) );
   MOCK_CONST_METHOD0( needToSuppressResponse, bool( ) );
   MOCK_CONST_METHOD0( isResponsePendingNRCSent, bool( ) );
   MOCK_METHOD1( setConfirmationStatusType, void( MessageBufferUDS::enConfirmationStatusType const ) );
   MOCK_CONST_METHOD0( getConfirmationStatusType, MessageBufferUDS::enConfirmationStatusType( ) );
};

MockMessageBufferUDS* mockMessageBufferUDSPtr { nullptr };

namespace dia 
{
namespace engine 
{

MessageBufferUDS::MessageBufferUDS(
      const uint8_t     byteBuffer[],
      uint32_t          length,
      tFuncSendResponse funcResponseSend,
      enBufferState     enState,
      tCookieType       cookie,
      const bool        f_IsInternal,
      const bool        f_IsValidationSuppressed
      ):MessageBuffer( byteBuffer, length, funcResponseSend, DIA_EN_PROTOCOL_UDS, enState, cookie, f_IsInternal, f_IsValidationSuppressed )
      {
      }

MessageBufferUDS::MessageBufferUDS(
      const std::vector<uint8_t>& byteBuffer,
      tFuncSendResponse           funcResponseSend,
      enBufferState               enState,
      tCookieType                 cookie,
      const bool                  f_IsInternal,
      const bool                  f_IsValidationSuppressed
      ):MessageBuffer( byteBuffer, funcResponseSend, DIA_EN_PROTOCOL_UDS, enState, cookie, f_IsInternal, f_IsValidationSuppressed )
      {
      }

MessageBufferUDS::MessageBufferUDS(
      std::shared_ptr<ukernel::Message> f_pMsg,
      const tFuncSendResponse           pFuncResponseSend
      ):MessageBuffer( f_pMsg, pFuncResponseSend )
      {
      }

MessageBufferUDS::MessageBufferUDS::~MessageBufferUDS(){}

void MessageBufferUDS::vSetNegResp( uint8_t u8NegRespCode )
{
   if (!mockMessageBufferUDSPtr)
   {
      std::cerr << "Initialize mockMessageBufferUDSPtr!" << std::endl;
      return;
   }
   mockMessageBufferUDSPtr->vSetNegResp( u8NegRespCode );
}

void MessageBufferUDS::vSetPosResp()
{
   if (!mockMessageBufferUDSPtr)
   {
      std::cerr << "Initialize mockMessageBufferUDSPtr!" << std::endl;
      return;
   }
   mockMessageBufferUDSPtr->vSetPosResp();
}

uint8_t MessageBufferUDS::getNRC() const
{
   if (!mockMessageBufferUDSPtr)
   {
      std::cerr << "Initialize mockMessageBufferUDSPtr!" << std::endl;
      return 0U;
   }
   return mockMessageBufferUDSPtr->getNRC();
}

uint8_t MessageBufferUDS::u8GetServiceId() const
{
   if (!mockMessageBufferUDSPtr)
   {
      std::cerr << "Initialize mockMessageBufferUDSPtr!" << std::endl;
      return 0U;
   }
   return mockMessageBufferUDSPtr->u8GetServiceId();
}

uint8_t MessageBufferUDS::u8GetSubServiceId() const
{
   if (!mockMessageBufferUDSPtr)
   {
      std::cerr << "Initialize mockMessageBufferUDSPtr!" << std::endl;
      return 0U;
   }
   return mockMessageBufferUDSPtr->u8GetSubServiceId();
}

uint16_t MessageBufferUDS::u16GetDID() const
{
   if (!mockMessageBufferUDSPtr)
   {
      std::cerr << "Initialize mockMessageBufferUDSPtr!" << std::endl;
      return 0U;
   }
   return mockMessageBufferUDSPtr->u16GetDID();
}

uint16_t MessageBufferUDS::u16GetRoutineIdentifier() const
{
   if (!mockMessageBufferUDSPtr)
   {
      std::cerr << "Initialize mockMessageBufferUDSPtr!" << std::endl;
      return 0U;
   }
   return mockMessageBufferUDSPtr->u16GetRoutineIdentifier();
}

uint8_t MessageBufferUDS::u8GetRequestServiceId() const
{
   if (!mockMessageBufferUDSPtr)
   {
      std::cerr << "Initialize mockMessageBufferUDSPtr!" << std::endl;
      return 0U;
   }
   return mockMessageBufferUDSPtr->u8GetRequestServiceId();
}

bool MessageBufferUDS::isResponsePendingNRCSent() const
{
   if (!mockMessageBufferUDSPtr)
   {
      std::cerr << "Initialize mockMessageBufferUDSPtr!" << std::endl;
      return false;
   }
   return mockMessageBufferUDSPtr->isResponsePendingNRCSent();
}

void MessageBufferUDS::vSendResponse()
{
   if (!mockMessageBufferUDSPtr)
   {
      std::cerr << "Initialize mockMessageBufferUDSPtr!" << std::endl;
      return;
   }
   mockMessageBufferUDSPtr->vSendResponse();
}

} // namespace engine

} // namespace dia

#endif /* TESTS_VRTE_UT_MOCKS_DIA_MESSAGE_BUFFER_UDS_H_INCLUDED */
