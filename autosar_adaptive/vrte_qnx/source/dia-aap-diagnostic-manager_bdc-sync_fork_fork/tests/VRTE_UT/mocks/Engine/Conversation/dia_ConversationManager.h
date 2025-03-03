//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_ENGINE_CONVERSATION_MANAGER_DIA_CONVERSATION
#define TESTS_VRTE_UT_MOCKS_ENGINE_CONVERSATION_MANAGER_DIA_CONVERSATION

#include <string>

#include <gmock/gmock.h>

namespace dia {

namespace engine {

class ConversationManager
{
public:
   ConversationManager( uint32_t, std::string const& )
   {
   }

   virtual ~ConversationManager()
   {
   }

   MOCK_METHOD( std::shared_ptr<Conversation>, getConversation, ( uint64_t f_testerAddress ), ( const ) );
};

} // namespace engine

} // namespace dia

#endif // include protection
