/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2015-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include "gtest/gtest.h"

#include <dia_core.h>
#include <dia_MessageHandler.h>
#include <dia_Message.h>
#include <dia_utilities.h>

using namespace ::testing;

#define DIA_UT_INVALID_MESSAGE_HANDLER_ID   ( (uint32_t) 0xFFFFFFFFu )

namespace dia {

namespace ukernel {

class MyTestMessageHandler
   : public MessageHandler
{
public:
   //! class constructor
   MyTestMessageHandler()
      : mID( mSerial++ ),
        mDID( 0U )
   {
   }

   //! class constructor
   MyTestMessageHandler( uint16_t did )
      : mID( mSerial++ ),
        mDID( did )
   {
   }

   //! class constructor with next hanndler passed
   MyTestMessageHandler( uint16_t did, std::shared_ptr<MessageHandler> nextHandler )
      : MessageHandler( nextHandler ),
        mID( mSerial++ ),
        mDID( did )
   {
   }

   //! class destructor
   ~MyTestMessageHandler() override = default;

   uint32_t getID() const
   {
      return mID;
   }

   static void setSerial( uint32_t serial )
   {
      mSerial = serial;
   }

   /*
    * method to be implemented by concrete handlers for processing incoming messages.
    * Return value of DIA_SUCCESS indicates that the message was handled within the chain of handlers
    */
   tDiaResult handleMessage( std::shared_ptr<Message> msg ) override
   {
      if( nullptr == msg )
      {
         return DIA_E_INVALID_POINTER;
      }
      std::shared_ptr<const std::vector<uint8_t>> pMsgBuffer = msg->getData();

      DIA_TR_INF( "mDID = 0x%04x, did = 0x%04x, mSerial = %d, mID = %d, mUsedHandlerID = 0x%04x",
                  mDID, ukernel::utils::U8_2_U16( pMsgBuffer->at( 1 ), pMsgBuffer->at( 2 ) ), mSerial, mID, mUsedHandlerID
                  );

      if( mDID == 0u )
      {
         // this handler acts as default handler
         mUsedHandlerID = mID;

         return DIA_SUCCESS;
      }

      if( mDID == ukernel::utils::U8_2_U16( pMsgBuffer->at( 1 ), pMsgBuffer->at( 2 ) ) )
      {
         // this handler acts as specific handler for the given DID
         mUsedHandlerID = mID;

         return DIA_SUCCESS;
      }

      return MessageHandler::handleMessage( msg );
   }

public:
   static uint32_t mUsedHandlerID;

protected:
   static uint32_t mSerial;
   uint32_t        mID;
   uint16_t        mDID;
};

uint32_t MyTestMessageHandler::mUsedHandlerID = { DIA_UT_INVALID_MESSAGE_HANDLER_ID };
uint32_t MyTestMessageHandler::mSerial { 0u };

//-----------------------------------------------------------------------------

class UTMessageHandler
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<MessageHandler> m_TestObjMulti { nullptr };
};

//-----------------------------------------------------------------------------

void UTMessageHandler::SetUp()
{
   MyTestMessageHandler::mUsedHandlerID = DIA_UT_INVALID_MESSAGE_HANDLER_ID;

   MyTestMessageHandler::setSerial( 0u );
   m_TestObjMulti = std::make_shared<MessageHandler>();
   EXPECT_NE( nullptr, m_TestObjMulti );
}

//-----------------------------------------------------------------------------

void UTMessageHandler::TearDown()
{
}

// ----------------------------------------------------------------------------
/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTMessageHandler, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   MessageHandler testHandler;

   EXPECT_EQ( nullptr, testHandler.getHandler() );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, handleMessage_noNextHandler )
{
   std::vector<uint8_t> rxBuffer = { 0x22u, 0x01u, 0x23u };

   auto pMsgBuffer = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer ) );

   ASSERT_NE( nullptr, pMsgBuffer );

   MessageHandler testHandler;

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, testHandler.handleMessage( pMsgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, handleMessage_noNextHandler_butHandledByHandlerItself )
{
   std::vector<uint8_t> rxBuffer = { 0x22u, 0x01u, 0x23u };

   auto pMsgBuffer = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer ) );

   ASSERT_NE( nullptr, pMsgBuffer );

   MyTestMessageHandler::setSerial( 25u );
   MyTestMessageHandler testHandler; // handler has serial 25

   EXPECT_EQ( DIA_SUCCESS, testHandler.handleMessage( pMsgBuffer ) );
   EXPECT_EQ( 25U, MyTestMessageHandler::mUsedHandlerID );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, handleMessage_handlerChainWithDefaultHandler )
{
   std::vector<uint8_t> rxBuffer1 = { 0x22u, 0x01u, 0x23u };
   std::vector<uint8_t> rxBuffer2 = { 0x22u, 0x45u, 0x67u };
   std::vector<uint8_t> rxBuffer3 = { 0x22u, 0x89u, 0x01u };

   auto msg1 = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer1 ) );
   auto msg2 = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer2 ) );
   auto msg3 = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer3 ) );

   ASSERT_NE( nullptr, msg1 );
   ASSERT_NE( nullptr, msg2 );
   ASSERT_NE( nullptr, msg3 );

   // create handler chain

   auto testHandlerDefault = std::make_shared<MyTestMessageHandler>();
   auto testHandler0123    = std::make_shared<MyTestMessageHandler>( 0x0123u, testHandlerDefault );
   auto testHandler4567    = std::make_shared<MyTestMessageHandler>( 0x4567u, testHandler0123 );
   auto pFirstHandler      = testHandler4567;

   EXPECT_EQ( DIA_SUCCESS, pFirstHandler->handleMessage( msg1 ) );
   EXPECT_EQ( testHandler0123->getID(), MyTestMessageHandler::mUsedHandlerID );

   MyTestMessageHandler::mUsedHandlerID = DIA_UT_INVALID_MESSAGE_HANDLER_ID;
   EXPECT_EQ( DIA_SUCCESS, pFirstHandler->handleMessage( msg2 ) );
   EXPECT_EQ( testHandler4567->getID(), MyTestMessageHandler::mUsedHandlerID );

   MyTestMessageHandler::mUsedHandlerID = DIA_UT_INVALID_MESSAGE_HANDLER_ID;
   EXPECT_EQ( DIA_SUCCESS, pFirstHandler->handleMessage( msg3 ) );
   EXPECT_EQ( testHandlerDefault->getID(), MyTestMessageHandler::mUsedHandlerID );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, handleMessage_handlerChainWithoutDefaultHandler )
{
   std::vector<uint8_t> rxBuffer1 = { 0x22u, 0x01u, 0x23u };
   std::vector<uint8_t> rxBuffer2 = { 0x22u, 0x45u, 0x67u };
   std::vector<uint8_t> rxBuffer3 = { 0x22u, 0x89u, 0x01u };

   auto msg1 = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer1 ) );
   auto msg2 = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer2 ) );
   auto msg3 = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer3 ) );

   ASSERT_NE( nullptr, msg1 );
   ASSERT_NE( nullptr, msg2 );
   ASSERT_NE( nullptr, msg3 );

   // create handler chain
   auto testHandler0123 = std::make_shared<MyTestMessageHandler>( 0x0123u );
   auto testHandler4567 = std::make_shared<MyTestMessageHandler>( 0x4567u, testHandler0123 );
   auto pFirstHandler   = ( testHandler4567 );

   EXPECT_EQ( DIA_SUCCESS, pFirstHandler->handleMessage( msg1 ) );
   EXPECT_EQ( testHandler0123->getID(), MyTestMessageHandler::mUsedHandlerID );

   MyTestMessageHandler::mUsedHandlerID = DIA_UT_INVALID_MESSAGE_HANDLER_ID;
   EXPECT_EQ( DIA_SUCCESS, pFirstHandler->handleMessage( msg2 ) );
   EXPECT_EQ( testHandler4567->getID(), MyTestMessageHandler::mUsedHandlerID );

   MyTestMessageHandler::mUsedHandlerID = DIA_UT_INVALID_MESSAGE_HANDLER_ID;
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, pFirstHandler->handleMessage( msg3 ) );
   EXPECT_EQ( DIA_UT_INVALID_MESSAGE_HANDLER_ID, MyTestMessageHandler::mUsedHandlerID );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, addHandlerBack_SetNextHandler )
{
   // create handler chain : m_TestObjMulti->null
   std::shared_ptr<MessageHandler> pFirst = std::make_shared<MessageHandler>();

   EXPECT_EQ( nullptr, m_TestObjMulti->getHandler() );

   m_TestObjMulti->addHandlerBack( pFirst );

   EXPECT_EQ( pFirst, m_TestObjMulti->getHandler() );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, addHandlerBack_SetLastNextHandler )
{
   // create handler chain : m_TestObjMulti->pFirst->pSecond->null
   std::shared_ptr<MessageHandler> pThird  = std::make_shared<MessageHandler>();
   std::shared_ptr<MessageHandler> pSecond = std::make_shared<MessageHandler>();
   std::shared_ptr<MessageHandler> pFirst  = std::make_shared<MessageHandler>( pSecond );

   m_TestObjMulti->setNextHandler( pFirst );

   m_TestObjMulti->addHandlerBack( pThird );

   EXPECT_EQ( pSecond->getHandler(), pThird );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, addHandlerBack_ArgumentIsNull )
{
   // create handler chain : m_TestObjMulti->pFirst->null
   std::shared_ptr<MessageHandler> pSecond = std::make_shared<MessageHandler>();
   std::shared_ptr<MessageHandler> pFirst  = std::make_shared<MessageHandler>();

   m_TestObjMulti->setNextHandler( pFirst );
   m_TestObjMulti->addHandlerBack( pSecond );
   EXPECT_EQ( pFirst->getHandler(), pSecond );

   m_TestObjMulti->addHandlerBack( nullptr );

   EXPECT_EQ( pFirst->getHandler(), pSecond );
}

/// Description:
///    Call cancelMessage and forwardCancellation on this Plugin
///
/// Expected result:
///    Test functions ( cancelMessage ) return DIA_E_NOT_AVAILABLE
///    Test functions ( forwardCancellation ) return DIA_E_NOT_AVAILABLE if m_spNextHandler is nullptr
///    Test functions ( forwardCancellation ) call cancelMessage() if m_spNextHandler is not nullptr
TEST_F( UTMessageHandler, cancelMessage )
{
   // create handler chain : m_TestObjMulti->null
   std::shared_ptr<MessageHandler> pFirst = std::make_shared<MessageHandler>();

   EXPECT_EQ( nullptr, m_TestObjMulti->getHandler() );

   m_TestObjMulti->addHandlerBack( pFirst );

   EXPECT_EQ( pFirst, m_TestObjMulti->getHandler() );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_TestObjMulti->cancelMessage() );
}

} // namespace ukernel

} // namespace dia
