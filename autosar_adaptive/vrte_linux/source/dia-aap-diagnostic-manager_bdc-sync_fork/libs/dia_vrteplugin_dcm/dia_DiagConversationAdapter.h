/*!
 * \file    dia_DiagConversationAdapter.h
 *
 * \class   dia_DiagConversationAdapter
 *
 * \brief  This is the Adapter for the Diagnostic Conversation Service Interface
 *
 * \ingroup  dia_vrteplugin_dcm
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef LIB_DIA_VRTEPLUGIN_DCM_DIA_DIAGCONVERSATIONADAPTER_H_
#define LIB_DIA_VRTEPLUGIN_DCM_DIA_DIAGCONVERSATIONADAPTER_H_

#include <dia_core.h>
#include <dia_IConversationListener.h>
#include <ara/diag/internal/diagnosticconversation_skeleton.h>
#include <dia_SecurityLevel.h>
#include <dia_Session.h>
#include <ara/core/future.h>
#include <ara/core/string_view.h>

namespace dia {

//! Adapter class to intercept conversation updates from core and to implement the ara::com conversation skeleton.
class dia_DiagConversationAdapter
   : public engine::IConversationListenerImpl
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_WITH_SETUP_AND_TEARDOWN_NEW( dia_DiagConversationAdapter );
public:
   //! ctor
   dia_DiagConversationAdapter();

   //! dtor
   ~dia_DiagConversationAdapter() override
   {
   }

   //! Call-back method registered as asynchronous ara::com get handler for the field ActivityStatus
   ara::core::Future<ara::diag::internal::ActivityStatusType> getActivityStatus( void );

   //! Call-back method registered as asynchronous ara::com get handler for the field DiagnosticSecurityLevel
   ara::core::Future<ara::diag::internal::DiagnosticSecurityLevelType> getDiagnosticSecurityLevel( void );

   //! Call-back method registered as asynchronous ara::com get handler for the field DiagnosticSession
   ara::core::Future<ara::diag::internal::DiagnosticSessionType> getDiagnosticSession( void );

   //! Method to register the above mentioned call back methods with ara::com
   tDiaResult initializeAndRegisterHandlers( ara::com::InstanceIdentifier );

   //! Function to access the singleton object of dia_DiagConversationAdapter class
   static std::shared_ptr<dia_DiagConversationAdapter> getInstanceOfDiagConversationAdapter( void );

   //! Method to send an ActivityStatus update to ara::com subsribers
   void sendActivityStatusNotification();

   //! Method to send a DiagnosticSecurityLevel update to the ara::com subsribers
   void sendDiagSecLvelNotification();

   //! Method to send a DiagnosticSession update to the ara::com subsribers
   void sendDiagSessionNotification();

   //! Method to retrieve the current active session id
   uint8_t getActiveSessionId();

   //! Listener method from core, called when there is an ActivityStatus update
   void vOnConversationStatusUpdate( const engine::Conversation& conversation, bool newStatus, bool oldStatus ) override;

   //! Listener method from core, called when there is a DiagnosticSecurityLevel update
   void vOnConversationSecurityLevelUpdate( const engine::Conversation& conversation, std::shared_ptr<const security::SecurityLevel> pSecurityLevel, security::SecurityLevelStatus oldStatus ) override;

   //! Listener method from core, called when there is a DiagnosticSession update
   void vOnConversationSessionUpdate( const engine::ConversationSessionListener& conversation, const engine::Session* pNewSession, const engine::Session* pOldSession ) override;

private:
   //! Instantiation of Diagnostic Conversation Service Interface
   //! limited only to single conversation
   std::unique_ptr<ara::diag::internal::skeleton::DiagnosticConversationSkeleton> mObjDiagConversation;
   //! Service Instance
   std::string mInstanceId;
   //! Represents the status of an active conversation.
   ara::diag::internal::ActivityStatusEnumType mActivityStatus;
   //! Represents the current active diagnostic security level of an active conversation.
   uint8_t mSecuritylevel;
   //! Stores the current session id (0: default, 1: programming, 2:extended)
   uint8_t mSessionId;
};

} /* namespace dia */

#endif // include protection
