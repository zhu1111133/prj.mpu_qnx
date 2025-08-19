//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ConversationAdapter.h"
#include <ara/core/promise.h>
#include "dia_ConversationSessionListener.h"
#include <dia_InterfaceManager.h>
#include <dia_Message.h>

using namespace ara::diag::internal;

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

constexpr uint8_t SECURITY_LEVEL_LOCKED { 0x00U };
constexpr uint8_t DEFAULT_SESSION_ID { 0x01U };

ConversationAdapter::ConversationAdapter( std::string const& f_instanceId )
   : ukernel::Object{},
     ukernel::Listener{},
     engine::IConversationListenerImpl{},
     skeleton::DiagnosticConversationSkeleton( ara::core::InstanceSpecifier( "rb_dm/rb_dm_RootSwComponent/dia_vrteplugin_dcm/pDiagnosticConversation__" + ara::core::String( f_instanceId ) ) ),
     ObjectWithUID{ f_instanceId },
     mActivityStatus{ ActivityStatusEnumType::kInactive },
     mSecuritylevel{ SECURITY_LEVEL_LOCKED },
     mSessionId{ DEFAULT_SESSION_ID }
{
   initializeAndRegisterHandlers();
   DIA_DBG_TR_INF( "setInterfaceListener()" );
   ukernel::setInterfaceListener<engine::IConversationListener>( this );
}

ConversationAdapter::~ConversationAdapter()
{
   ukernel::unsetInterfaceListener<engine::IConversationListener>( this );
   StopOfferService();
}

void ConversationAdapter::vOnConversationStatusUpdate( const engine::Conversation& f_conversation, bool f_newStatus, bool f_oldStatus )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "newStatus::%d oldStatus::%d", f_newStatus, f_oldStatus );

   if( f_conversation.ObjectWithUID::getUID() != ObjectWithUID::getUID() )
   {
      DIA_TR_DBG( "crtConv=%d rcvConv=%d - ignored", ObjectWithUID::getUID(), f_conversation.ObjectWithUID::getUID() );

      return;
   }

   if( f_newStatus )
   {
      mActivityStatus = ActivityStatusEnumType::kActive;
      ConversationIdentifier.Update( { "UDS", f_conversation.getDiagnosticServerAddress(), f_conversation.getTesterAddress() } );
   }
   else
   {
      mActivityStatus = ActivityStatusEnumType::kInactive;
      mSecuritylevel  = SECURITY_LEVEL_LOCKED;
      mSessionId      = DEFAULT_SESSION_ID;
   }

   sendActivityStatusNotification();      // Send the notification to the subscribers
}

void ConversationAdapter::vOnConversationSessionUpdate( const engine::Conversation& f_conversation, const engine::Session* f_pNewSession, const engine::Session* )
{
   DIA_TR_SCOPE();

   if( f_conversation.ObjectWithUID::getUID() != ObjectWithUID::getUID() )
   {
      DIA_TR_DBG( "crtConv=%d rcvConv=%d activityStatus=%u - ignored", ObjectWithUID::getUID(), f_conversation.ObjectWithUID::getUID(), mActivityStatus );

      return;
   }

   if( ActivityStatusEnumType::kActive == mActivityStatus )
   {
      mSessionId = f_pNewSession->getID();
   }

   sendDiagSessionNotification();
}

void ConversationAdapter::vOnConversationSecurityLevelUpdate( const engine::Conversation& f_conversation, std::shared_ptr<const security::SecurityLevel> f_pSecurityLevel, security::SecurityLevelStatus )
{
   DIA_TR_SCOPE();

   if( f_conversation.ObjectWithUID::getUID() != ObjectWithUID::getUID() )
   {
      DIA_TR_DBG( "crtConv=%d rcvConv=%d activityStatus=%u - ignored", ObjectWithUID::getUID(), f_conversation.ObjectWithUID::getUID(), mActivityStatus );

      return;
   }

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto     message_sp = f_pSecurityLevel->getMessage();
   uint64_t testerAddress { 0U };

   if( ( nullptr == message_sp ) || ( DIA_SUCCESS != message_sp->getPropertyUInt64( static_cast<std::string>( "TesterAddress" ), testerAddress ) ) )
   {
      DIA_TR_DBG( "Cannot get TesterAddress from Message" );

      return;
   }

   if( testerAddress != f_conversation.getTesterAddress() )
   {
      DIA_TR_DBG( "Conversation with id:%d did not trigger change", f_conversation.ObjectWithUID::getUID() );

      return;
   }

   if( ActivityStatusEnumType::kActive == mActivityStatus )
   {
      DIA_TR_DBG( "Updating SecurityLevel for crtConv=%d", ObjectWithUID::getUID() );

      if( f_pSecurityLevel->isActive() )
      {
         mSecuritylevel = f_pSecurityLevel->getSecurityLevelValue();
      }
      else
      {
         mSecuritylevel = SECURITY_LEVEL_LOCKED;
      }
   }
   sendDiagSecLvelNotification();
}

ara::core::Future<ActivityStatusType> ConversationAdapter::getActivityStatus( void )
{
   DIA_TR_SCOPE();
   ara::core::Promise<ActivityStatusType> lActivityStatusPromise {};
   ActivityStatusType                     l_ActivityStatus {};

   l_ActivityStatus.ActivityStatus = mActivityStatus;
   DIA_TR_INF( "l_ActivityStatus.ActivityStatus = %u", l_ActivityStatus.ActivityStatus );

   lActivityStatusPromise.set_value( l_ActivityStatus );

   return lActivityStatusPromise.get_future();
}

ara::core::Future<DiagnosticSecurityLevelType> ConversationAdapter::getDiagnosticSecurityLevel()
{
   DIA_TR_SCOPE();
   ara::core::Promise<DiagnosticSecurityLevelType> lDiagSecLevelPromise {};
   DiagnosticSecurityLevelType                     l_DiagSecLevel {};

   l_DiagSecLevel.DiagnosticSecurityLevel = mSecuritylevel;

   lDiagSecLevelPromise.set_value( l_DiagSecLevel );

   return lDiagSecLevelPromise.get_future();
}

ara::core::Future<DiagnosticSessionType> ConversationAdapter::getDiagnosticSession()
{
   DIA_TR_SCOPE();
   ara::core::Promise<DiagnosticSessionType> lDiagSessionTypePromise {};
   DiagnosticSessionType                     l_DiagSessionType {};

   l_DiagSessionType.DiagnosticSession = mSessionId;

   lDiagSessionTypePromise.set_value( l_DiagSessionType );

   return lDiagSessionTypePromise.get_future();
}

tDiaResult ConversationAdapter::initializeAndRegisterHandlers()
{
   DIA_TR_SCOPE();

   ActivityStatusType activityStatusType {};

   activityStatusType.ActivityStatus = mActivityStatus;
   DiagnosticSessionType diagSessionType {};

   diagSessionType.DiagnosticSession = mSessionId;
   DiagnosticSecurityLevelType diagSecLevelType {};

   diagSecLevelType.DiagnosticSecurityLevel = mSecuritylevel;

   ActivityStatus.RegisterGetHandler( std::function<ara::core::Future<ActivityStatusType>( )> { std::bind( &ConversationAdapter::getActivityStatus, this ) } );
   DiagnosticSecurityLevel.RegisterGetHandler( std::function<ara::core::Future<DiagnosticSecurityLevelType>( )> { std::bind( &ConversationAdapter::getDiagnosticSecurityLevel, this ) } );
   DiagnosticSession.RegisterGetHandler( std::function<ara::core::Future<DiagnosticSessionType>( )> { std::bind( &ConversationAdapter::getDiagnosticSession, this ) } );

   ConversationIdentifier.Update( { "", 0U, 0U } );
   ActivityStatus.Update( activityStatusType );
   DiagnosticSession.Update( diagSessionType );
   DiagnosticSecurityLevel.Update( diagSecLevelType );

   OfferService();

   return DIA_SUCCESS;
}

void ConversationAdapter::sendActivityStatusNotification()
{
   DIA_TR_SCOPE();

   // No error code is returned by Update(). Hence, it can't be checked if the API call was successful or not!
   ActivityStatusType l_ActivityStatus;

   l_ActivityStatus.ActivityStatus = mActivityStatus;
   ActivityStatus.Update( l_ActivityStatus );
}

void ConversationAdapter::sendDiagSessionNotification()
{
   DIA_TR_SCOPE();

   DiagnosticSessionType lDiagSession;

   lDiagSession.DiagnosticSession = mSessionId;
   DiagnosticSession.Update( lDiagSession );
}

void ConversationAdapter::sendDiagSecLvelNotification()
{
   DIA_TR_SCOPE();

   DiagnosticSecurityLevelType lDiagSecLvl;

   lDiagSecLvl.DiagnosticSecurityLevel = mSecuritylevel;
   DiagnosticSecurityLevel.Update( lDiagSecLvl );
}

uint8_t ConversationAdapter::getActiveSessionId()
{
   DIA_TR_SCOPE();

   return mSessionId;
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
