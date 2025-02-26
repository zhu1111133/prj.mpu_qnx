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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <limits.h>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_core.h>
#include <dia_ServiceDispatcher.h>
#include <dia_MockServiceHandler.h>
#include <dia_LookupKey.h>
#include <dia_MockMessageBuffer.h>
#include <dia_MockNRCGenerator.h>

namespace dia {

namespace engine {

class TestServiceDispatcher
   : public ServiceDispatcher
{
public:
   //! default class constructor
   TestServiceDispatcher()
   {
   }

   //! class destructor
   ~TestServiceDispatcher() override
   {
   }

   ServiceHandler* mock_GetHandlerFromGenericServiceHandlerRepository( uint8_t f_Sid )
   {
      return mGenericServiceHandlerRepository[f_Sid]->mpHandler;
   }

   void fakeServiceHandlerRepoToNullptr( LookupKey* key )
   {
      mServiceHandlerRepository[key] = nullptr;
   }
};

class dia_UTServiceDispatcher
   : public ::testing::Test
{
public:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<TestServiceDispatcher> mpTestObj { nullptr };
};

void dia_UTServiceDispatcher::SetUp()
{
   mpTestObj = std::make_shared<TestServiceDispatcher>();
}

//-----------------------------------------------------------------------------

void dia_UTServiceDispatcher::TearDown()
{
   mpTestObj = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler*) fails when pHandler is a nullptr
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTServiceDispatcher, addServiceHandlerOneArgumentNullptr )
{
   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler*) fails when pHandlers genericSid is 0
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTServiceDispatcher, addServiceHandlerGenericSidZero )
{
   dia_MockServiceHandler testServiceHandler;

   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler*) succeeds when pHandlers genericSid is 1
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTServiceDispatcher, addServiceHandlerGenericSuccess )
{
   dia_MockServiceHandler testServiceHandler;

   testServiceHandler.mock_SetGenericSid( 0x01U );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testServiceHandler ) );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testServiceHandler ) ); // check double adding

   // not possible because dia_DispatchInfo is protected
   // std::map<uint8_t, dia_DispatchInfo*>* testGenericServiceHandlerRepo = mpTestObj->mock_GetGenericServiceHandlerRepository( );
   EXPECT_EQ( mpTestObj->mock_GetHandlerFromGenericServiceHandlerRepository( 0x01U )->getGenericSid(), testServiceHandler.getGenericSid() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that bAddServiceHandler (LookupKey*, ServiceHandler*,vector<tArgsType>&) fails when pHandler is a nullptr
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTServiceDispatcher, addServiceHandlerThreeArgumentsNullptr )
{
   std::vector<tArgsType> vecArgs;

   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( nullptr, nullptr, vecArgs ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test successful execution of bRemoveServiceHandler
///
/// Expected result:
///    Return true
TEST_F( dia_UTServiceDispatcher, removeServiceHandlerSuccess )
{
   std::vector<tArgsType> vecArgs;
   dia_MockServiceHandler testServiceHandler;
   LookupKey              testKey( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, static_cast<uint16_t>( 0x0001U ), sizeof( uint16_t ) );

   // try to remove handler before adding it
   EXPECT_EQ( false, mpTestObj->bRemoveServiceHandler( &testKey, &testServiceHandler ) );

   // add and succesfully remove handler
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testKey, &testServiceHandler, vecArgs ) );
   EXPECT_EQ( true, mpTestObj->bRemoveServiceHandler( &testKey, &testServiceHandler ) );
}

// ----------------------------------------------------------------------------
/// Description:
///    Test successful execution of bRemoveServiceHandler after handler has been added twice
///
/// Expected result:
///    Return true
TEST_F( dia_UTServiceDispatcher, removeServiceHandlerSuccessAfterAddedTwice )
{
   std::vector<tArgsType> vecArgs;
   dia_MockServiceHandler testServiceHandler;
   LookupKey              testKey( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, static_cast<uint16_t>( 0x0001U ), sizeof( uint16_t ) );

   // try to remove handler before adding it
   EXPECT_EQ( false, mpTestObj->bRemoveServiceHandler( &testKey, &testServiceHandler ) );

   // add twice and successfully remove handler
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testKey, &testServiceHandler, vecArgs ) );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testKey, &testServiceHandler, vecArgs ) );
   EXPECT_EQ( true, mpTestObj->bRemoveServiceHandler( &testKey, &testServiceHandler ) );
}

// ----------------------------------------------------------------------------
/// Description:
///    Test non-successful execution of bRemoveServiceHandler with wrong handler
///
/// Expected result:
///    Return false
TEST_F( dia_UTServiceDispatcher, removeServiceHandlerWrongServiceHandler )
{
   std::vector<tArgsType> vecArgs;
   dia_MockServiceHandler testServiceHandler;
   LookupKey              testKey( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, static_cast<uint16_t>( 0x0001U ), sizeof( uint16_t ) );

   // try to remove handler before adding it
   EXPECT_EQ( false, mpTestObj->bRemoveServiceHandler( &testKey, &testServiceHandler ) );

   // add handler and try to remove non-existing other handler
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testKey, &testServiceHandler, vecArgs ) );
   dia_MockServiceHandler testServiceHandler2;

   EXPECT_EQ( false, mpTestObj->bRemoveServiceHandler( &testKey, &testServiceHandler2 ) );
   EXPECT_EQ( true, mpTestObj->bRemoveServiceHandler( &testKey, &testServiceHandler ) );
}

// ----------------------------------------------------------------------------
/// Description:
///    Test successful execution of printAllServiceHandlers
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( dia_UTServiceDispatcher, printAllServiceHandlersSuccess )
{
   std::vector<tArgsType> vecArgs;
   dia_MockServiceHandler testServiceHandler;
   LookupKey              testKey( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, static_cast<uint16_t>( 0x0001U ), sizeof( uint16_t ) );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->printAllServiceHandlers() );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testKey, &testServiceHandler, vecArgs ) );
   EXPECT_CALL( testServiceHandler, getName() ).WillRepeatedly( testing::Return( "TEST" ) );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->printAllServiceHandlers() );
   mpTestObj->fakeServiceHandlerRepoToNullptr( &testKey );
   EXPECT_EQ( DIA_FAILED, mpTestObj->printAllServiceHandlers() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test successful execution of bIsServiceActive
///
/// Expected result:
///    Return false
TEST_F( dia_UTServiceDispatcher, bIsServiceActiveSuccess )
{
   EXPECT_EQ( false, mpTestObj->bIsServiceActive() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test successful execution of getID
///
/// Expected result:
///    Return Id with value 0.
TEST_F( dia_UTServiceDispatcher, getIDSuccess )
{
   EXPECT_EQ( 0U, mpTestObj->getID() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test successful execution of vProcessRequest
///
/// Expected result:
///    Return nothing
TEST_F( dia_UTServiceDispatcher, vProcessRequest )
{
   mpTestObj->vProcessRequest();
}

// ----------------------------------------------------------------------------

/// Description:
///    Test successful execution of postProcessRequest
///
/// Expected result:
///    Return nothing
TEST_F( dia_UTServiceDispatcher, postProcessRequest )
{
   mpTestObj->postProcessRequest();
}

// ----------------------------------------------------------------------------

/// Description:
///    Test successful execution of getServiceHandler with a nullptr as key.
///
/// Expected result:
///    Return member service handler which shall be nullptr-.
TEST_F( dia_UTServiceDispatcher, getServiceHandler_nullptr )
{
   LookupKey* pKey { nullptr };

   EXPECT_EQ( nullptr, mpTestObj->getServiceHandler( pKey ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test successful execution of getServiceHandler with a created key.
///
/// Expected result:
///    Return member service handler which shall be nullptr-.
TEST_F( dia_UTServiceDispatcher, getServiceHandler )
{
   uint8_t const  sid { 0x23u };
   uint16_t const parameter { 0x42u };
   LookupKey*     pKey = new LookupKey( sid, parameter );

   EXPECT_EQ( nullptr, mpTestObj->getServiceHandler( pKey ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test lookup function with empty message and nullptr FuncResponseSend.
///
/// Expected result:
///    Return DIA_FAILED.
TEST_F( dia_UTServiceDispatcher, lookup )
{
   dia_MockNRCGenerator::useMockObject = true;
   std::vector<uint8_t>             byteBuffer {};
   MessageBuffer::tFuncSendResponse pFuncResponseSend { nullptr };
   MockMessageBuffer                msgBuffer( byteBuffer, pFuncResponseSend );

   EXPECT_EQ( DIA_FAILED, mpTestObj->lookup( msgBuffer ) );
   dia_MockNRCGenerator::useMockObject = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that lookup works correctly with different MsgBuffers
///
/// Expected result:
///    Return DIA_FAILED or DIA_SUCCESS depending on MsgBuffer
TEST_F( dia_UTServiceDispatcher, lookupWithDifferentMsgBuffers )
{
   dia_MockNRCGenerator::useMockObject = true;
   dia_MockServiceHandler testServiceHandler;

   testServiceHandler.mock_SetGenericSid( 0x01U );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testServiceHandler ) );

   std::vector<uint8_t>             byteBuffer { 0x1U, 0x1U };
   MessageBuffer::tFuncSendResponse pFuncResponseSend { nullptr };
   MockMessageBuffer                msgBuffer( byteBuffer, pFuncResponseSend );

   msgBuffer.m_TestServiceId = 0x1U;
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->lookup( msgBuffer ) );

   msgBuffer.setProtocol( dia_enProtocol::DIA_EN_PROTOCOL_UNKNOWN );
   EXPECT_EQ( DIA_FAILED, mpTestObj->lookup( msgBuffer ) );
   dia_MockNRCGenerator::useMockObject = false;
}

// ----------------------------------------------------------------------------
/// Description:
///    Verify that lookup works correctly with different MsgBuffers using mServiceHandlerRepository
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( dia_UTServiceDispatcher, lookupWithDifferentMsgBuffersUsingServiceHandlerRepositoryEntry )
{
   dia_MockNRCGenerator::useMockObject = true;
   dia_MockServiceHandler testServiceHandler;
   std::vector<tArgsType> vecArgs { 0x010205U, 0x010206U };
   LookupKey              testKey( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, static_cast<uint8_t>( 0x01U ) );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testKey, &testServiceHandler, vecArgs ) );

   std::vector<uint8_t>             byteBuffer { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, 0x1U };
   MessageBuffer::tFuncSendResponse pFuncResponseSend { nullptr };
   MockMessageBuffer                msgBuffer( byteBuffer, pFuncResponseSend );

   EXPECT_CALL( msgBuffer, getDataU8( 0U ) ).WillOnce( testing::Return( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL ) );
   EXPECT_CALL( msgBuffer, getDataU8( 1U ) ).WillOnce( testing::Return( 0x1U ) );

   msgBuffer.m_TestServiceId = defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL;
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->lookup( msgBuffer ) );

   dia_MockNRCGenerator::useMockObject = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that lookup works correctly with different MsgBuffers using mServiceHandlerRepository without args
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( dia_UTServiceDispatcher, lookupWithDifferentMsgBuffersUsingServiceHandlerRepositoryEntryWithoutArgs )
{
   dia_MockNRCGenerator::useMockObject = true;
   dia_MockServiceHandler testServiceHandler;
   std::vector<tArgsType> vecArgs {};
   LookupKey              testKey( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, static_cast<uint8_t>( 0x01U ) );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testKey, &testServiceHandler, vecArgs ) );

   std::vector<uint8_t>             byteBuffer { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, 0x1U };
   MessageBuffer::tFuncSendResponse pFuncResponseSend { nullptr };
   MockMessageBuffer                msgBuffer( byteBuffer, pFuncResponseSend );

   msgBuffer.m_TestServiceId = defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL;

   EXPECT_CALL( msgBuffer, getDataU8( 0U ) ).WillOnce( testing::Return( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL ) );
   EXPECT_CALL( msgBuffer, getDataU8( 1U ) ).WillOnce( testing::Return( 0x1U ) );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->lookup( msgBuffer ) );

   dia_MockNRCGenerator::useMockObject = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vProcessRequest with existing default handler.
///
/// Expected result:
///    Program does not crash
TEST_F( dia_UTServiceDispatcher, vProcessRequestAfterInitWithLookup )
{
   dia_MockNRCGenerator::useMockObject = true;
   std::vector<uint8_t>             byteBuffer {};
   MessageBuffer::tFuncSendResponse pFuncResponseSend { nullptr };
   MockMessageBuffer                msgBuffer( byteBuffer, pFuncResponseSend );

   EXPECT_EQ( DIA_FAILED, mpTestObj->lookup( msgBuffer ) );
   mpTestObj->vProcessRequest();
   dia_MockNRCGenerator::useMockObject = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test postProcessRequest after calling lookup and vProcessRequest with existing default handler.
///
/// Expected result:
///    Program does not crash
TEST_F( dia_UTServiceDispatcher, postProcessRequestAfterInitWithLookupAndvProcess )
{
   dia_MockNRCGenerator::useMockObject = true;
   std::vector<uint8_t>             byteBuffer {};
   MessageBuffer::tFuncSendResponse pFuncResponseSend { nullptr };
   MockMessageBuffer                msgBuffer( byteBuffer, pFuncResponseSend );

   EXPECT_EQ( DIA_FAILED, mpTestObj->lookup( msgBuffer ) );
   mpTestObj->vProcessRequest();
   mpTestObj->postProcessRequest();
   dia_MockNRCGenerator::useMockObject = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test postProcessRequest after calling lookup and vProcessRequest with existing default handler and nullptr name.
///
/// Expected result:
///    Program does not crash
TEST_F( dia_UTServiceDispatcher, postProcessRequestAfterInitWithLookupAndvProcessWithNullptrName )
{
   dia_MockNRCGenerator::useMockObject = true;
   std::vector<uint8_t>             byteBuffer {};
   MessageBuffer::tFuncSendResponse pFuncResponseSend { nullptr };
   MockMessageBuffer                msgBuffer( byteBuffer, pFuncResponseSend );

   EXPECT_EQ( DIA_FAILED, mpTestObj->lookup( msgBuffer ) );
   dia_MockServiceHandler testServiceHandler;
   LookupKey              testKey( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, static_cast<uint16_t>( 0x0001U ), sizeof( uint16_t ) );

   EXPECT_CALL( testServiceHandler, getName() ).WillRepeatedly( testing::Return( nullptr ) );

   std::vector<tArgsType> vecArgs;

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testKey, &testServiceHandler, vecArgs ) );
   mpTestObj->vProcessRequest();
   mpTestObj->postProcessRequest();

   dia_MockNRCGenerator::useMockObject = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test resetServiceHandler.
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( dia_UTServiceDispatcher, resetServiceHandler )
{
   dia_MockNRCGenerator::useMockObject = true;
   std::vector<uint8_t>             byteBuffer {};
   MessageBuffer::tFuncSendResponse pFuncResponseSend { nullptr };
   MockMessageBuffer                msgBuffer( byteBuffer, pFuncResponseSend );

   EXPECT_EQ( DIA_FAILED, mpTestObj->lookup( msgBuffer ) );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->resetServiceHandler() );
   dia_MockNRCGenerator::useMockObject = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test setServiceHandler with nullptr.
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTServiceDispatcher, setServiceHandlerNullptr )
{
   dia_MockNRCGenerator::useMockObject = true;
   std::vector<uint8_t>             byteBuffer {};
   MessageBuffer::tFuncSendResponse pFuncResponseSend { nullptr };
   MockMessageBuffer                msgBuffer( byteBuffer, pFuncResponseSend );

   EXPECT_EQ( DIA_FAILED, mpTestObj->lookup( msgBuffer ) );
   ServiceHandler* pHandler { nullptr };

   EXPECT_EQ( DIA_FAILED, mpTestObj->setServiceHandler( pHandler ) );
   dia_MockNRCGenerator::useMockObject = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test setServiceHandler and getServiceHandler without args.
///
/// Expected result:
///    Program does not crash
TEST_F( dia_UTServiceDispatcher, setAndGetServiceHandlerWithoutArgs )
{
   dia_MockNRCGenerator::useMockObject = true;
   std::vector<uint8_t>             byteBuffer {};
   MessageBuffer::tFuncSendResponse pFuncResponseSend { nullptr };
   MockMessageBuffer                msgBuffer( byteBuffer, pFuncResponseSend );

   EXPECT_EQ( DIA_FAILED, mpTestObj->lookup( msgBuffer ) );

   std::vector<tArgsType> vecArgs;
   dia_MockServiceHandler testServiceHandler;
   LookupKey              testKey( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, static_cast<uint16_t>( 0x0001U ), sizeof( uint16_t ) );

   // add, get and succesfully set handler
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testKey, &testServiceHandler, vecArgs ) );
   ServiceHandler* pHandler = mpTestObj->getServiceHandler( &testKey );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->setServiceHandler( pHandler ) );
   dia_MockNRCGenerator::useMockObject = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test setServiceHandler and getServiceHandler with args.
///
/// Expected result:
///    Program does not crash
TEST_F( dia_UTServiceDispatcher, setAndGetServiceHandlerWithArgs )
{
   dia_MockNRCGenerator::useMockObject = true;
   std::vector<uint8_t>             byteBuffer {};
   MessageBuffer::tFuncSendResponse pFuncResponseSend { nullptr };
   MockMessageBuffer                msgBuffer( byteBuffer, pFuncResponseSend );

   EXPECT_EQ( DIA_FAILED, mpTestObj->lookup( msgBuffer ) );

   std::vector<tArgsType> vecArgs { 0x010205U, 0x010206U };
   dia_MockServiceHandler testServiceHandler;
   LookupKey              testKey( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, static_cast<uint16_t>( 0x0001U ), sizeof( uint16_t ) );

   // add, get and succesfully set handler
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testKey, &testServiceHandler, vecArgs ) );
   ServiceHandler* pHandler = mpTestObj->getServiceHandler( &testKey );
   tArgsType       arg1     = 0x010204U;
   tArgsType       arg2     = 0x010203U;

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->setServiceHandler( pHandler, arg1, arg2 ) );
   dia_MockNRCGenerator::useMockObject = false;
}

// ----------------------------------------------------------------------------

// Test call function getServiceHandlerRepo
TEST_F( dia_UTServiceDispatcher, getServiceHandlerRepo )
{
   EXPECT_TRUE( mpTestObj->getServiceHandlerRepo().empty() );
}

// ----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
