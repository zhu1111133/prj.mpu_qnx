//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_ARACOMCONVERSATIONMANAGER_H_INCLUDED
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_ARACOMCONVERSATIONMANAGER_H_INCLUDED

#include <atomic>
#include <ara/core/map.h>
#include <ara/core/result.h>
#include <ara/core/vector.h>
#include <ara/diag/conversation.h>
#include <ara/diag/internal/ConversationImpl.h>
#include <ara/diag/internal/diagnosticconversation_proxy.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

//! Class implements the ara::com conversation proxy and handles the static methods from the ara::diag::Conversation interface.
class AraComConversationManager
{
public:
   //! Get AraComConversationManager singleton instance.
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static AraComConversationManager& getInstance( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> flatBufferPtr );

   //! Implementation method for ara::diag::Conversation::GetConversation(const ara::diag::MetaInfo& f_metaInfo).
   ara::core::Result<ara::diag::Conversation::ConversationRef> GetConversation( const ara::diag::MetaInfo& f_metaInfo );

   //! Implementation method for ara::diag::Conversation::GetAllConversations().
   ara::core::Vector<ara::diag::Conversation::ConversationRef> GetAllConversations();

   //! Implementation method for ara::diag::Conversation::GetCurrentActiveConversations().
   ara::core::Vector<ara::diag::Conversation::ConversationRef> GetCurrentActiveConversations();

private:
   //! ctor
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   AraComConversationManager( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> flatBufferPtr );

   //! dtor
   virtual ~AraComConversationManager() noexcept = default;

   AraComConversationManager( const AraComConversationManager& ) = delete;             // non construction-copyable

   AraComConversationManager& operator=( const AraComConversationManager& ) = delete;  // non copyable

   AraComConversationManager( AraComConversationManager&& ) = delete;

   AraComConversationManager& operator=( AraComConversationManager&& ) = delete;

   //! Method to create all possible conversations
   void createConversationImpls( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr );

   //! Whether StartFindService was already called.
   std::atomic_flag m_proxiesAlreadyCreated = ATOMIC_FLAG_INIT;

   //! Collection of all available conversations
   ara::core::Vector<std::unique_ptr<ara::diag::Conversation::Impl>> m_conversationImpls {};
};

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_ARACOMCONVERSATIONMANAGER_H_INCLUDED
