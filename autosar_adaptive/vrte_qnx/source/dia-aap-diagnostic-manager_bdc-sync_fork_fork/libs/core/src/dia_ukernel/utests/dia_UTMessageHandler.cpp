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
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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
   tDiaResult handleMessage( std::shared_ptr<Message> f_msg_sp ) override
   {
      if( nullptr == f_msg_sp )
      {
         return DIA_E_INVALID_POINTER;
      }
      std::shared_ptr<const std::vector<uint8_t>> msgBuffer_sp { f_msg_sp->getData() };

      DIA_TR_INF( "mDID = 0x%04x, did = 0x%04x, mSerial = %d, mID = %d, mUsedHandlerID = 0x%04x",
                  mDID, ukernel::utils::U8_2_U16( msgBuffer_sp->at( 1U ), msgBuffer_sp->at( 2U ) ), mSerial, mID, mUsedHandlerID
                  );

      if( mDID == 0u )
      {
         // this handler acts as default handler
         mUsedHandlerID = mID;

         return DIA_SUCCESS;
      }

      if( mDID == ukernel::utils::U8_2_U16( msgBuffer_sp->at( 1U ), msgBuffer_sp->at( 2U ) ) )
      {
         // this handler acts as specific handler for the given DID
         mUsedHandlerID = mID;

         return DIA_SUCCESS;
      }

      return MessageHandler::handleMessage( f_msg_sp );
   }

   tDiaResult iterateThroughHandlers( std::shared_ptr<ukernel::Message> f_msg_sp )
   {
      return MessageHandler::iterateThroughHandlers( f_msg_sp );
   }

   tDiaResult iterateHandlersForCancellation( uint16_t const f_msgIdentifier )
   {
      return MessageHandler::iterateHandlersForCancellation( f_msgIdentifier );
   }

public:
   static uint32_t mUsedHandlerID;

protected:
   static uint32_t mSerial;
   uint32_t        mID;
   uint16_t        mDID;
};


class MyTestMessageHandler2
   : public MessageHandler
{
public:
   //! class constructor
   MyTestMessageHandler2()
   {
   }

   //! class destructor
   ~MyTestMessageHandler2() override = default;

   tDiaResult iterateThroughHandlers( std::shared_ptr<ukernel::Message> f_msg_sp )
   {
      return MessageHandler::iterateThroughHandlers( f_msg_sp );
   }

   tDiaResult iterateHandlersForCancellation( uint16_t const f_msgIdentifier )
   {
      return MessageHandler::iterateHandlersForCancellation( f_msgIdentifier );
   }
};


class MyTestMessageHandler3
   : public MessageHandler
{
public:
   //! class constructor
   MyTestMessageHandler3()
   {
   }

   MyTestMessageHandler3( std::shared_ptr<MessageHandler> nextHandler )
      : MessageHandler( nextHandler )
   {
   }

   //! class destructor
   ~MyTestMessageHandler3() override = default;

   tDiaResult iterateThroughHandlers( std::shared_ptr<ukernel::Message> f_msg_sp )
   {
      return MessageHandler::iterateThroughHandlers( f_msg_sp );
   }

   tDiaResult iterateHandlersForCancellation( uint16_t const f_msgIdentifier )
   {
      return MessageHandler::iterateHandlersForCancellation( f_msgIdentifier );
   }

   tDiaResult cancelMessage( uint16_t const /*f_msgIdentifier*/ )
   {
      return DIA_FAILED;
   }
};


uint32_t MyTestMessageHandler::mUsedHandlerID { DIA_UT_INVALID_MESSAGE_HANDLER_ID };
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

   EXPECT_EQ( nullptr, testHandler.getNextHandler() );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, iterateThroughHandlers_noNextHandler )
{
   std::vector<uint8_t> rxBuffer { 0x22U, 0x01U, 0x23U };

   auto msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer ) ) };

   ASSERT_NE( nullptr, msg_sp );

   MyTestMessageHandler2 testHandler;

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, testHandler.iterateThroughHandlers( msg_sp ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, iterateThroughHandlers_noNextHandler_butHandledByHandlerItself )
{
   std::vector<uint8_t> rxBuffer { 0x22U, 0x01U, 0x23U };

   auto msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer ) ) };

   ASSERT_NE( nullptr, msg_sp );

   MyTestMessageHandler::setSerial( 25u );
   MyTestMessageHandler testHandler; // handler has serial 25

   EXPECT_EQ( DIA_SUCCESS, testHandler.iterateThroughHandlers( msg_sp ) );
   EXPECT_EQ( 25U, MyTestMessageHandler::mUsedHandlerID );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, iterateThroughHandlers_handlerChainWithDefaultHandler )
{
   std::vector<uint8_t> rxBuffer1 { 0x22U, 0x01U, 0x23U };
   std::vector<uint8_t> rxBuffer2 { 0x22U, 0x45U, 0x67U };
   std::vector<uint8_t> rxBuffer3 { 0x22U, 0x89U, 0x01U };

   auto msg1_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer1 ) ) };
   auto msg2_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer2 ) ) };
   auto msg3_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer3 ) ) };

   ASSERT_NE( nullptr, msg1_sp );
   ASSERT_NE( nullptr, msg2_sp );
   ASSERT_NE( nullptr, msg3_sp );

   // create handler chain

   auto testHandlerDefault_sp { std::make_shared<MyTestMessageHandler>() };
   auto testHandler0123_sp { std::make_shared<MyTestMessageHandler>( 0x0123U, testHandlerDefault_sp ) };
   auto testHandler4567_sp { std::make_shared<MyTestMessageHandler>( 0x4567U, testHandler0123_sp ) };
   auto firstHandler_sp { testHandler4567_sp };

   EXPECT_EQ( DIA_SUCCESS, firstHandler_sp->iterateThroughHandlers( msg1_sp ) );
   EXPECT_EQ( testHandler0123_sp->getID(), MyTestMessageHandler::mUsedHandlerID );

   MyTestMessageHandler::mUsedHandlerID = DIA_UT_INVALID_MESSAGE_HANDLER_ID;
   EXPECT_EQ( DIA_SUCCESS, firstHandler_sp->iterateThroughHandlers( msg2_sp ) );
   EXPECT_EQ( testHandler4567_sp->getID(), MyTestMessageHandler::mUsedHandlerID );

   MyTestMessageHandler::mUsedHandlerID = DIA_UT_INVALID_MESSAGE_HANDLER_ID;
   EXPECT_EQ( DIA_SUCCESS, firstHandler_sp->iterateThroughHandlers( msg3_sp ) );
   EXPECT_EQ( testHandlerDefault_sp->getID(), MyTestMessageHandler::mUsedHandlerID );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, iterateThroughHandlers_handlerChainWithLoop )
{
   std::vector<uint8_t> rxBuffer1 { 0x22U, 0x01U, 0x23U };
   std::vector<uint8_t> rxBuffer2 { 0x22U, 0x45U, 0x67U };
   std::vector<uint8_t> rxBuffer3 { 0x22U, 0x89U, 0x01U };

   auto msg1_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer1 ) ) };
   auto msg2_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer2 ) ) };
   auto msg3_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer3 ) ) };

   ASSERT_NE( nullptr, msg1_sp );
   ASSERT_NE( nullptr, msg2_sp );
   ASSERT_NE( nullptr, msg3_sp );

   // create handler chain

   auto testHandlerDefault_sp { std::make_shared<MyTestMessageHandler>() };
   auto testHandler0123_sp { std::make_shared<MyTestMessageHandler>( 0x0123U, testHandlerDefault_sp ) };
   auto testHandler4567_sp { std::make_shared<MyTestMessageHandler>( 0x4567U, testHandler0123_sp ) };
   auto firstHandler_sp { testHandler4567_sp };

   // set handler such that there is a loop
   testHandler0123_sp->setNextHandler( testHandler4567_sp );

   EXPECT_EQ( DIA_SUCCESS, firstHandler_sp->iterateThroughHandlers( msg1_sp ) );
   EXPECT_EQ( testHandler0123_sp->getID(), MyTestMessageHandler::mUsedHandlerID );

   MyTestMessageHandler::mUsedHandlerID = DIA_UT_INVALID_MESSAGE_HANDLER_ID;
   EXPECT_EQ( DIA_SUCCESS, firstHandler_sp->iterateThroughHandlers( msg2_sp ) );
   EXPECT_EQ( testHandler4567_sp->getID(), MyTestMessageHandler::mUsedHandlerID );

   MyTestMessageHandler::mUsedHandlerID = DIA_UT_INVALID_MESSAGE_HANDLER_ID;
   // This call would cause an endless loop, if there was no max number of iterations in the service handlers
   EXPECT_EQ( DIA_FAILED, firstHandler_sp->iterateThroughHandlers( msg3_sp ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, iterateThroughHandlers_handlerChainWithoutDefaultHandler )
{
   std::vector<uint8_t> rxBuffer1 { 0x22U, 0x01U, 0x23U };
   std::vector<uint8_t> rxBuffer2 { 0x22U, 0x45U, 0x67U };
   std::vector<uint8_t> rxBuffer3 { 0x22U, 0x89U, 0x01U };

   auto msg1_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer1 ) ) };
   auto msg2_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer2 ) ) };
   auto msg3_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( rxBuffer3 ) ) };

   ASSERT_NE( nullptr, msg1_sp );
   ASSERT_NE( nullptr, msg2_sp );
   ASSERT_NE( nullptr, msg3_sp );

   // create handler chain
   auto testHandler0123_sp { std::make_shared<MyTestMessageHandler>( 0x0123U ) };
   auto testHandler4567_sp { std::make_shared<MyTestMessageHandler>( 0x4567U, testHandler0123_sp ) };
   auto firstHandler_sp { ( testHandler4567_sp ) };

   EXPECT_EQ( DIA_SUCCESS, firstHandler_sp->iterateThroughHandlers( msg1_sp ) );
   EXPECT_EQ( testHandler0123_sp->getID(), MyTestMessageHandler::mUsedHandlerID );

   MyTestMessageHandler::mUsedHandlerID = DIA_UT_INVALID_MESSAGE_HANDLER_ID;
   EXPECT_EQ( DIA_SUCCESS, firstHandler_sp->iterateThroughHandlers( msg2_sp ) );
   EXPECT_EQ( testHandler4567_sp->getID(), MyTestMessageHandler::mUsedHandlerID );

   MyTestMessageHandler::mUsedHandlerID = DIA_UT_INVALID_MESSAGE_HANDLER_ID;
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, firstHandler_sp->iterateThroughHandlers( msg3_sp ) );
   EXPECT_EQ( DIA_UT_INVALID_MESSAGE_HANDLER_ID, MyTestMessageHandler::mUsedHandlerID );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, addHandlerBack_SetNextHandler )
{
   // create handler chain : m_TestObjMulti->null
   std::shared_ptr<MessageHandler> pFirst = std::make_shared<MessageHandler>();

   EXPECT_EQ( nullptr, m_TestObjMulti->getNextHandler() );

   m_TestObjMulti->addHandlerBack( pFirst );

   EXPECT_EQ( pFirst, m_TestObjMulti->getNextHandler() );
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

   EXPECT_EQ( pSecond->getNextHandler(), pThird );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, addHandlerBack_ArgumentIsNull )
{
   // create handler chain : m_TestObjMulti->pFirst->null
   std::shared_ptr<MessageHandler> pSecond = std::make_shared<MessageHandler>();
   std::shared_ptr<MessageHandler> pFirst  = std::make_shared<MessageHandler>();

   m_TestObjMulti->setNextHandler( pFirst );
   m_TestObjMulti->addHandlerBack( pSecond );
   EXPECT_EQ( pFirst->getNextHandler(), pSecond );

   m_TestObjMulti->addHandlerBack( nullptr );

   EXPECT_EQ( pFirst->getNextHandler(), pSecond );
}

/// Description:
///    Call iterateHandlersForCancellation on this Plugin
///
/// Expected result:
///    Test functions ( iterateHandlersForCancellation ) returns DIA_E_NOT_AVAILABLE
TEST_F( UTMessageHandler, iterateHandlersForCancellation )
{
   // create handler chain : m_TestObjMulti->null
   std::shared_ptr<MessageHandler> pFirst = std::make_shared<MessageHandler>();
   MyTestMessageHandler2           testObjMulti;

   EXPECT_EQ( nullptr, testObjMulti.getNextHandler() );

   testObjMulti.addHandlerBack( pFirst );

   EXPECT_EQ( pFirst, testObjMulti.getNextHandler() );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, testObjMulti.iterateHandlersForCancellation( 0x0U ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, iterateHandlersForCancellation_handlerChainWithLoop )
{
   // create handler chain

   auto testHandlerDefault_sp { std::make_shared<MyTestMessageHandler>() };
   auto testHandler0123_sp { std::make_shared<MyTestMessageHandler>( 0x0123U, testHandlerDefault_sp ) };
   auto testHandler4567_sp { std::make_shared<MyTestMessageHandler>( 0x4567U, testHandler0123_sp ) };
   auto firstHandler_sp { testHandler4567_sp };

   // set handler such that there is a loop
   testHandler0123_sp->setNextHandler( testHandler4567_sp );

   EXPECT_EQ( DIA_FAILED, firstHandler_sp->iterateHandlersForCancellation( 0U ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, iterateHandlersForCancellation_MediumHandlerReturnsErrorCode )
{
   // create handler chain

   auto testHandler0123_sp { std::make_shared<MyTestMessageHandler>( 0x0123U ) };
   auto testHandlerDefault_sp { std::make_shared<MyTestMessageHandler3>( testHandler0123_sp ) };
   auto testHandler4567_sp { std::make_shared<MyTestMessageHandler>( 0x4567U, testHandlerDefault_sp ) };
   auto firstHandler_sp { testHandler4567_sp };

   EXPECT_EQ( DIA_FAILED, firstHandler_sp->iterateHandlersForCancellation( 0U ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTMessageHandler, iterateHandlersForCancellation_LastHandlerReturnsErrorCode )
{
   // create handler chain

   auto testHandlerDefault_sp { std::make_shared<MyTestMessageHandler3>() };
   auto testHandler0123_sp { std::make_shared<MyTestMessageHandler>( 0x0123U, testHandlerDefault_sp ) };
   auto testHandler4567_sp { std::make_shared<MyTestMessageHandler>( 0x4567U, testHandler0123_sp ) };
   auto firstHandler_sp { testHandler4567_sp };

   EXPECT_EQ( DIA_FAILED, firstHandler_sp->iterateHandlersForCancellation( 0U ) );
}

} // namespace ukernel

} // namespace dia
