#ifndef FAKE_ARACOMCONVERSATIONMANAGER
#define FAKE_ARACOMCONVERSATIONMANAGER

#include <ara/core/result.h>
#include <ara/core/vector.h>
#include <ara/diag/conversation.h>

#include <mock_delegatee.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

class AraComConversationManager
   : public MockDelegatee<AraComConversationManager>
{
public:
   static inline const char* GetMockName()
   {
      return "AraComConversationManagerMock";
   }

   static AraComConversationManager& GetDelegatee()
   {
      return MockDelegatee<AraComConversationManager>::GetDelegatee();
   }

   MOCK_METHOD( AraComConversationManager&, getInstanceMock, ( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> ) );

   static AraComConversationManager& getInstance( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_param )
   {
      return GetDelegatee().getInstanceMock( f_param );
   }

   MOCK_METHOD( ara::core::Result<ara::diag::Conversation::ConversationRef>, GetConversation, ( const ara::diag::MetaInfo& metaInfo ) );
   MOCK_METHOD( ara::core::Vector<ara::diag::Conversation::ConversationRef>, GetAllConversations, ( ) );
   MOCK_METHOD( ara::core::Vector<ara::diag::Conversation::ConversationRef>, GetCurrentActiveConversations, ( ) );
};

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif //  FAKE_ARACOMCONVERSATIONMANAGER
