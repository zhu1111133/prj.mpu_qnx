/*!
 * \file    dia_DiagConversationAdapter_UT.cpp
 *
 * \class   dia_DiagConversationAdapter
 *
 * \brief   This is the Unit Test made for Adapter for the Diagnostic Conversation Service Interface
 *
 * \ingroup  tests\VRTE_UT
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "dia_DiagConversationAdapter.h"
#include "dia_Conversation.h"
#include "dia_Session.h"
#include "dia_SecurityLevel.h"
#include "dia_security.h"
#include <iostream>
#include <ctime>
#include <string>

using ::testing::Return;
using ::testing::_;

using namespace dia::engine;
using namespace dia::security;


namespace dia {

/*!
 * \class   dia_DiagConversationAdapter_UT
 *
 * \brief   base class for unittest related to dia_DiagConversationAdapter
 *
 * \ingroup dia_vrteplugin_dcm
 *
 */
class dia_DiagConversationAdapter_UT
   : dia_DiagConversationAdapter
{
public:
   dia_DiagConversationAdapter_UT( void )
   {
   };

   ~dia_DiagConversationAdapter_UT()
   {
   };

   static std::shared_ptr<dia_DiagConversationAdapter_UT> getInstanceOfdia_DiagConversationAdapter_UT( void )
   {
      if( mpInstance == nullptr )
      {
         mpInstance = std::make_shared<dia_DiagConversationAdapter_UT>();
      }

      return mpInstance;
   }

   //! method for invoking method setup of dia_DiagConversationAdapter
   tDiaResult callSetUp( void )
   {
      return dia_DiagConversationAdapter::setup();
   }

   //! method for invoking method tearDown of dia_DiagConversationAdapter
   tDiaResult callTearDown( void )
   {
      return dia_DiagConversationAdapter::tearDown();
   }

   static void deleteInstanceOfdia_DiagConversationAdapter_UT( void )
   {
      if( mpInstance != nullptr )
      {
         mpInstance = nullptr;
      }
   }

protected:
   static std::shared_ptr<dia_DiagConversationAdapter_UT> mpInstance;
};

//! Definition of static instance
std::shared_ptr<dia_DiagConversationAdapter_UT> dia_DiagConversationAdapter_UT::mpInstance = nullptr;

//! Test vOnConversationStatusUpdate for ActivityStatus Active
TEST( dia_DiagConversationAdapter, vOnConversationStatusUpdateActive )
{
   std::shared_ptr<dia_DiagConversationAdapter> diaConvAdapt = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();
   Conversation                                 conversation { "Test" };

   diaConvAdapt->vOnConversationStatusUpdate( conversation, true, true );
   ara::core::Future<ara::diag::internal::ActivityStatusType> l_future = diaConvAdapt->getActivityStatus();
   auto                                                       l_output = l_future.get();

   ASSERT_EQ( l_output.ActivityStatus, ara::diag::internal::ActivityStatusEnumType::kActive );
}

//! Test vOnConversationStatusUpdate for ActivityStatus Inactive
TEST( dia_DiagConversationAdapter, vOnConversationStatusUpdateInactive )
{
   std::shared_ptr<dia_DiagConversationAdapter> diaConvAdapt = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();
   Conversation                                 conversation { "Test" };

   diaConvAdapt->vOnConversationStatusUpdate( conversation, false, true );

   ara::core::Future<ara::diag::internal::ActivityStatusType> l_future = diaConvAdapt->getActivityStatus();
   auto                                                       l_output = l_future.get();

   ASSERT_EQ( l_output.ActivityStatus, ara::diag::internal::ActivityStatusEnumType::kInactive );
}

//! Test vOnConversationSessionUpdate for Session change
TEST( dia_DiagConversationAdapter, vOnConversationSessionUpdate )
{
   std::shared_ptr<dia_DiagConversationAdapter> diaConvAdapt = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();
   ConversationSessionListener                  conversionSessionListener { "Test" };
   Session*                                     newSession = new Session( 0x01 );

   diaConvAdapt->vOnConversationSessionUpdate( conversionSessionListener, newSession, nullptr );

   ara::core::Future<ara::diag::internal::DiagnosticSessionType> l_future = diaConvAdapt->getDiagnosticSession();
   auto                                                          l_output = l_future.get();
   ara::diag::internal::DiagnosticSessionType                    l_DiagSessionType {};
   uint8_t                                                       sessionId = diaConvAdapt->getActiveSessionId();

   l_DiagSessionType.DiagnosticSession = sessionId;

   EXPECT_EQ( l_output.DiagnosticSession, l_DiagSessionType.DiagnosticSession );

   delete newSession;
}

//! Test vOnConversationSecurityLevelUpdate for Security Level change
TEST( dia_DiagConversationAdapter, vOnConversationSecurityLevelUpdate )
{
   std::shared_ptr<dia_DiagConversationAdapter> diaConvAdapt = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();
   Conversation                                 conversation { "Test" };
   std::shared_ptr<SecurityLevel>               pSecurityLevel = std::make_shared<SecurityLevel>( 0x02 );

   diaConvAdapt->vOnConversationSecurityLevelUpdate( conversation, pSecurityLevel, SecurityLevelStatus::UNKNOWN );

   ara::core::Future<ara::diag::internal::DiagnosticSecurityLevelType> l_future = diaConvAdapt->getDiagnosticSecurityLevel();
   auto                                                                l_output = l_future.get();

   ara::diag::internal::DiagnosticSecurityLevelType l_DiagSecLevel {};

   l_DiagSecLevel.DiagnosticSecurityLevel = 0x02;

   EXPECT_EQ( l_output.DiagnosticSecurityLevel, l_DiagSecLevel.DiagnosticSecurityLevel );
}

TEST( dia_DiagConversationAdapter, vOnConversationSecurityLevelUpdateInActive )
{
   std::shared_ptr<dia_DiagConversationAdapter> diaConvAdapt = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();
   Conversation                                 conversation { "Test" };
   std::shared_ptr<SecurityLevel>               pSecurityLevel = std::make_shared<SecurityLevel>( 0x02 );

   ASSERT_NE( nullptr, pSecurityLevel );
   pSecurityLevel->setActive( false );
   EXPECT_FALSE( pSecurityLevel->isActive() );

   diaConvAdapt->vOnConversationSecurityLevelUpdate( conversation, pSecurityLevel, SecurityLevelStatus::UNKNOWN );

   ara::core::Future<ara::diag::internal::DiagnosticSecurityLevelType> l_future = diaConvAdapt->getDiagnosticSecurityLevel();
   auto                                                                l_output = l_future.get();

   ara::diag::internal::DiagnosticSecurityLevelType l_DiagSecLevel {};

   l_DiagSecLevel.DiagnosticSecurityLevel = 0; // locked

   EXPECT_EQ( l_output.DiagnosticSecurityLevel, l_DiagSecLevel.DiagnosticSecurityLevel );
}

//! Test initializeAndRegisterHandlers for initialization of the Handlers. Expected DIA_SUCCESS
TEST( dia_DiagConversationAdapter, initializeAndRegisterHandlers )
{
   std::shared_ptr<dia_DiagConversationAdapter> diaConvAdapt = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();

   ASSERT_EQ( diaConvAdapt->initializeAndRegisterHandlers( ara::com::InstanceIdentifier( "1000" ) ), DIA_SUCCESS );
}

//! Test sendActivityStatusNotification no Error code is returned so not possible to check successful call
TEST( dia_DiagConversationAdapter, sendActivityStatusNotification )
{
   std::shared_ptr<dia_DiagConversationAdapter> diaConvAdapt = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();

   diaConvAdapt->sendActivityStatusNotification();
}

//! Test sendDiagSessionNotification no Error code is returned so not possible to check successful call
TEST( dia_DiagConversationAdapter, sendDiagSessionNotification )
{
   std::shared_ptr<dia_DiagConversationAdapter> diaConvAdapt = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();

   diaConvAdapt->sendDiagSessionNotification();
}

//! Test sendDiagSecLvelNotification no Error code is returned so not possible to check successful call
TEST( dia_DiagConversationAdapter, sendDiagSecLvelNotification )
{
   std::shared_ptr<dia_DiagConversationAdapter> diaConvAdapt = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();

   diaConvAdapt->sendDiagSecLvelNotification();
}

//! test setup . Always DIA_SUCCESS returned
TEST( dia_DiagConversationAdapter, setup )
{
   std::shared_ptr<dia_DiagConversationAdapter_UT> diaConvAdapt = dia_DiagConversationAdapter_UT::getInstanceOfdia_DiagConversationAdapter_UT();

   EXPECT_EQ( diaConvAdapt->callSetUp(), DIA_SUCCESS );
}

//! test TearDown . Always DIA_SUCCESS returned
TEST( dia_DiagConversationAdapter, TearDown )
{
   std::shared_ptr<dia_DiagConversationAdapter_UT> diaConvAdapt = dia_DiagConversationAdapter_UT::getInstanceOfdia_DiagConversationAdapter_UT();

   EXPECT_EQ( diaConvAdapt->callTearDown(), DIA_SUCCESS );
}

//! test destructor
TEST( dia_DiagConversationAdapter, destructor )
{
   std::shared_ptr<dia_DiagConversationAdapter> diaConvAdapt = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();

   dia_DiagConversationAdapter::deleteInstance();
}

//! test destructor
TEST( dia_DiagConversationAdapter, getActiveSessionId )
{
   std::shared_ptr<dia_DiagConversationAdapter> diaConvAdapt = dia_DiagConversationAdapter::getInstanceOfDiagConversationAdapter();
   ConversationSessionListener                  conversionSessionListener { "Test" };
   Session*                                     newSession = new Session( 0x01 );

   diaConvAdapt->vOnConversationSessionUpdate( conversionSessionListener, newSession, nullptr );
   EXPECT_EQ( diaConvAdapt->getActiveSessionId(), newSession->getID() );

   delete newSession;
}

}
