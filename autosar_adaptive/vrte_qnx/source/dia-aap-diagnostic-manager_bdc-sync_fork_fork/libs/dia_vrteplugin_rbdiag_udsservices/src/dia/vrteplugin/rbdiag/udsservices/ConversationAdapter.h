//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_CONVERSATIONADAPTER_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_CONVERSATIONADAPTER_H_INCLUDED

#include <dia_core.h>
#include <dia_IConversationListener.h>
#include <ara/diag/internal/diagnosticconversation_skeleton.h>
#include <dia_SecurityLevel.h>
#include <dia_Conversation.h>
#include <dia_Session.h>
#include <ara/core/future.h>
#include <ara/core/string_view.h>
#include <dia_ObjectWithUID.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

//! Adapter class to intercept conversation updates from core and to implement the ara::com conversation skeleton.
class ConversationAdapter
   : public engine::IConversationListenerImpl,
     public ara::diag::internal::skeleton::DiagnosticConversationSkeleton,
     public ukernel::ObjectWithUID
{
public:
   ConversationAdapter( std::string const& f_instanceId );

   //! dtor
   ~ConversationAdapter() override;

public:
   //! Call-back method registered as asynchronous ara::com get handler for the field ActivityStatus
   ara::core::Future<ara::diag::internal::ActivityStatusType> getActivityStatus( void );

   //! Call-back method registered as asynchronous ara::com get handler for the field DiagnosticSecurityLevel
   ara::core::Future<ara::diag::internal::DiagnosticSecurityLevelType> getDiagnosticSecurityLevel( void );

   //! Call-back method registered as asynchronous ara::com get handler for the field DiagnosticSession
   ara::core::Future<ara::diag::internal::DiagnosticSessionType> getDiagnosticSession( void );

   //! Method to register the above mentioned call back methods with ara::com
   tDiaResult initializeAndRegisterHandlers();

   //! Method to send an ActivityStatus update to ara::com subsribers
   void sendActivityStatusNotification();

   //! Method to send a DiagnosticSecurityLevel update to the ara::com subsribers
   void sendDiagSecLvelNotification();

   //! Method to send a DiagnosticSession update to the ara::com subsribers
   void sendDiagSessionNotification();

   //! Method to retrieve the current active session id
   uint8_t getActiveSessionId();

   //! Listener method from core, called when there is an ActivityStatus update
   void vOnConversationStatusUpdate( const engine::Conversation& f_conversation, bool f_newStatus, bool f_oldStatus ) override;

   //! Listener method from core, called when there is a DiagnosticSecurityLevel update
   void vOnConversationSecurityLevelUpdate( const engine::Conversation& f_conversation, std::shared_ptr<const security::SecurityLevel> f_pSecurityLevel, security::SecurityLevelStatus f_oldStatus ) override;

   //! Listener method from core, called when there is a DiagnosticSession update
   void vOnConversationSessionUpdate( const engine::Conversation& f_conversation, const engine::Session* f_pNewSession, const engine::Session* f_pOldSession ) override;

private:
   //! Represents the status of an active conversation.
   ara::diag::internal::ActivityStatusEnumType mActivityStatus;
   //! Represents the current active diagnostic security level of an active conversation.
   uint8_t mSecuritylevel;
   //! Stores the current session id (0x01: default, 0x02: programming, 0x03:extended)
   uint8_t mSessionId;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_CONVERSATIONADAPTER_H_INCLUDED
