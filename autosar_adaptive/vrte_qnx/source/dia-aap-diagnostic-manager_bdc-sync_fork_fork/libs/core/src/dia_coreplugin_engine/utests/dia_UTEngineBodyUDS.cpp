/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <limits.h>
#include "gtest/gtest.h"

#define private   public
#include <dia_MockConversation.h>
#include <dia_MockConversationManager.h>
#include <dia_ConversationManager.h>
#undef private

#include <dia_MockEngineConfiguration.h>
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineUds.h>
#include <dia_MockMessageBuffer.h>
#include <dia_Engine.h>

#define protected   public
#define private     public
#include <dia_Session.h>
#include <dia_MockEngine.h>
#include <dia_EngineBodyUDS.h>
#include <dia_MockEngineServer.h>
#undef protected
#undef private

using namespace testing;

namespace dia {

namespace engine {

class dia_UTEngineBodyUDS
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   engine::EngineBodyUDS* m_engineBodyUds_p;
};

//-----------------------------------------------------------------------------

void dia_UTEngineBodyUDS::SetUp( void )
{
   m_engineBodyUds_p = engine::EngineBodyUDS::getInstance();

   ASSERT_NE( nullptr, m_engineBodyUds_p );
}

//-----------------------------------------------------------------------------

void dia_UTEngineBodyUDS::TearDown( void )
{
   m_engineBodyUds_p = nullptr;
   engine::EngineBodyUDS::deleteInstance();
}

//-----------------------------------------------------------------------------

/// Description:
///    add simple test to increase code coverage.
///
/// Expected result:
///    Tests work without problems and deliver correct results.
TEST_F( dia_UTEngineBodyUDS, simpleTests )
{
   std::string                 engineName { "MyTestEngine1" };
   dia_MockEngineConfiguration engineConfig;
   Engine                      engine( engineName, engineConfig );

   EXPECT_EQ( DIA_SUCCESS, m_engineBodyUds_p->setup() );
}

//-----------------------------------------------------------------------------

/// Description:
///    add simple test to increase code coverage.
///
/// Expected result:
///    Call getTesterAddressFromMessage with param set to nullptr
TEST_F( dia_UTEngineBodyUDS, getTesterAddressFromMessage_nullptr )
{
   ASSERT_EQ( 0U, m_engineBodyUds_p->getTesterAddressFromMessage( nullptr ) );
}

TEST_F( dia_UTEngineBodyUDS, vInit_callback )
{
   m_engineBodyUds_p->vInit();

   ASSERT_NE( nullptr, m_engineBodyUds_p );
   ASSERT_NE( nullptr, m_engineBodyUds_p->m_fsm_p );

   ASSERT_NE( nullptr, m_engineBodyUds_p->m_fsm_p->mOnProcessEvent );
   ASSERT_NE( nullptr, m_engineBodyUds_p->m_fsm_p->mOnDeferEvent );
   ASSERT_NE( nullptr, m_engineBodyUds_p->m_fsm_p->mOnTriggerEvent );

   // call callback set to FSM
   m_engineBodyUds_p->m_fsm_p->mOnProcessEvent( "evUnknown", "Active" );
   m_engineBodyUds_p->m_fsm_p->mOnDeferEvent( "evUnknown", "Active" );
   m_engineBodyUds_p->m_fsm_p->mOnTriggerEvent( "evUnknown", "Active" );
}

//-----------------------------------------------------------------------------

/// Description:
///    add simple test to increase code coverage.
///
/// Expected result:
///    Call getTesterAddressFromMessage with param set
TEST_F( dia_UTEngineBodyUDS, getTesterAddressFromMessage )
{
   uint16_t const                    testerAddress { 0x767U };
   std::vector<uint8_t>              byteBuffer { 0x10U, 0x03U };
   std::shared_ptr<ukernel::Message> receivedMsg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( byteBuffer ) ) };

   receivedMsg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   ASSERT_EQ( testerAddress, m_engineBodyUds_p->getTesterAddressFromMessage( receivedMsg_sp.get() ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Verify that getTesterAddressFromMessage() returns 0U when it failed to get TA from message.
///
/// Expected result:
///    Returns 0U.
TEST_F( dia_UTEngineBodyUDS, getTesterAddressFromMessage_noTA_property )
{
   std::vector<uint8_t>              byteBuffer { 0x10U, 0x03U };
   std::shared_ptr<ukernel::Message> receivedMsg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( byteBuffer ) ) };

   EXPECT_EQ( 0U, m_engineBodyUds_p->getTesterAddressFromMessage( receivedMsg_sp.get() ) );
}

//-----------------------------------------------------------------------------

/// Description:
///    add simple test to increase code coverage.
///
/// Expected result:
///    ( void ) Call vFsmStartProcessing with s_engineUds_p set
TEST_F( dia_UTEngineBodyUDS, vFsmStartProcessing_s_engineUds_p )
{
   std::string                 engineName { "MyTestEngine1" };
   dia_MockEngineConfiguration engineConfig;
   Engine                      engine( engineName, engineConfig );

   MockEngineServerConfiguration mockEngineServerConfiguration;

   std::shared_ptr<dia_MockEngineUds> mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", mockEngineServerConfiguration ) };

   m_engineBodyUds_p->s_engineUds_p = mockEngineUds_sp.get();
   ASSERT_NE( nullptr, m_engineBodyUds_p->s_engineUds_p );

   m_engineBodyUds_p->vFsmStartProcessing( nullptr );
}

//-----------------------------------------------------------------------------

/// Description:
///    add test to increase code coverage for various fsm functions in case that s_engineUds_p is a valid pointer.
///    Since all the functions are void functions, return values cannot be checked.
TEST_F( dia_UTEngineBodyUDS, variousvFsmFunctions_s_engineUds_p_getEngineServer_nullptr )
{
   MockEngineServerConfiguration mockEngineServerConfiguration;

   std::shared_ptr<dia_MockEngineUds> mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", mockEngineServerConfiguration ) };

   m_engineBodyUds_p->s_engineUds_p = mockEngineUds_sp.get();
   ASSERT_NE( nullptr, m_engineBodyUds_p->s_engineUds_p );

   m_engineBodyUds_p->vFsmPrepareProcessing( nullptr );
   m_engineBodyUds_p->vFsmCleanupProcessing( nullptr );
   m_engineBodyUds_p->vFsmStartProcessingTimer( nullptr );
   m_engineBodyUds_p->vFsmStopProcessingTimer( nullptr );
   m_engineBodyUds_p->vFsmStartProcessing( nullptr );
   m_engineBodyUds_p->vFsmProcessingTimeout( nullptr );
   m_engineBodyUds_p->vFsmInitRx( nullptr );
   m_engineBodyUds_p->vFsmAdoptRequest( nullptr );

   // same call with an irrelevant event
   auto event_sp = std::make_shared<ukernel::Event>();

   m_engineBodyUds_p->vFsmAdoptRequest( event_sp.get() );

   m_engineBodyUds_p->vFsmInitValidation( nullptr );
   m_engineBodyUds_p->vFsmFinalizeValidation( nullptr );
   m_engineBodyUds_p->vFsmStartValidationTimer( nullptr );
   m_engineBodyUds_p->vFsmStopValidationTimer( nullptr );
   m_engineBodyUds_p->vFsmStartConfirmationTimer( nullptr );
   m_engineBodyUds_p->vFsmStopConfirmationTimer( nullptr );

   m_engineBodyUds_p->vFsmPostProcessingTimeout( nullptr );
   m_engineBodyUds_p->vFsmStartPostProcessing( nullptr );
}

//-----------------------------------------------------------------------------

/// Description:
///    add test to increase code coverage for various fsm functions in case that s_engineUds_p is a valid pointer.
///    Since all the functions are void functions, return values cannot be checked.
TEST_F( dia_UTEngineBodyUDS, variousvFsmFunctions_s_engineUds_p_getEngineServer_not_nullptr_diagMsgPtr_nullptr )
{
   MockEngineServerConfiguration engineServerConfig;
   EngineUds                     engine( "TestName", engineServerConfig );

   MockEngineServerConfiguration mockEngineServerConfiguration;

   std::shared_ptr<dia_MockEngineUds> mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", mockEngineServerConfiguration ) };

   m_engineBodyUds_p->s_engineUds_p = mockEngineUds_sp.get();
   ASSERT_NE( nullptr, m_engineBodyUds_p->s_engineUds_p );

   // set engine such that getEngineServer() does not return nullptr
   m_engineBodyUds_p->EngineBodyUDS::setEngine( &engine );

   EXPECT_NE( nullptr, m_engineBodyUds_p->getEngineServer() );

   m_engineBodyUds_p->vFsmPrepareProcessing( nullptr );
   m_engineBodyUds_p->vFsmCleanupProcessing( nullptr );
   m_engineBodyUds_p->vFsmStartProcessingTimer( nullptr );
   m_engineBodyUds_p->vFsmStopProcessingTimer( nullptr );
   m_engineBodyUds_p->vFsmStartProcessing( nullptr );
   m_engineBodyUds_p->vFsmProcessingTimeout( nullptr );
   m_engineBodyUds_p->vFsmInitRx( nullptr );
   m_engineBodyUds_p->vFsmAdoptRequest( nullptr );
   m_engineBodyUds_p->vFsmFinalizeValidation( nullptr );
   m_engineBodyUds_p->vFsmStartValidationTimer( nullptr );
   m_engineBodyUds_p->vFsmStopValidationTimer( nullptr );
   m_engineBodyUds_p->vFsmStartConfirmationTimer( nullptr );
   m_engineBodyUds_p->vFsmStopConfirmationTimer( nullptr );
   m_engineBodyUds_p->vFsmPostProcessingTimeout( nullptr );
   m_engineBodyUds_p->vFsmStartPostProcessing( nullptr );
}

//-----------------------------------------------------------------------------

/// Description:
///    add test to increase code coverage for various fsm functions in case that s_engineUds_p is a valid pointer.
///    Since all the functions are void functions, return values cannot be checked.
TEST_F( dia_UTEngineBodyUDS, variousvFsmFunctions_s_engineUds_p_getEngineServer_not_nullptr_DiagMsgPtr_not_nullptr )
{
   MockEngineServerConfiguration engineServerConfig;
   EngineUds                     engine( "TestName", engineServerConfig );

   MockEngineServerConfiguration mockEngineServerConfiguration;

   std::shared_ptr<dia_MockEngineUds> mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", mockEngineServerConfiguration ) };

   // set diagMsgBuffer inside engine such that getDiagMsgBuffer() does not return nullptr
   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() );

   uint64_t const testerAddress { 0x123U };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   mockEngineUds_sp->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   m_engineBodyUds_p->s_engineUds_p = mockEngineUds_sp.get();
   ASSERT_NE( nullptr, m_engineBodyUds_p->s_engineUds_p );

   // set engine such that getEngineServer() does not return nullptr
   m_engineBodyUds_p->EngineBodyUDS::setEngine( &engine );

   EXPECT_NE( nullptr, m_engineBodyUds_p->getEngineServer() );

   m_engineBodyUds_p->vFsmInitValidation( nullptr );
   m_engineBodyUds_p->vFsmSendResponse( nullptr );
   m_engineBodyUds_p->vFsmConfirmationReceived( nullptr );
   // \todo for later: The next function call crashes. Why?
   // m_engineBodyUds_p->vFsmConfirmationTimeout( nullptr );
}

//-----------------------------------------------------------------------------

/// Description:
///    add test to increase code coverage of vFsmStartProcessingTimer in case that s_engineUds_p is an invalid pointers and a valid parameter is given.
///    Since it is a void function, a return value cannot be checked.
TEST_F( dia_UTEngineBodyUDS, test_vFsmAdoptRequest_argument_not_nullptr_and_s_engineUds_p_nullptr )
{
   MockEngineServerConfiguration engineServerConfig;
   EngineUds                     engine( "TestName", engineServerConfig );

   MockEngineServerConfiguration mockEngineServerConfiguration;

   m_engineBodyUds_p->s_engineUds_p = nullptr;

   const std::vector<uint8_t> byteBuffer { 0x10U, 0x03U };
   auto                       msgBuffer = new MockMessageBuffer( byteBuffer, nullptr );

   auto event_sp = std::make_shared<EventReqRx>( msgBuffer );

   m_engineBodyUds_p->vFsmAdoptRequest( event_sp.get() );
   // event_sp is deleted when leaving the UT, because the function was left without deleting it
   delete msgBuffer;
   msgBuffer = nullptr;
}

//-----------------------------------------------------------------------------

/// Description:
///    add test to increase code coverage of vFsmPostProcessingTimeout in case that s_engineUds_p and DiagMsgBuffer are a valid pointers.
///    Since it is a void function, a return value cannot be checked.
TEST_F( dia_UTEngineBodyUDS, DISABLED_test_vFsmPostProcessingTimeout_argument_and_s_engineUds_p_not_nullptr )
{
   MockEngineServerConfiguration engineServerConfig;
   EngineUds                     engine( "TestName", engineServerConfig );

   MockEngineServerConfiguration mockEngineServerConfiguration;

   std::shared_ptr<dia_MockEngineUds> mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", mockEngineServerConfiguration ) };

   const std::vector<uint8_t> byteBuffer { 0x10U, 0x03U, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9 };
   auto                       msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( byteBuffer ) );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   mockEngineUds_sp->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   // set engine such that getEngineServer() does not return nullptr
   m_engineBodyUds_p->EngineBodyUDS::setEngine( &engine );

   EXPECT_NE( nullptr, m_engineBodyUds_p->getEngineServer() );

   m_engineBodyUds_p->s_engineUds_p = mockEngineUds_sp.get();
   ASSERT_NE( nullptr, m_engineBodyUds_p->s_engineUds_p );

   // \todo for later: This call crashes
   m_engineBodyUds_p->vFsmPostProcessingTimeout( nullptr );
}

//-----------------------------------------------------------------------------

/// Description:
///    add test to increase code coverage for various fsm functions in case that s_engineUds_p is a valid pointer.
///    Since all the functions are void functions, return values cannot be checked.
TEST_F( dia_UTEngineBodyUDS, variousvFsmFunctions_s_engineUds_p_getEngineServer_not_nullptr_SomeValidEventParams_IrrelevantEvent )
{
   MockEngineServerConfiguration mockEngineServerConfiguration;
   EngineUds                     engine( "TestName", mockEngineServerConfiguration );

   std::shared_ptr<dia_MockEngineUds> mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", mockEngineServerConfiguration ) };

   m_engineBodyUds_p->s_engineUds_p = mockEngineUds_sp.get();
   ASSERT_NE( nullptr, m_engineBodyUds_p->s_engineUds_p );

   m_engineBodyUds_p->setEngine( &engine );

   auto event_sp = std::make_shared<ukernel::Event>();

   m_engineBodyUds_p->vFsmAdoptRequest( event_sp.get() );
   m_engineBodyUds_p->vFsmIgnoreRequest( event_sp.get() );
   m_engineBodyUds_p->vFsmDispatchInternalMsg( event_sp.get() );
}

//-----------------------------------------------------------------------------

/// Description:
///    add test to increase code coverage for various fsm functions in case that s_engineUds_p is a valid pointer.
///    Since all the functions are void functions, return values cannot be checked.
TEST_F( dia_UTEngineBodyUDS, variousvFsmFunctions_s_engineUds_p_getEngineServer_not_nullptr_SomeValidEventParams_RelevantEvent )
{
   MockEngineServerConfiguration mockEngineServerConfiguration;
   EngineUds                     engine( "TestName", mockEngineServerConfiguration );

   std::shared_ptr<dia_MockEngineUds> mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", mockEngineServerConfiguration ) };

   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() );

   uint64_t const testerAddress { 0x123U };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   mockEngineUds_sp->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   const std::vector<uint8_t> byteBuffer { 0x10U, 0x03U };
   auto                       msgBuffer = new MockMessageBuffer( byteBuffer, nullptr );

   m_engineBodyUds_p->s_engineUds_p = mockEngineUds_sp.get();
   ASSERT_NE( nullptr, m_engineBodyUds_p->s_engineUds_p );

   m_engineBodyUds_p->setEngine( &engine );

   EventReqRx*     event1_p { new EventReqRx( msgBuffer ) };
   EventReqRx*     event2_p { new EventReqRx( msgBuffer ) };
   ukernel::Event* event3_p { new ukernel::Event( ukernel::event::tenEventId::enEvIdIntMsgRx ) };

   m_engineBodyUds_p->vFsmAdoptRequest( event1_p );
   m_engineBodyUds_p->vFsmIgnoreRequest( event2_p );
   m_engineBodyUds_p->vFsmDispatchInternalMsg( event3_p ); // deletes event3_p
   m_engineBodyUds_p->deleteEvents();                      // deletes event1_p and event2_p
   // note that event1_p and event2_p must not be deleted here, because they are deleted inside deleteEvents();
   // note that event3_p must not be deleted here, because it is deleted inside vFsmDispatchInternalMsg( event3_p)
}

//-----------------------------------------------------------------------------

// This UT tests the function traceValidatorRepository for an empty validator repository.
// A result of this void function cannot be tested
TEST_F( dia_UTEngineBodyUDS, traceValidatorRepository_empty )
{
   m_engineBodyUds_p->traceValidatorRepository();
}

//-----------------------------------------------------------------------------

// Increase coverage. A result of this void function cannot be tested
TEST_F( dia_UTEngineBodyUDS, test_vFsmValidationTimeout_forEmptyValidatorRepository )
{
   m_engineBodyUds_p->vFsmValidationTimeout( nullptr );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
