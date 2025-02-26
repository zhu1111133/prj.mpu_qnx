/*!
 * \file    dia_DiagConversationAdapter.cpp
 *
 * \class   dia_DiagConversationAdapter
 *
 * \brief   This is the Adapter for the Diagnostic Conversation Service Interface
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

#include "dia_DiagConversationAdapter.h"
#include <ara/core/promise.h>

namespace dia {

std::shared_ptr<dia_DiagConversationAdapter> dia_DiagConversationAdapter::mpInstance = 0;

std::shared_ptr<dia_DiagConversationAdapter> dia_DiagConversationAdapter::getInstance()
{
   if( !mpInstance )
   {
      mpInstance = std::make_shared<dia_DiagConversationAdapter>();
   }

   return mpInstance;
}

void dia_DiagConversationAdapter::deleteInstance()
{
   if( mpInstance && mpInstance->mObjDiagConversation )
   {
      mpInstance->mObjDiagConversation->StopOfferService();
      mpInstance->mObjDiagConversation.reset( nullptr );
   }
   mpInstance.reset();
   mpInstance = nullptr;
}

tDiaResult dia_DiagConversationAdapter::setup()
{
   return DIA_SUCCESS;
}

tDiaResult dia_DiagConversationAdapter::tearDown()
{
   return DIA_SUCCESS;
}

std::shared_ptr<dia_DiagConversationAdapter> dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter()
{
   return dia_DiagConversationAdapter::getInstance();
}

dia_DiagConversationAdapter::dia_DiagConversationAdapter()
   : ukernel::Object(),
     ukernel::Listener(),
     engine::IConversationListenerImpl(),
     mActivityStatus( ara::diag::internal::ActivityStatusEnumType::kInactive ),
     mSecuritylevel( 0x00 ),
     mSessionId( 0x01 )
{
}

void dia_DiagConversationAdapter::vOnConversationStatusUpdate( const engine::Conversation&, bool newStatus, bool oldStatus )
{
   DIA_TR_INF( "newStatus::%d oldStatus::%d", newStatus, oldStatus );

   if( newStatus )
   {
      mActivityStatus = ara::diag::internal::ActivityStatusEnumType::kActive;
   }
   else
   {
      mActivityStatus = ara::diag::internal::ActivityStatusEnumType::kInactive;
   }
   sendActivityStatusNotification();      // Send the notification to the subscribers
}

void dia_DiagConversationAdapter::vOnConversationSessionUpdate( const engine::ConversationSessionListener&, const engine::Session* pNewSession, const engine::Session* )
{
   mSessionId = pNewSession->getID();
   sendDiagSessionNotification();
}

void dia_DiagConversationAdapter::vOnConversationSecurityLevelUpdate( const engine::Conversation&, std::shared_ptr<const security::SecurityLevel> pSecurityLevel, security::SecurityLevelStatus )
{
   DIA_TR_SCOPE();

   if( pSecurityLevel->isActive() )
   {
      mSecuritylevel = pSecurityLevel->getSecurityLevelValue();
   }
   else
   {
      mSecuritylevel = 0;
   }
   sendDiagSecLvelNotification();
}

ara::core::Future<ara::diag::internal::ActivityStatusType> dia_DiagConversationAdapter::getActivityStatus( void )
{
   DIA_TR_SCOPE();
   ara::core::Promise<ara::diag::internal::ActivityStatusType> lActivityStatusPromise;
   ara::diag::internal::ActivityStatusType                     l_ActivityStatus {};

   l_ActivityStatus.ActivityStatus = mActivityStatus;
   DIA_TR_INF( "l_ActivityStatus.ActivityStatus = %u", l_ActivityStatus.ActivityStatus );

   lActivityStatusPromise.set_value( l_ActivityStatus );

   return lActivityStatusPromise.get_future();
}

ara::core::Future<ara::diag::internal::DiagnosticSecurityLevelType> dia_DiagConversationAdapter::getDiagnosticSecurityLevel()
{
   DIA_TR_SCOPE();
   ara::core::Promise<ara::diag::internal::DiagnosticSecurityLevelType> lDiagSecLevelPromise;
   ara::diag::internal::DiagnosticSecurityLevelType                     l_DiagSecLevel {};

   l_DiagSecLevel.DiagnosticSecurityLevel = mSecuritylevel;

   lDiagSecLevelPromise.set_value( l_DiagSecLevel );

   return lDiagSecLevelPromise.get_future();
}

ara::core::Future<ara::diag::internal::DiagnosticSessionType> dia_DiagConversationAdapter::getDiagnosticSession()
{
   DIA_TR_SCOPE();
   ara::core::Promise<ara::diag::internal::DiagnosticSessionType> lDiagSessionTypePromise;
   ara::diag::internal::DiagnosticSessionType                     l_DiagSessionType {};

   l_DiagSessionType.DiagnosticSession = mSessionId;

   lDiagSessionTypePromise.set_value( l_DiagSessionType );

   return lDiagSessionTypePromise.get_future();
}

tDiaResult dia_DiagConversationAdapter::initializeAndRegisterHandlers( ara::com::InstanceIdentifier instanceId )
{
   mObjDiagConversation = std::make_unique<ara::diag::internal::skeleton::DiagnosticConversationSkeleton>( instanceId );

   ara::diag::internal::ActivityStatusType activityStatusType {};

   activityStatusType.ActivityStatus = mActivityStatus;
   ara::diag::internal::DiagnosticSessionType diagSessionType {};

   diagSessionType.DiagnosticSession = mSessionId;
   ara::diag::internal::DiagnosticSecurityLevelType diagSecLevelType {};

   diagSecLevelType.DiagnosticSecurityLevel = mSecuritylevel;

   mObjDiagConversation->ActivityStatus.RegisterGetHandler( std::function<ara::core::Future<ara::diag::internal::ActivityStatusType>( )> { std::bind( &dia_DiagConversationAdapter::getActivityStatus, this ) } );
   mObjDiagConversation->DiagnosticSecurityLevel.RegisterGetHandler( std::function<ara::core::Future<ara::diag::internal::DiagnosticSecurityLevelType>( )> { std::bind( &dia_DiagConversationAdapter::getDiagnosticSecurityLevel, this ) } );
   mObjDiagConversation->DiagnosticSession.RegisterGetHandler( std::function<ara::core::Future<ara::diag::internal::DiagnosticSessionType>( )> { std::bind( &dia_DiagConversationAdapter::getDiagnosticSession, this ) } );

   mObjDiagConversation->ConversationIdentifier.Update( { "", 0, 0 } );
   mObjDiagConversation->ActivityStatus.Update( activityStatusType );
   mObjDiagConversation->DiagnosticSession.Update( diagSessionType );
   mObjDiagConversation->DiagnosticSecurityLevel.Update( diagSecLevelType );

   mObjDiagConversation->OfferService();

   return DIA_SUCCESS;
}

void dia_DiagConversationAdapter::sendActivityStatusNotification()
{
   // No error code is returned by Update(). Hence, it can't be checked if the API call was successful or not!
   ara::diag::internal::ActivityStatusType l_ActivityStatus;

   l_ActivityStatus.ActivityStatus = mActivityStatus;
   mObjDiagConversation->ActivityStatus.Update( l_ActivityStatus );
}

void dia_DiagConversationAdapter::sendDiagSessionNotification()
{
   ara::diag::internal::DiagnosticSessionType lDiagSession;

   lDiagSession.DiagnosticSession = mSessionId;
   mObjDiagConversation->DiagnosticSession.Update( lDiagSession );
}

void dia_DiagConversationAdapter::sendDiagSecLvelNotification()
{
   ara::diag::internal::DiagnosticSecurityLevelType lDiagSecLvl;

   lDiagSecLvl.DiagnosticSecurityLevel = mSecuritylevel;
   mObjDiagConversation->DiagnosticSecurityLevel.Update( lDiagSecLvl );
}

uint8_t dia_DiagConversationAdapter::getActiveSessionId()
{
   return mSessionId;
}

} // namespace dia
