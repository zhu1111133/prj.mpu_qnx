/*
 * AraComConversationManager.h
 *
 *  Created on: 10.11.2020
 *      Author: SOG1WA3
 */

#ifndef LIBS_RB_DIAG_SRC_RBA_DIA_ARA_COM_ARACOMCONVERSATIONMANAGER_H_
#define LIBS_RB_DIAG_SRC_RBA_DIA_ARA_COM_ARACOMCONVERSATIONMANAGER_H_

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

   //! Implementation method for ara::diag::Conversation::GetConversation().
   // TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
   ara::core::Result<ara::diag::Conversation::ConversationRef> GetConversation( const ara::diag::MetaInfo& metaInfo );

   //! Implementation method for ara::diag::Conversation::GetAllConversations().
   ara::core::Vector<ara::diag::Conversation::ConversationRef> GetAllConversations();

   //! Implementation method for ara::diag::Conversation::GetCurrentActiveConversations().
   ara::core::Vector<ara::diag::Conversation::ConversationRef> GetCurrentActiveConversations();

private:
   //! ctor
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   AraComConversationManager( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> flatBufferPtr );

   //! dtor
   virtual ~AraComConversationManager()
   {
   }

   AraComConversationManager( const AraComConversationManager& ) = delete;             // non construction-copyable

   AraComConversationManager& operator=( const AraComConversationManager& ) = delete;  // non copyable

   AraComConversationManager( AraComConversationManager&& ) = delete;

   AraComConversationManager& operator=( AraComConversationManager&& ) = delete;

   //! Method for ara::com conversation find service handling.
   bool findService();

   //! Method to create proxies for each ara::com conversation handle.
   void registerServiceProxy( const ara::core::Vector<ara::diag::internal::proxy::DiagnosticConversationProxy::HandleType>& serviceHandles );

   //! Whether StartFindService was already called.
   std::atomic_flag m_isFindServiceStarted = ATOMIC_FLAG_INIT;

   //! Collection of all available conversations accessible via their instance identifier
   ara::core::Map<ara::com::InstanceIdentifier, ara::diag::Conversation::Impl> conversationImpls {};
};

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
