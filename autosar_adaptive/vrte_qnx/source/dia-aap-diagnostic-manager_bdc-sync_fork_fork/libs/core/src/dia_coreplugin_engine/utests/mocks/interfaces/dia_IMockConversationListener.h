/*!
 * \file
 *
 * \brief      mock listener of dia::IConversationListener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_IMOCK_CONVERSATION_LISTENER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_IMOCK_CONVERSATION_LISTENER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_IConversationListener.h>

namespace dia {

namespace engine {

/*!
 * \class   dia::IMockConversationListener
 *
 * \brief   mock of IConversationListener
 *
 * \see     IConversationListener
 *
 * \ingroup dia_Conversation
 *
 */
class IMockConversationListener
   : public IConversationListener
{
public:
   //! c'tor
   IMockConversationListener()
   {
   }

   //! d'tor
   ~IMockConversationListener() override
   {
   }

   //! method is called when the conversation status is changed
   MOCK_METHOD( void, vOnConversationStatusUpdate, ( const Conversation&, bool, bool ) );

   //! method is called when security level has changed
   MOCK_METHOD( void, vOnConversationSecurityLevelUpdate, ( const Conversation&, std::shared_ptr<const security::SecurityLevel>, security::SecurityLevelStatus ) );

   //! method is called when session has updated
   MOCK_METHOD( void, vOnConversationSessionUpdate, ( const Conversation&, const Session*, const Session* ) );

   //! method is called on each change of conversation object
   MOCK_METHOD( void, vOnConversationUpdate, ( const Conversation& ) );

   //! method is called on each change of conversation object
   MOCK_METHOD( void, vOnConversationS3TimerElapsed, ( const Conversation& ) );
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_IMOCK_CONVERSATION_LISTENER_H_INCLUDED
