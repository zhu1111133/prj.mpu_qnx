/*!
 * \file
 *
 * \brief      Contains the class declaration of dia::Conversation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_ENGINE_CONVERSATION_SESSION_LISTENER_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_CONVERSATION_SESSION_LISTENER_H_INCLUDED

#include <dia_core.h>

#include <dia_InterfaceManager.h>
#include "dia_ISessionListener.h"

#include <dia_ObjectWithUID.h>

namespace dia {

namespace engine {

class ConversationSessionListener
   : public ukernel::ObjectWithUID,
     public ISessionListener
{
public:
   //! c`tor
   ConversationSessionListener( std::string const& f_Name )
      : ukernel::Object(),
        Listener(),
        ObjectWithUID( f_Name ),
        ISessionListener()
   {
      (void) ukernel::setInterfaceListener<ISessionListener>( this );
   }

   //! d'tor
   ~ConversationSessionListener() override
   {
      (void) ukernel::unsetInterfaceListener<ISessionListener>( this );
   }

   //! derived from ISessionListener
   void vOnSessionChanged( uint8_t const f_newSessionId, uint8_t const f_oldSessionId ) override;

   //! constant for invalid session id
   static const uint8_t SESSION_ID_INVALID { 0x00U };

private:
   //! stores the session id
   uint8_t m_diagnosticSessionId { SESSION_ID_INVALID };
};

} // namespace engine

} // namespace dia

#endif // DIA_COREPLUGIN_ENGINE_CONVERSATION_SESSION_LISTENER_H_INCLUDED
