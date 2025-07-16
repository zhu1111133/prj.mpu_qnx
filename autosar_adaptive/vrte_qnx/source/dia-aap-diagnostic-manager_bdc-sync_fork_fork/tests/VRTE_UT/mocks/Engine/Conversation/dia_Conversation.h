//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_ENGINE_CONVERSATION_DIA_CONVERSATION
#define TESTS_VRTE_UT_MOCKS_ENGINE_CONVERSATION_DIA_CONVERSATION

#include <string>

#include <gmock/gmock.h>

namespace dia {

namespace engine {

class Conversation
   : public ukernel::ObjectWithUID
{
public:
   Conversation( const std::string& f_instanceID )
      : ObjectWithUID( f_instanceID )
   {
   }

   virtual ~Conversation()
   {
   }

   MOCK_METHOD( void, setActivityStatus, ( bool ) );
   MOCK_METHOD( uint16_t, getTesterAddress, ( ), ( const ) );
   MOCK_METHOD( bool, getActivityStatus, ( ), ( const ) );
   MOCK_METHOD( uint16_t, getDiagnosticServerAddress, ( ), ( const ) );
   MOCK_METHOD( void, resetSessionChangeIsActive, ( ) );
   MOCK_METHOD( uint8_t, getRequestedSession, ( ), ( const ) );
   MOCK_METHOD( bool, getSessionChangeIsActive, ( ), ( const ) );
};

} // namespace engine

} // namespace dia

#endif // include protection
