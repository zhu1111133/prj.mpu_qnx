//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef __INCLUDED_DIA_ENGINE_UDS__
#define __INCLUDED_DIA_ENGINE_UDS__

// #include <dia_Conversation.h>
#include <dia_ConversationManager.h>
#include <dia_EngineServer.h>
#include <dia_Event.h>

#include <gmock/gmock.h>

#include <memory>

namespace dia {

namespace engine {

class EngineUds
   : public EngineServer
{
public:
   MOCK_METHOD( std::shared_ptr<ConversationManager>, getConversationManager, ( ), ( const ) );

   MOCK_METHOD( void, vEmit, ( ukernel::Event* ), ( const ) );
};

} // namespace engine

} // namespace dia

#endif
