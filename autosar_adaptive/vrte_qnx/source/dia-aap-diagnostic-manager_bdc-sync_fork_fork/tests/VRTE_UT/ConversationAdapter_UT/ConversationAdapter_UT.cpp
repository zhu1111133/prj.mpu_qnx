//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "dia/vrteplugin/rbdiag/udsservices/ConversationAdapter.h"
#include <dia_ConversationSessionListener.h>
#include <dia_Session.h>
#include <dia_SecurityLevel.h>
#include <dia_security.h>
#include <dia_Message.h>

using ::testing::Return;
using ::testing::_;
using ::testing::SetArgReferee;
using ::testing::DoAll;

using namespace dia::engine;
using namespace dia::security;
using namespace ara::diag::internal;

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

//! \class   ConversationAdapter_UT
//! \brief   base class for unittest related to ConversationAdapter
class ConversationAdapter_UT
   : ConversationAdapter
{
public:
   ConversationAdapter_UT( std::string f_instanceId )
      : ConversationAdapter( f_instanceId )
   {
   };

   ~ConversationAdapter_UT()
   {
   };
};


//! Test vOnConversationStatusUpdate for ActivityStatus Active
TEST( ConversationAdapter, vOnConversationStatusUpdateActive )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };
   Conversation                         conversation { "1" };

   diaConvAdapt_sp->vOnConversationStatusUpdate( conversation, true, true );
   ara::core::Future<ActivityStatusType> l_future { diaConvAdapt_sp->getActivityStatus() };
   auto                                  l_output = l_future.get();

   ASSERT_EQ( l_output.ActivityStatus, ActivityStatusEnumType::kActive );
}


//! Test vOnConversationStatusUpdate - no update of ActivityStatus Active when reported for different conversation than adapter registered one
TEST( ConversationAdapter, vOnConversationStatusUpdateActive_DifferentConversation )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };
   Conversation                         conversation { "2" };

   diaConvAdapt_sp->vOnConversationStatusUpdate( conversation, true, true );
   ara::core::Future<ActivityStatusType> l_future { diaConvAdapt_sp->getActivityStatus() };
   auto                                  l_output = l_future.get();

   ASSERT_EQ( l_output.ActivityStatus, ActivityStatusEnumType::kInactive );
}

//! Test vOnConversationStatusUpdate for ActivityStatus Inactive
TEST( ConversationAdapter, vOnConversationStatusUpdateInactive )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };
   Conversation                         conversation { "1" };

   diaConvAdapt_sp->vOnConversationStatusUpdate( conversation, false, true );

   ara::core::Future<ActivityStatusType> future { diaConvAdapt_sp->getActivityStatus() };
   auto                                  output = future.get();

   ASSERT_EQ( output.ActivityStatus, ActivityStatusEnumType::kInactive );

   ara::core::Future<DiagnosticSecurityLevelType> secLevelFuture { diaConvAdapt_sp->getDiagnosticSecurityLevel() };
   auto                                           secLevelOutput = secLevelFuture.get();

   ASSERT_EQ( secLevelOutput.DiagnosticSecurityLevel, 0x00U );

   ara::core::Future<DiagnosticSessionType> sessionFuture { diaConvAdapt_sp->getDiagnosticSession() };
   auto                                     sessionOutput = sessionFuture.get();

   ASSERT_EQ( sessionOutput.DiagnosticSession, 0x01U );
}

//! Test vOnConversationSessionUpdate for Session change when reported for active Conversation
TEST( ConversationAdapter, vOnConversationSessionUpdate_activeConversation )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };
   Conversation                         conversation { "1" };
   Session*                             newSession_p { new Session( 0x02U ) };

   diaConvAdapt_sp->vOnConversationStatusUpdate( conversation, true, false );
   diaConvAdapt_sp->vOnConversationSessionUpdate( conversation, newSession_p, nullptr );

   ara::core::Future<DiagnosticSessionType> future { diaConvAdapt_sp->getDiagnosticSession() };
   auto                                     output = future.get();
   DiagnosticSessionType                    diagSessionType {};
   uint8_t                                  sessionId { diaConvAdapt_sp->getActiveSessionId() };

   diagSessionType.DiagnosticSession = sessionId;

   EXPECT_EQ( output.DiagnosticSession, diagSessionType.DiagnosticSession );
   EXPECT_EQ( output.DiagnosticSession, 0x02U );

   delete newSession_p;
}

//! Test vOnConversationSessionUpdate for no Session change when reported for inactive Conversation
TEST( ConversationAdapter, vOnConversationSessionUpdate_inactiveConversation )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };
   std::shared_ptr<Conversation>        conversation_sp { std::make_shared<Conversation>( "1" ) };
   Session*                             newSession_p { new Session( 0x03U ) };

   diaConvAdapt_sp->vOnConversationSessionUpdate( *conversation_sp, newSession_p, nullptr );

   ara::core::Future<DiagnosticSessionType> future { diaConvAdapt_sp->getDiagnosticSession() };
   auto                                     output = future.get();
   DiagnosticSessionType                    diagSessionType {};
   uint8_t                                  sessionId { diaConvAdapt_sp->getActiveSessionId() };

   diagSessionType.DiagnosticSession = sessionId;

   EXPECT_EQ( output.DiagnosticSession, diagSessionType.DiagnosticSession );
   EXPECT_EQ( output.DiagnosticSession, 0x01U );

   delete newSession_p;
}

//! Test vOnConversationSessionUpdate no change for different conversation than adapter's registered one
TEST( ConversationAdapter, vOnConversationSessionUpdate_DifferentConversation )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };
   std::shared_ptr<Conversation>        conversation_sp { std::make_shared<Conversation>( "2" ) };
   Session*                             newSession_p { new Session( 0x03U ) };

   diaConvAdapt_sp->vOnConversationSessionUpdate( *conversation_sp, newSession_p, nullptr );

   ara::core::Future<DiagnosticSessionType> future { diaConvAdapt_sp->getDiagnosticSession() };
   auto                                     output = future.get();
   DiagnosticSessionType                    diagSessionType {};
   uint8_t                                  sessionId { diaConvAdapt_sp->getActiveSessionId() };

   diagSessionType.DiagnosticSession = sessionId;

   EXPECT_EQ( output.DiagnosticSession, diagSessionType.DiagnosticSession );
   EXPECT_EQ( output.DiagnosticSession, 0x01U );

   delete newSession_p;
}

//! Test vOnConversationSecurityLevelUpdate cannot get testerAddress from message
TEST( ConversationAdapter, vOnConversationSecurityLevelUpdate_no_testerAddress )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };
   std::shared_ptr<Conversation>        conversation_sp { std::make_shared<Conversation>( "1" ) };
   std::shared_ptr<SecurityLevel>       securityLevel_sp { std::make_shared<SecurityLevel>( 0x02U ) };

   diaConvAdapt_sp->vOnConversationStatusUpdate( *conversation_sp, true, false );

   ukernel::MessageMock messageMock;
   auto                 message_sp = std::make_shared<ukernel::Message>();

   EXPECT_CALL( *securityLevel_sp, getMessage() ).WillOnce( Return( message_sp ) );

   EXPECT_CALL( messageMock, getPropertyUInt64( "TesterAddress", _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );

   diaConvAdapt_sp->vOnConversationSecurityLevelUpdate( *conversation_sp, securityLevel_sp, SecurityLevelStatus::UNKNOWN );

   ara::core::Future<DiagnosticSecurityLevelType> future { diaConvAdapt_sp->getDiagnosticSecurityLevel() };
   auto                                           output = future.get();

   DiagnosticSecurityLevelType diagSecLevel {};

   diagSecLevel.DiagnosticSecurityLevel = 0x00U;

   EXPECT_EQ( output.DiagnosticSecurityLevel, diagSecLevel.DiagnosticSecurityLevel );
}

//! Test vOnConversationSecurityLevelUpdate for Security Level change for active Conversation
TEST( ConversationAdapter, vOnConversationSecurityLevelUpdate_activeConversation )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };
   std::shared_ptr<Conversation>        conversation_sp { std::make_shared<Conversation>( "1" ) };
   std::shared_ptr<SecurityLevel>       securityLevel_sp { std::make_shared<SecurityLevel>( 0x02U ) };

   uint64_t const testerAddress { 0x123U };

   EXPECT_CALL( *conversation_sp, getTesterAddress() ).Times( 2 ).WillRepeatedly( Return( testerAddress ) );

   diaConvAdapt_sp->vOnConversationStatusUpdate( *conversation_sp, true, false );

   ukernel::MessageMock messageMock;
   auto                 message_sp = std::make_shared<ukernel::Message>();

   EXPECT_CALL( *securityLevel_sp, getMessage() ).WillOnce( Return( message_sp ) );

   EXPECT_CALL( messageMock, getPropertyUInt64( "TesterAddress", _ ) ).Times( 1 ).WillOnce( DoAll( SetArgReferee<1>( testerAddress ), Return( dia::DIA_SUCCESS ) ) );

   diaConvAdapt_sp->vOnConversationSecurityLevelUpdate( *conversation_sp, securityLevel_sp, SecurityLevelStatus::UNKNOWN );

   ara::core::Future<DiagnosticSecurityLevelType> future { diaConvAdapt_sp->getDiagnosticSecurityLevel() };
   auto                                           output = future.get();

   DiagnosticSecurityLevelType diagSecLevel {};

   diagSecLevel.DiagnosticSecurityLevel = 0x02U;

   EXPECT_EQ( output.DiagnosticSecurityLevel, diagSecLevel.DiagnosticSecurityLevel );
}

//! Test vOnConversationSecurityLevelUpdate for no Security Level change for an inactive Conversation
TEST( ConversationAdapter, vOnConversationSecurityLevelUpdate_inactiveConversation )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };
   std::shared_ptr<Conversation>        conversation_sp { std::make_shared<Conversation>( "1" ) };
   std::shared_ptr<SecurityLevel>       securityLevel_sp { std::make_shared<SecurityLevel>( 0x02U ) };

   uint64_t const testerAddress { 0x123U };

   EXPECT_CALL( *conversation_sp, getTesterAddress() ).Times( 1 ).WillOnce( Return( testerAddress ) );

   ukernel::MessageMock messageMock;
   auto                 message_sp = std::make_shared<ukernel::Message>();

   EXPECT_CALL( *securityLevel_sp, getMessage() ).WillOnce( Return( message_sp ) );

   EXPECT_CALL( messageMock, getPropertyUInt64( "TesterAddress", _ ) ).Times( 1 ).WillOnce( DoAll( SetArgReferee<1>( testerAddress ), Return( dia::DIA_SUCCESS ) ) );

   diaConvAdapt_sp->vOnConversationSecurityLevelUpdate( *conversation_sp, securityLevel_sp, SecurityLevelStatus::UNKNOWN );

   ara::core::Future<DiagnosticSecurityLevelType> future { diaConvAdapt_sp->getDiagnosticSecurityLevel() };
   auto                                           output = future.get();

   EXPECT_EQ( output.DiagnosticSecurityLevel, 0x00U );
}

//! Test vOnConversationSecurityLevelUpdate no change if conversation is not the one that triggered the security level update
TEST( ConversationAdapter, vOnConversationSecurityLevelUpdate_not_TriggeringConversation )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };
   std::shared_ptr<Conversation>        conversation_sp { std::make_shared<Conversation>( "1" ) };
   std::shared_ptr<SecurityLevel>       securityLevel_sp { std::make_shared<SecurityLevel>( 0x02U ) };

   EXPECT_CALL( *conversation_sp, getTesterAddress() ).Times( 2 ).WillRepeatedly( Return( 0x757U ) );

   diaConvAdapt_sp->vOnConversationStatusUpdate( *conversation_sp, true, false );

   uint64_t const testerAddress { 0x123U };

   ukernel::MessageMock messageMock;
   auto                 message_sp = std::make_shared<ukernel::Message>();

   EXPECT_CALL( *securityLevel_sp, getMessage() ).WillOnce( Return( message_sp ) );

   EXPECT_CALL( messageMock, getPropertyUInt64( "TesterAddress", _ ) ).Times( 1 ).WillOnce( DoAll( SetArgReferee<1>( testerAddress ), Return( dia::DIA_SUCCESS ) ) );

   diaConvAdapt_sp->vOnConversationSecurityLevelUpdate( *conversation_sp, securityLevel_sp, SecurityLevelStatus::UNKNOWN );

   ara::core::Future<DiagnosticSecurityLevelType> future { diaConvAdapt_sp->getDiagnosticSecurityLevel() };
   auto                                           output = future.get();

   DiagnosticSecurityLevelType diagSecLevel {};

   diagSecLevel.DiagnosticSecurityLevel = 0x00U;

   EXPECT_EQ( output.DiagnosticSecurityLevel, diagSecLevel.DiagnosticSecurityLevel );
}

//! Test vOnConversationSecurityLevelUpdate Active for Security Level noChange for different conversation than adapter registered one
TEST( ConversationAdapter, vOnConversationSecurityLevelUpdate_DifferentConversation )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };
   Conversation                         conversation { "2" };
   std::shared_ptr<SecurityLevel>       securityLevel_sp { std::make_shared<SecurityLevel>( 0x02U ) };

   diaConvAdapt_sp->vOnConversationSecurityLevelUpdate( conversation, securityLevel_sp, SecurityLevelStatus::UNKNOWN );

   ara::core::Future<DiagnosticSecurityLevelType> l_future { diaConvAdapt_sp->getDiagnosticSecurityLevel() };
   auto                                           l_output = l_future.get();

   DiagnosticSecurityLevelType l_DiagSecLevel {};

   l_DiagSecLevel.DiagnosticSecurityLevel = 0x00U;

   EXPECT_EQ( l_output.DiagnosticSecurityLevel, l_DiagSecLevel.DiagnosticSecurityLevel );
}

TEST( ConversationAdapter, vOnConversationSecurityLevelUpdateInActive )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };
   std::shared_ptr<Conversation>        conversation_sp { std::make_shared<Conversation>( "1" ) };
   std::shared_ptr<SecurityLevel>       securityLevel_sp { std::make_shared<SecurityLevel>( 0x02U ) };

   ASSERT_NE( nullptr, securityLevel_sp );
   securityLevel_sp->setActive( false );
   EXPECT_FALSE( securityLevel_sp->isActive() );

   uint64_t const testerAddress { 0x123U };

   EXPECT_CALL( *conversation_sp, getTesterAddress() ).Times( 2 ).WillRepeatedly( Return( testerAddress ) );

   diaConvAdapt_sp->vOnConversationStatusUpdate( *conversation_sp, true, false );

   ukernel::MessageMock messageMock;
   auto                 message_sp = std::make_shared<ukernel::Message>();

   EXPECT_CALL( *securityLevel_sp, getMessage() ).WillOnce( Return( message_sp ) );

   EXPECT_CALL( messageMock, getPropertyUInt64( "TesterAddress", _ ) ).Times( 1 ).WillOnce( DoAll( SetArgReferee<1>( testerAddress ), Return( dia::DIA_SUCCESS ) ) );

   diaConvAdapt_sp->vOnConversationSecurityLevelUpdate( *conversation_sp, securityLevel_sp, SecurityLevelStatus::UNKNOWN );

   ara::core::Future<DiagnosticSecurityLevelType> future { diaConvAdapt_sp->getDiagnosticSecurityLevel() };
   auto                                           output = future.get();

   DiagnosticSecurityLevelType diagSecLevel {};

   diagSecLevel.DiagnosticSecurityLevel = 0x00U; // locked

   EXPECT_EQ( output.DiagnosticSecurityLevel, diagSecLevel.DiagnosticSecurityLevel );
}

//! Test initializeAndRegisterHandlers for initialization of the Handlers. Expected DIA_SUCCESS
TEST( ConversationAdapter, initializeAndRegisterHandlers )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };

   ASSERT_EQ( diaConvAdapt_sp->initializeAndRegisterHandlers(), DIA_SUCCESS );
}

//! Test sendActivityStatusNotification no Error code is returned so not possible to check successful call
TEST( ConversationAdapter, sendActivityStatusNotification )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };

   diaConvAdapt_sp->sendActivityStatusNotification();
}

//! Test sendDiagSessionNotification no Error code is returned so not possible to check successful call
TEST( ConversationAdapter, sendDiagSessionNotification )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };

   diaConvAdapt_sp->sendDiagSessionNotification();
}

//! Test sendDiagSecLvelNotification no Error code is returned so not possible to check successful call
TEST( ConversationAdapter, sendDiagSecLvelNotification )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };

   diaConvAdapt_sp->sendDiagSecLvelNotification();
}


//! test destructor
TEST( ConversationAdapter, getActiveSessionId )
{
   std::shared_ptr<ConversationAdapter> diaConvAdapt_sp { std::make_shared<ConversationAdapter>( "1" ) };

   Conversation conversation { "1" };

   diaConvAdapt_sp->vOnConversationStatusUpdate( conversation, true, false );

   Session* newSession_p { new Session( 0x01U ) };

   diaConvAdapt_sp->vOnConversationSessionUpdate( conversation, newSession_p, nullptr );
   EXPECT_EQ( diaConvAdapt_sp->getActiveSessionId(), newSession_p->getID() );

   delete newSession_p;
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
