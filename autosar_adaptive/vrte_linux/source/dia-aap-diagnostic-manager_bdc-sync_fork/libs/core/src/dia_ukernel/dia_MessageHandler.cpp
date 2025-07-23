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
 * \copyright  (c) 2015-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MessageHandler.h"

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

tDiaResult MessageHandler::handleMessage( std::shared_ptr<Message> msg )
{
   return forwardMessage( msg );
}

tDiaResult MessageHandler::forwardMessage( std::shared_ptr<Message> msg )
{
   return ( m_spNextHandler ) ? m_spNextHandler->handleMessage( msg ) : DIA_E_NOT_AVAILABLE;
}

tDiaResult MessageHandler::cancelMessage()
{
   DIA_TR_SCOPE();

   return forwardCancellation();
}

tDiaResult MessageHandler::forwardCancellation()
{
   DIA_TR_SCOPE();

   return ( m_spNextHandler ) ? m_spNextHandler->cancelMessage() : DIA_E_NOT_AVAILABLE;
}

} // namespace ukernel

} // namespace dia
