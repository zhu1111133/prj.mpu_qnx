/*!
 * \file
 *
 * \brief      Contains unit tests for class dia::engine::IConversationListenerImpl
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <gtest/gtest.h>
#include <dia_IConversationListener.h>
#include <dia_Conversation.h>
#include <dia_ConversationSessionListener.h>
#include <dia_Session.h>

namespace dia {

namespace engine {

class UTIConversationListener
   : public ::testing::Test
{
public:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

class MyTestConversationListener
   : public IConversationListenerImpl
{
public:
   //! c'tor
   MyTestConversationListener()
   {
   }

   //! d'tor
   ~MyTestConversationListener() override
   {
   }
};


// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTIConversationListener, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   MyTestConversationListener myConvListener;
   Conversation               myTestConversation( "TestConversation" );
   Session                    mySession;

   //security::SecurityLevelConfiguration* l_TestObjConfig = new security::SecurityLevelConfiguration;
   //std::shared_ptr<security::SecurityLevel> l_TestObjSecurityLevel = std::make_shared<security::MyTestSecurityLevel>( "Dummy", *l_TestObjConfig );

   myConvListener.vOnConversationStatusUpdate( myTestConversation, false, false );
   myConvListener.vOnConversationSecurityLevelUpdate( myTestConversation, nullptr, security::SecurityLevelStatus::UNKNOWN );
   myConvListener.IConversationListenerImpl::vOnConversationSecurityLevelUpdate( myTestConversation, nullptr, security::SecurityLevelStatus::UNKNOWN ); // empty base impl
   myConvListener.vOnConversationSessionUpdate( myTestConversation, &mySession, &mySession );
   myConvListener.vOnConversationS3TimerElapsed( myTestConversation );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
