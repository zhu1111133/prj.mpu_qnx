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
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_ENGINE_CONVERSATION_SESSION_LISTENER_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_CONVERSATION_SESSION_LISTENER_H_INCLUDED

#include <dia_core.h>

#include <dia_Conversation.h>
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
   //! Returns the testerAddress from the message in engine
   uint64_t getActiveTesterAddress( EngineUds* f_engineUds_p ) const;

   //! Returns the conversation that requested the session change
   Conversation* getConversation() const;

   //! stores the session id
   uint8_t m_diagnosticSessionId { SESSION_ID_INVALID };
};

} // namespace engine

} // namespace dia

#endif // DIA_COREPLUGIN_ENGINE_CONVERSATION_SESSION_LISTENER_H_INCLUDED
