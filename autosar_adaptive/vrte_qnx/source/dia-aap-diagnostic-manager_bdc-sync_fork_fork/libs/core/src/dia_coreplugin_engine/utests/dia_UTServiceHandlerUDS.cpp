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
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_ServiceHandlerUDSWithSPR.h"
#include "dia_defsUds.h"
#include "dia_LookupKey.h"
#include "dia_MessageBufferUDS.h"

#include "dia_MockEngineManager.h"
#include "dia_MockSessionController.h"
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineServer.h>
#include "dia_MockMessageBufferUDS.h"
#include "dia_MockMessageBufferUDSWithMockedPosNegResp.h"

// 3rd library headers
#include <gtest/gtest.h>

// C++ standard library headers
#include <limits.h>


using namespace testing;

namespace dia {

namespace engine {

using namespace defsUds;


//! dummy service handler for access on protected method
class myServiceHandlerUDSWithSPR
   : public engine::ServiceHandlerUDSWithSPR
{
public:
   myServiceHandlerUDSWithSPR()
      : ServiceHandlerUDSWithSPR( "myServiceHandlerUDSWithSPR", DIA_C_U8_UDS_SID_ECU_RESET )
   {
   }

   myServiceHandlerUDSWithSPR( const char* f_name_p )
      : ServiceHandlerUDSWithSPR( f_name_p )
   {
   }

   myServiceHandlerUDSWithSPR( const char* f_name_p, uint32_t f_timeoutVal )
      : ServiceHandlerUDSWithSPR( f_name_p, f_timeoutVal )
   {
   }

   myServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid )
      : ServiceHandlerUDSWithSPR( f_name_p, f_sid )
   {
   }

   myServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid, uint32_t f_timeoutVal )
      : ServiceHandlerUDSWithSPR( f_name_p, f_sid, f_timeoutVal )
   {
   }

   myServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid, uint8_t f_did )
      : ServiceHandlerUDSWithSPR( f_name_p, f_sid, f_did )
   {
   }

   myServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid, uint8_t f_did, uint32_t f_timeoutVal )
      : ServiceHandlerUDSWithSPR( f_name_p, f_sid, f_did, f_timeoutVal )
   {
   }

   myServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid, uint16_t f_did )
      : ServiceHandlerUDSWithSPR( f_name_p, f_sid, f_did )
   {
   }

   myServiceHandlerUDSWithSPR( const char* f_name_p, uint8_t f_sid, uint16_t f_did, uint32_t f_timeoutVal )
      : ServiceHandlerUDSWithSPR( f_name_p, f_sid, f_did, f_timeoutVal )
   {
   }

   //! enable access to protected method
   void vPreProcessRequest()
   {
      ServiceHandlerUDSWithSPR::vPreProcessRequest();
   }

   //! enable access to protected method
   void evaluateSuppressPositiveResponse()
   {
      ServiceHandlerUDSWithSPR::evaluateSuppressPositiveResponse();
   }

   //! enable access to protected method
   void vSendPositiveResponse( uint32_t f_length, const std::vector<uint8_t>* f_dataToAppend_p /* = nullptr */ )
   {
      ServiceHandlerUDSWithSPR::vSendPositiveResponse( f_length, f_dataToAppend_p );
   }

   uint16_t mock_getDidLen() const
   {
      return mDIDLen;
   }

   void mock_setDidLen( uint16_t f_length )
   {
      mDIDLen = f_length;
   }
};

class myServiceHandlerUDS
   : public engine::ServiceHandlerUDS
{
public:
   myServiceHandlerUDS( const char* f_name_p, uint8_t f_sid, uint8_t f_did )
      : ServiceHandlerUDS( f_name_p, f_sid, f_did )
   {
   }

   //! enable access to protected method
   void vCancellationConfirmed()
   {
      ServiceHandlerUDS::vCancellationConfirmed();
   }

   //! enable access to protected method
   void postMessage( ukernel::Event* f_event_p ) const
   {
      ServiceHandlerUDS::postMessage( f_event_p );
   }

   uint16_t mock_getDidLen() const
   {
      return mDIDLen;
   }

   void mock_setDidLen( uint16_t f_length )
   {
      mDIDLen = f_length;
   }

   void mock_vSendPositiveResponse( uint32_t f_length, const std::vector<uint8_t>* f_dataToAppend_p = nullptr ) const
   {
      ServiceHandlerUDS::vSendPositiveResponse( f_length, f_dataToAppend_p );
   }

   void mock_vSendPositiveResponseBeforeProcessing( uint32_t f_length, const std::vector<uint8_t>& f_dataToAppend ) const
   {
      ServiceHandlerUDS::vSendPositiveResponseBeforeProcessing( f_length, f_dataToAppend );
   }
};

class dia_UTServiceHandlerUDS
   : public ::testing::Test
{
public:
   dia_UTServiceHandlerUDS()
      : mMockEngineServer( "MyMockEngineServer", mMockEngineServerConfiguration )
   {
   }

   void SetUp() override;
   void TearDown() override;

   tDiaResult fakeQueryEngineServer( UID f_uid, EngineServer** f_engine_pp );
   SessionController* fakeGetSessionController() const;

   bool fakeAddListener( ISessionListener* );

protected:
   MockEngineManager*            mpMockEngineManager     = nullptr;
   dia_MockSessionController*    mpMockSessionController = nullptr;
   ISessionListener*             mpSessionListener       = nullptr;
   MockEngineServerConfiguration mMockEngineServerConfiguration;
   dia_MockEngineServer          mMockEngineServer;
};

/*!
 *
 * set up unit test
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 */
void dia_UTServiceHandlerUDS::SetUp()
{
   mpMockEngineManager = static_cast<MockEngineManager*>( getInstanceOfEngineManager() );
   ASSERT_NE( nullptr, mpMockEngineManager );
   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, An<EngineServer**>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerUDS::fakeQueryEngineServer ) );
   EXPECT_CALL( mMockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerUDS::fakeGetSessionController ) );

   std::vector<uint8_t>        supportedSessions       = { DIA_C_U8_UDS_SESSION_DEFAULT, DIA_C_U8_UDS_SESSION_PROGRAMMING, DIA_C_U8_UDS_SESSION_EXTENDED };
   t_SessionTimingParameterMap sessionTimingParameters =
   {
      { DIA_C_U8_UDS_SESSION_DEFAULT,     SessionTimingParameter( 50U, 5000U, 0U, 0U ) },
      { DIA_C_U8_UDS_SESSION_PROGRAMMING, SessionTimingParameter( 50U, 5000U, 0U, 0U ) },
      { DIA_C_U8_UDS_SESSION_EXTENDED,    SessionTimingParameter( 50U, 5000U, 0U, 0U ) },
   };

   mMockEngineServerConfiguration.loadSessions( supportedSessions );
   mpMockSessionController = new dia_MockSessionController( mMockEngineServer );
   ASSERT_NE( nullptr, mpMockSessionController );
   EXPECT_CALL( *mpMockSessionController, addListener( An<ISessionListener*>() ) ).WillRepeatedly( Invoke( this, &dia_UTServiceHandlerUDS::fakeAddListener ) );
   tDiaResult result = mpMockSessionController->loadSessions( supportedSessions, sessionTimingParameters );

   ASSERT_EQ( DIA_SUCCESS, result );
}

/*!
 *
 * tear down unit test
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 */
void dia_UTServiceHandlerUDS::TearDown()
{
   delete mpMockSessionController;
   mpMockSessionController = nullptr;

   releaseInstanceOfEngineManager();
}

/*!
 *
 * method for invoking method queryEngineServer() of MockEngineManager
 *
 * \param[in]  uid
 *                unused
 *
 * \param[out] EngineServer** engine
 *                will be filled with a pointer to m_MockEngineServer
 *
 * \return     tDiaResult
 *                returns always DIA_SUCCESS
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 */
tDiaResult dia_UTServiceHandlerUDS::fakeQueryEngineServer( UID /*f_uid*/, EngineServer** f_engine_pp )
{
   *f_engine_pp = &mMockEngineServer;

   return DIA_SUCCESS;
}

/*!
 *
 * method for invoking method getSessionController() of dia_MockEngineServer
 *
 * \return     returns a pointer to m_pMockSessionController
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 */
SessionController* dia_UTServiceHandlerUDS::fakeGetSessionController() const
{
   return mpMockSessionController;
}

/*!
 *
 * method for invoking method addListener() of dia_MockSessionController
 *
 * \return     returns always true
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 */
bool dia_UTServiceHandlerUDS::fakeAddListener( ISessionListener* f_sessionListener_p )
{
   mpSessionListener = f_sessionListener_p;

   return true;
}

//-----------------------------------------------------------------------------

/// Description:
///    Call postMessage method (code coverage)
///
/// Expected result:
///    Should increase code coverage
TEST_F( dia_UTServiceHandlerUDS, postMessage )
{
   myServiceHandlerUDS serviceHandlerUDS( "MyTestHandler", static_cast<uint8_t>( 0x01U ), static_cast<uint16_t>( 0x02U ) );

   serviceHandlerUDS.postMessage( new ukernel::EventResReady() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Call vOnCancellingTimeout method (code coverage)
///
/// Expected result:
///    Should increase code coverage
TEST_F( dia_UTServiceHandlerUDS, test_vOnCancellingTimeout )
{
   myServiceHandlerUDS serviceHandlerUDS( "MyTestHandler", static_cast<uint8_t>( 0x01U ), static_cast<uint16_t>( 0x02U ) );

   serviceHandlerUDS.vOnCancellingTimeout();
}

//-----------------------------------------------------------------------------

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( dia_UTServiceHandlerUDS, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   uint8_t const                      byteBuffer[5] = { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U };
   dia::engine::MockMessageBufferUDS* arg_p { new dia::engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (dia::engine::MessageBuffer::enBufferState) 0, 0 ) };
   myServiceHandlerUDSWithSPR         serviceHandlerUDS( "MyTestHandler", static_cast<uint8_t>( 0x01U ), static_cast<uint16_t>( 0x02U ), static_cast<uint32_t>( 2000U ) );

   serviceHandlerUDS.setMsgBuffer( arg_p );

   serviceHandlerUDS.vOnTimeout();
   serviceHandlerUDS.vOnCancel();
}

//-----------------------------------------------------------------------------

/// Description:
///    Test vCancellationConfirmed
///
/// Expected result:
///    Verify that the vCancellationConfirmed call is correctly performed.
TEST_F( dia_UTServiceHandlerUDS, vCancellationConfirmed )
{
   myServiceHandlerUDS serviceHandlerUDS( "MyTestHandler", static_cast<uint8_t>( 0x01U ), static_cast<uint16_t>( 0x02U ) );

   serviceHandlerUDS.setEngine( mMockEngineServer );

   EXPECT_CALL( mMockEngineServer, postEvent( testing::Matcher<dia::ukernel::Event*>( _ ) ) )
   .Times( 1 )
   .WillOnce( []( dia::ukernel::Event* event ) -> tDiaResult
         {
            //free resource
            delete event;
            event = nullptr;

            return DIA_SUCCESS;
         } );

   serviceHandlerUDS.vCancellationConfirmed();
}

//-----------------------------------------------------------------------------

/*!
 * Test for functionality of evaluateSuppressPositiveResponse() in case that
 * the suppression bit is set to false.
 */
TEST_F( dia_UTServiceHandlerUDS, test_evaluateSuppressPositiveResponse_no )
{
   myServiceHandlerUDSWithSPR serviceHandlerUDS;

   serviceHandlerUDS.setEngine( mMockEngineServer );

   static uint8_t    buffer_a[] = { 2U, DIA_C_U8_UDS_SID_ECU_RESET, 0x01U };
   MessageBufferUDS  msg( &buffer_a[0], uint16_t( sizeof buffer_a ), nullptr );
   MessageBufferUDS* messageBufferUds_p { new MessageBufferUDS( &buffer_a[0], uint16_t( sizeof buffer_a ), nullptr ) };

   if( messageBufferUds_p )
   {
      EXPECT_CALL( mMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( messageBufferUds_p ) );
      serviceHandlerUDS.evaluateSuppressPositiveResponse();
      EXPECT_FALSE( messageBufferUds_p->needToSuppressPosResponse() );

      // cleanup
      delete messageBufferUds_p;
      messageBufferUds_p = nullptr;
   }
}

//-----------------------------------------------------------------------------

/*!
 * Test for functionality of evaluateSuppressPositiveResponse() in case that
 * the suppression bit is not available.
 * Expect: no suppression and no crash.
 */
TEST_F( dia_UTServiceHandlerUDS, test_evaluateSuppressPositiveResponse_NotAvailable )
{
   myServiceHandlerUDSWithSPR serviceHandlerUDS;

   serviceHandlerUDS.setEngine( mMockEngineServer );

   static uint8_t    buffer_a[] = { 1U, DIA_C_U8_UDS_SID_ECU_RESET };
   MessageBufferUDS* messageBufferUds_p { new MessageBufferUDS( &buffer_a[0], uint16_t( sizeof buffer_a ), nullptr ) };

   if( messageBufferUds_p )
   {
      EXPECT_CALL( mMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( messageBufferUds_p ) );
      serviceHandlerUDS.evaluateSuppressPositiveResponse();
      EXPECT_FALSE( messageBufferUds_p->needToSuppressPosResponse() );

      // cleanup
      delete messageBufferUds_p;
      messageBufferUds_p = nullptr;
   }
}

//-----------------------------------------------------------------------------

/*!
 * Test for functionality of evaluateSuppressPositiveResponse() in case that
 * the suppression bit is set to true.
 */
TEST_F( dia_UTServiceHandlerUDS, test_evaluateSuppressPositiveResponse_yes )
{
   myServiceHandlerUDSWithSPR serviceHandlerUDS;

   serviceHandlerUDS.setEngine( mMockEngineServer );

   static uint8_t    buffer_a[] = { DIA_C_U8_UDS_SID_ECU_RESET, 0x81U };
   MessageBufferUDS* messageBufferUds_p { new MessageBufferUDS( &buffer_a[0], uint16_t( sizeof buffer_a ), nullptr ) };

   if( messageBufferUds_p )
   {
      EXPECT_CALL( mMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( messageBufferUds_p ) );
      serviceHandlerUDS.evaluateSuppressPositiveResponse();
      EXPECT_TRUE( messageBufferUds_p->needToSuppressPosResponse() );

      // cleanup
      delete messageBufferUds_p;
      messageBufferUds_p = nullptr;
   }
}

//-----------------------------------------------------------------------------

/// Description:
///    Test for functionality of evaluateSuppressPositiveResponse() in case that
///    the suppression bit is set to true.
///
TEST_F( dia_UTServiceHandlerUDS, test_vPreProcessRequest )
{
   myServiceHandlerUDSWithSPR serviceHandlerUDS;

   serviceHandlerUDS.setEngine( mMockEngineServer );

   static uint8_t    buffer_a[] = { DIA_C_U8_UDS_SID_ECU_RESET, 0x81U };
   MessageBufferUDS* messageBufferUds_p { new MessageBufferUDS( &buffer_a[0], uint16_t( sizeof buffer_a ), nullptr ) };

   if( messageBufferUds_p )
   {
      EXPECT_CALL( mMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( messageBufferUds_p ) );
      serviceHandlerUDS.vPreProcessRequest();
      EXPECT_TRUE( messageBufferUds_p->needToSuppressPosResponse() );

      // cleanup
      delete messageBufferUds_p;
      messageBufferUds_p = nullptr;
   }
}

//-----------------------------------------------------------------------------

/// Description:
///    Test successful execution of constructor ServiceHandlerUDS ( const char* )
///
/// Expected result:
///    Valid Object
TEST_F( dia_UTServiceHandlerUDS, test_constructorName_success )
{
   myServiceHandlerUDSWithSPR serviceHandlerUDS( "MyTestHandler" );

   EXPECT_EQ( "MyTestHandler", serviceHandlerUDS.getName() );
   EXPECT_EQ( dia::engine::DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32, serviceHandlerUDS.getProcessingTimeoutValue() );
   EXPECT_EQ( DIA_C_U8_INVALID_SID, serviceHandlerUDS.getSID() );
   EXPECT_EQ( DIA_C_U16_INVALID_DID, serviceHandlerUDS.getDID() );
   EXPECT_EQ( 0U, serviceHandlerUDS.mock_getDidLen() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test successful execution of constructor ServiceHandlerUDS ( const char*, uint32_t )
///
/// Expected result:
///    Valid Object
TEST_F( dia_UTServiceHandlerUDS, test_constructorNameAndTimeout_success )
{
   uint32_t const             timeout { 2000U };
   myServiceHandlerUDSWithSPR serviceHandlerUDS( "MyTestHandler", timeout );

   EXPECT_EQ( "MyTestHandler", serviceHandlerUDS.getName() );
   EXPECT_EQ( timeout, serviceHandlerUDS.getProcessingTimeoutValue() );
   EXPECT_EQ( DIA_C_U8_INVALID_SID, serviceHandlerUDS.getSID() );
   EXPECT_EQ( DIA_C_U16_INVALID_DID, serviceHandlerUDS.getDID() );
   EXPECT_EQ( 0U, serviceHandlerUDS.mock_getDidLen() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test successful execution of constructor ServiceHandlerUDS ( const char*, uint8_t )
///
/// Expected result:
///    Valid Object
TEST_F( dia_UTServiceHandlerUDS, test_constructorNameAndSid_success )
{
   uint8_t const              sid { 0x02U };
   myServiceHandlerUDSWithSPR serviceHandlerUDS( "MyTestHandler", sid );

   EXPECT_EQ( "MyTestHandler", serviceHandlerUDS.getName() );
   EXPECT_EQ( dia::engine::DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32, serviceHandlerUDS.getProcessingTimeoutValue() );
   EXPECT_EQ( sid, serviceHandlerUDS.getSID() );
   EXPECT_EQ( DIA_C_U16_INVALID_DID, serviceHandlerUDS.getDID() );
   EXPECT_EQ( 0U, serviceHandlerUDS.mock_getDidLen() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test successful execution of constructor ServiceHandlerUDS ( const char*, uint8_t, uint32_t )
///
/// Expected result:
///    Valid Object
TEST_F( dia_UTServiceHandlerUDS, test_constructorNameAndSidAndTimeout_success )
{
   uint8_t const  sid { 0x02U };
   uint32_t const timeout { 2000U };

   myServiceHandlerUDSWithSPR serviceHandlerUDS( "MyTestHandler", sid, timeout );

   EXPECT_EQ( "MyTestHandler", serviceHandlerUDS.getName() );
   EXPECT_EQ( timeout, serviceHandlerUDS.getProcessingTimeoutValue() );
   EXPECT_EQ( sid, serviceHandlerUDS.getSID() );
   EXPECT_EQ( DIA_C_U16_INVALID_DID, serviceHandlerUDS.getDID() );
   EXPECT_EQ( 0U, serviceHandlerUDS.mock_getDidLen() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test successful execution of constructor ServiceHandlerUDS ( const char*, uint8_t, uint8_t )
///
/// Expected result:
///    Valid Object
TEST_F( dia_UTServiceHandlerUDS, test_constructorNameAndSidAndDid_success )
{
   uint8_t const sid { 0x02U };
   uint8_t const did { 0x03U };

   myServiceHandlerUDSWithSPR serviceHandlerUDS( "MyTestHandler", sid, did );

   EXPECT_EQ( "MyTestHandler", serviceHandlerUDS.getName() );
   EXPECT_EQ( dia::engine::DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32, serviceHandlerUDS.getProcessingTimeoutValue() );
   EXPECT_EQ( sid, serviceHandlerUDS.getSID() );
   EXPECT_EQ( did, serviceHandlerUDS.getDID() );
   EXPECT_EQ( 0x01U, serviceHandlerUDS.mock_getDidLen() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test successful execution of constructor ServiceHandlerUDS ( const char*, uint8_t, uint8_t, uint32_t )
///
/// Expected result:
///    Valid Object
TEST_F( dia_UTServiceHandlerUDS, test_constructorNameAndSidAndDidAndTimeout_success )
{
   uint8_t const              sid { 0x02U };
   uint8_t const              did { 0x03U };
   uint32_t const             timeout { 2000U };
   myServiceHandlerUDSWithSPR serviceHandlerUDS( "MyTestHandler", sid, did, timeout );

   EXPECT_EQ( "MyTestHandler", serviceHandlerUDS.getName() );
   EXPECT_EQ( timeout, serviceHandlerUDS.getProcessingTimeoutValue() );
   EXPECT_EQ( sid, serviceHandlerUDS.getSID() );
   EXPECT_EQ( did, serviceHandlerUDS.getDID() );
   EXPECT_EQ( 0x01U, serviceHandlerUDS.mock_getDidLen() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test successful execution of constructor ServiceHandlerUDS ( const char*, uint8_t, uint16_t )
///
/// Expected result:
///    Valid Object
TEST_F( dia_UTServiceHandlerUDS, test_constructorNameAndSidAndDid16_success )
{
   uint8_t const  sid { 0x02U };
   uint16_t const did { 0x03U };

   myServiceHandlerUDSWithSPR serviceHandlerUDS( "MyTestHandler", sid, did );

   EXPECT_EQ( "MyTestHandler", serviceHandlerUDS.getName() );
   EXPECT_EQ( dia::engine::DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32, serviceHandlerUDS.getProcessingTimeoutValue() );
   EXPECT_EQ( sid, serviceHandlerUDS.getSID() );
   EXPECT_EQ( did, serviceHandlerUDS.getDID() );
   EXPECT_EQ( 0x02U, serviceHandlerUDS.mock_getDidLen() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test successful execution of constructor ServiceHandlerUDS ( const char*, uint8_t, uint8_t, uint32_t )
///
/// Expected result:
///    Valid Object
TEST_F( dia_UTServiceHandlerUDS, test_constructorNameAndSidAndDid16AndTimeout_success )
{
   uint8_t const              sid { 0x02U };
   uint16_t const             did { 0x03U };
   uint32_t const             timeout { 2000U };
   myServiceHandlerUDSWithSPR serviceHandlerUDS( "MyTestHandler", sid, did, timeout );

   EXPECT_EQ( "MyTestHandler", serviceHandlerUDS.getName() );
   EXPECT_EQ( timeout, serviceHandlerUDS.getProcessingTimeoutValue() );
   EXPECT_EQ( sid, serviceHandlerUDS.getSID() );
   EXPECT_EQ( did, serviceHandlerUDS.getDID() );
   EXPECT_EQ( 0x02U, serviceHandlerUDS.mock_getDidLen() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Verify that makeLookupKeys fails when mDIDLen is invalid
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTServiceHandlerUDS, makeLookupKeysInvalidDIDLen )
{
   myServiceHandlerUDSWithSPR serviceHandlerUDS( "MyTestHandler", uint8_t( 0x01U ), uint16_t( 0x02U ), uint32_t( 2000U ) );
   std::vector<LookupKey*>    keys;
   LookupKey                  testKey( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, (uint16_t) 0x0001U, sizeof( uint16_t ) );

   keys.push_back( &testKey );

   serviceHandlerUDS.mock_setDidLen( 3U );
   EXPECT_EQ( DIA_FAILED, serviceHandlerUDS.makeLookupKeys( keys ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that vSetPositiveResponse calls vSetPosResp when buffer size is small enough
///
/// Expected result:
///    function vSetPosResp is called
TEST_F( dia_UTServiceHandlerUDS, vSetPositiveResponse_BufferSmallEnough )
{
   myServiceHandlerUDSWithSPR serviceHandlerUDS;

   serviceHandlerUDS.setEngine( mMockEngineServer );

   std::vector<uint8_t> data { 0x01U, 0x02U, 0x03U };
   auto                 msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) ) };

   ASSERT_NE( nullptr, msg_sp );

   msg_sp->setPropertyUInt64( "MaximumMessageLength", 3 );
   MockMessageBufferUDSWithMockedPosNegResp* messageBufferUds_p { new MockMessageBufferUDSWithMockedPosNegResp( msg_sp ) };

   if( messageBufferUds_p )
   {
      EXPECT_CALL( mMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( messageBufferUds_p ) );
      EXPECT_CALL( *messageBufferUds_p, vSetPosResp() ).Times( 1 );
      EXPECT_CALL( *messageBufferUds_p, vSetNegResp( _ ) ).Times( 0 );
      serviceHandlerUDS.vSendPositiveResponse( 3U, &data );

      // cleanup
      delete messageBufferUds_p;
      messageBufferUds_p = nullptr;
   }
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that vSetPositiveResponse calls vSetNegResp when buffer size is too large
///
/// Expected result:
///    function vSetNegResp is called
TEST_F( dia_UTServiceHandlerUDS, vSetPositiveResponse_BufferTooLarge )
{
   myServiceHandlerUDSWithSPR serviceHandlerUDS;

   serviceHandlerUDS.setEngine( mMockEngineServer );

   std::vector<uint8_t> data { 0x01U, 0x02U, 0x03U, 0x04U };
   auto                 msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) ) };

   ASSERT_NE( nullptr, msg_sp );

   msg_sp->setPropertyUInt64( "MaximumMessageLength", 3 );
   MockMessageBufferUDSWithMockedPosNegResp* messageBufferUds_p { new MockMessageBufferUDSWithMockedPosNegResp( msg_sp ) };

   if( messageBufferUds_p )
   {
      EXPECT_CALL( mMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( messageBufferUds_p ) );
      EXPECT_CALL( *messageBufferUds_p, vSetNegResp( _ ) ).Times( 1 );
      EXPECT_CALL( *messageBufferUds_p, vSetPosResp() ).Times( 0 );
      serviceHandlerUDS.vSendPositiveResponse( 4U, &data );

      // cleanup
      delete messageBufferUds_p;
      messageBufferUds_p = nullptr;
   }
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that makeLookupKeys works when LookupKeys are not empty, by calling function
///    makeLookupKeys twice
///
/// Expected result: makeLookupKeys returns DIA_SUCCESS
TEST_F( dia_UTServiceHandlerUDS, makeLookupKeys_calledTwice )
{
   myServiceHandlerUDSWithSPR serviceHandlerUDS( "MyTestHandler", uint8_t( 0x01U ), uint16_t( 0x02U ), uint32_t( 2000U ) );
   std::vector<LookupKey*>    keys {};

   serviceHandlerUDS.mock_setDidLen( 0U );
   EXPECT_EQ( DIA_SUCCESS, serviceHandlerUDS.makeLookupKeys( keys ) );
   EXPECT_EQ( DIA_FAILED, serviceHandlerUDS.makeLookupKeys( keys ) );
   EXPECT_EQ( 1U, keys.size() );
}

// ----------------------------------------------------------------------------
/// Description:
///    Verify that makeLookupKeys works correctly if mDIDLen is 0
///
/// Expected result: makeLookupKeys returns DIA_SUCCESS
TEST_F( dia_UTServiceHandlerUDS, makeLookupKeysDIDLen0 )
{
   myServiceHandlerUDSWithSPR serviceHandlerUDS( "MyTestHandler", uint8_t( 0x01U ), uint16_t( 0x02U ), uint32_t( 2000U ) );
   std::vector<LookupKey*>    keys {};

   serviceHandlerUDS.mock_setDidLen( 0U );
   EXPECT_EQ( DIA_SUCCESS, serviceHandlerUDS.makeLookupKeys( keys ) );
   EXPECT_EQ( 1U, keys.size() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that makeLookupKeys works correctly if mDIDLen is 1
///
/// Expected result: makeLookupKeys returns DIA_SUCCESS
TEST_F( dia_UTServiceHandlerUDS, makeLookupKeysDIDLen1 )
{
   myServiceHandlerUDSWithSPR serviceHandlerUDS( "MyTestHandler", uint8_t( 0x01U ), uint16_t( 0x02U ), uint32_t( 2000U ) );
   std::vector<LookupKey*>    keys {};

   serviceHandlerUDS.mock_setDidLen( 1U );
   EXPECT_EQ( DIA_SUCCESS, serviceHandlerUDS.makeLookupKeys( keys ) );
   EXPECT_EQ( 1U, keys.size() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that makeLookupKeys works correctly if mDIDLen is 2
///
/// Expected result: makeLookupKeys returns DIA_SUCCESS
TEST_F( dia_UTServiceHandlerUDS, makeLookupKeysDIDLen2 )
{
   myServiceHandlerUDS     serviceHandlerUDS( "MyTestHandler", uint8_t( 0x01U ), uint16_t( 0x02U ) );
   std::vector<LookupKey*> keys {};

   serviceHandlerUDS.mock_setDidLen( 2U );
   EXPECT_EQ( DIA_SUCCESS, serviceHandlerUDS.makeLookupKeys( keys ) );
   EXPECT_EQ( 1U, keys.size() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Increase code coverage for function vSendPositiveResponseBeforeProcessing by going into the branch
///    where f_length < f_dataToAppend_p->size()
TEST_F( dia_UTServiceHandlerUDS, vSendPositiveResponseBeforeProcessing )
{
   myServiceHandlerUDS serviceHandlerUDS( "MyTestHandler", uint8_t( 0x01U ), uint16_t( 0x02U ) );

   serviceHandlerUDS.setEngine( mMockEngineServer );

   std::vector<uint8_t> data { 0x01U, 0x02U, 0x03U, 0x04U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   msg_sp->setPropertyUInt64( "MaximumMessageLength", 3 );
   MockMessageBufferUDSWithMockedPosNegResp* messageBufferUds_p { new MockMessageBufferUDSWithMockedPosNegResp( msg_sp ) };

   EXPECT_CALL( mMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( messageBufferUds_p ) );
   EXPECT_CALL( *messageBufferUds_p, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( *messageBufferUds_p, vSetNegResp( _ ) ).Times( 0 );
   serviceHandlerUDS.mock_vSendPositiveResponseBeforeProcessing( 3U, data );

// cleanup
   delete messageBufferUds_p;
   messageBufferUds_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Increase code coverage for function vSendPositiveResponse by going into the branch
///    where f_length < f_dataToAppend_p->size()
TEST_F( dia_UTServiceHandlerUDS, vSendPositiveResponse )
{
   myServiceHandlerUDS serviceHandlerUDS( "MyTestHandler", uint8_t( 0x01U ), uint16_t( 0x02U ) );

   serviceHandlerUDS.setEngine( mMockEngineServer );

   std::vector<uint8_t> data { 0x01U, 0x02U, 0x03U, 0x04U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   msg_sp->setPropertyUInt64( "MaximumMessageLength", 3 );
   MockMessageBufferUDSWithMockedPosNegResp* messageBufferUds_p { new MockMessageBufferUDSWithMockedPosNegResp( msg_sp ) };

   EXPECT_CALL( mMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( messageBufferUds_p ) );
   EXPECT_CALL( *messageBufferUds_p, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( *messageBufferUds_p, vSetNegResp( _ ) ).Times( 0 );
   serviceHandlerUDS.mock_vSendPositiveResponse( 3U, &data );

// cleanup
   delete messageBufferUds_p;
   messageBufferUds_p = nullptr;
}

// ----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
