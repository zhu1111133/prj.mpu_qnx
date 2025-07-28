/// @file
/// @copyright 2020 Robert Bosch GmbH. All rights reserved.

#include <ara/diag/conversation.h>
#include <ara/diag/internal/ConversationImpl.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComConversationManager.h>

namespace ara {

namespace diag {

Conversation::Conversation( Impl& f_impl )
   : m_impl( f_impl )
{
}

Conversation::~Conversation()
{
}

} // namespace diag

} // namespace ara
