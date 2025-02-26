/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ukernel
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_MessageHandler.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

void MessageHandler::addHandlerBack( std::shared_ptr<MessageHandler> f_MsgHandler )
{
   if( nullptr == f_MsgHandler )
   {
      return;
   }

   if( nullptr == m_spNextHandler )
   {
      m_spNextHandler = f_MsgHandler;
   }
   else
   {
      std::shared_ptr<MessageHandler> lastHandler = m_spNextHandler;

      while( nullptr != lastHandler->m_spNextHandler )
      {
         lastHandler = lastHandler->m_spNextHandler;
      }
      lastHandler->m_spNextHandler = f_MsgHandler;
   }
}

tDiaResult MessageHandler::handleMessage( std::shared_ptr<Message> /*f_msg_sp*/ )
{
   return DIA_E_SERVICE_HANDLER_MESSAGE_NEEDS_TO_BE_CONSUMED_BY_SOMEONE_ELSE;
}

tDiaResult MessageHandler::iterateThroughHandlers( std::shared_ptr<Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   tDiaResult handleMsgResult { handleMessage( f_msg_sp ) };

   if( DIA_E_SERVICE_HANDLER_MESSAGE_NEEDS_TO_BE_CONSUMED_BY_SOMEONE_ELSE == handleMsgResult )
   {
      std::shared_ptr<MessageHandler> nextHandler { m_spNextHandler };

      uint32_t counter { 0U };
      uint32_t maxIterations { 100U };

      while( nextHandler && ( DIA_E_SERVICE_HANDLER_MESSAGE_NEEDS_TO_BE_CONSUMED_BY_SOMEONE_ELSE == handleMsgResult ) && ( ++counter < maxIterations ) )
      {
         handleMsgResult = nextHandler->handleMessage( f_msg_sp );

         if( DIA_E_SERVICE_HANDLER_MESSAGE_NEEDS_TO_BE_CONSUMED_BY_SOMEONE_ELSE == handleMsgResult )
         {
            nextHandler = nextHandler->getNextHandler();
         }
      }

      if( !nextHandler )
      {
         handleMsgResult = DIA_E_NOT_AVAILABLE;
      }
      else if( counter >= maxIterations )
      {
         DIA_TR_WRN( "Max number of iterations (%u) reached in chain of responsibility. Maybe there is a loop in the chain or the maximum value needs to be increased", counter );
         handleMsgResult = DIA_FAILED;
      }
      else
      {
         DIA_TR_INF( "return from chain of responsibility with error code %u", handleMsgResult );
      }
   }

   return handleMsgResult;
}

tDiaResult MessageHandler::cancelMessage( uint16_t const /* f_msgIdentifier*/ )
{
   DIA_TR_SCOPE();

   return DIA_E_SERVICE_HANDLER_MESSAGE_NEEDS_TO_BE_CONSUMED_BY_SOMEONE_ELSE;
}

tDiaResult MessageHandler::iterateHandlersForCancellation( uint16_t const f_msgIdentifier )
{
   DIA_TR_SCOPE();

   tDiaResult handleMsgResult { cancelMessage( f_msgIdentifier ) };

   if( DIA_E_SERVICE_HANDLER_MESSAGE_NEEDS_TO_BE_CONSUMED_BY_SOMEONE_ELSE == handleMsgResult )
   {
      std::shared_ptr<MessageHandler> nextHandler { m_spNextHandler };

      uint32_t counter { 0U };
      uint32_t maxIterations { 100U };

      while( nextHandler && ( DIA_E_SERVICE_HANDLER_MESSAGE_NEEDS_TO_BE_CONSUMED_BY_SOMEONE_ELSE == handleMsgResult ) && ( ++counter < maxIterations ) )
      {
         handleMsgResult = nextHandler->cancelMessage( f_msgIdentifier );

         if( DIA_E_SERVICE_HANDLER_MESSAGE_NEEDS_TO_BE_CONSUMED_BY_SOMEONE_ELSE == handleMsgResult )
         {
            nextHandler = nextHandler->getNextHandler();
         }
      }

      if( !nextHandler )
      {
         handleMsgResult = DIA_E_NOT_AVAILABLE;
      }
      else if( counter >= maxIterations )
      {
         DIA_TR_WRN( "Max number of iterations (%u) reached in chain of responsibility. Maybe there is a loop in the chain or the maximum value needs to be increased", counter );
         handleMsgResult = DIA_FAILED;
      }
      else
      {
         DIA_TR_INF( "return from chain of responsibility with error code %u", handleMsgResult );
      }
   }

   return handleMsgResult;
}

} // namespace ukernel

} // namespace dia
