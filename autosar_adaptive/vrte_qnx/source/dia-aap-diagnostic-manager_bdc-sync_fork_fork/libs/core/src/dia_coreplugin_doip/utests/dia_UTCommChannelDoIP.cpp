/*!
 * \file
 *
 * \brief      Unittest for dia_CommChannelDoIP
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_core.h>
#include "gtest/gtest.h"

#define protected   public
#define private     public
#include "dia_CommChannelDoIP.h"
#undef private
#undef protected
#include "dia_MockCommChannelDoIP.h"
#include "dia_ConfigurationManager.h"
#include "../doipserver/utests/dia_UTbasicSetup.h"
#include "../doipserver/utests/mocks/mock_DoIP_Factory.h"
#include "dia_MockSetCoreAffinity.h"
#include "dia_Profiler.h"

#define UNUSED( x )   (void) ( x )

namespace dia {

namespace doip {

class DoipChannelCreator_UT
   : public ::testing::Test,
     public BasicSetup
{
protected:
   void SetUp() override
   {
      BasicSetup::init();
      m_pCommChannelDoIP = doip::getInstanceOfCommChannelDoIP();
   }

   void TearDown() override
   {
      BasicSetup::deinit();
      doip::releaseInstanceOfCommChannelDoIP();
      m_pCommChannelDoIP = nullptr;
   }

   CommChannelDoIP* m_pCommChannelDoIP { nullptr };
};

/// Description:
///    Coverage for createChannel()
///
/// Expected result:
///    Should increase code coverage
TEST_F( DoipChannelCreator_UT, createChannel )
{
   DoIPChannelFactory*             pDoIPChannelFactory { new DoIPChannelFactory() };
   DoipChannelCreator*             pDoIPChannelCreator { new DoipChannelCreator() };
   const DoIPChannelCreationParams DoIPChannelCreationParams_obj { *m_connection_p, DOIP_LOCAL, m_localCfg.busNumber, 0xA, 0xB, 0, 0 };

   pDoIPChannelFactory->registerCreator( pDoIPChannelCreator );
   ASSERT_NE( nullptr, pDoIPChannelFactory->createChannel( DoIPChannelCreationParams_obj ) );

   // delete pDoIPChannelCreator;
   pDoIPChannelCreator = nullptr;
   delete pDoIPChannelFactory;
   pDoIPChannelFactory = nullptr;
}

/// Description:
///    Coverage for createChannel()
///
/// Expected result:
///    Should increase code coverage
TEST_F( DoipChannelCreator_UT, createChannel_PhysicalTA_is_False )
{
   DoIPChannelFactory*             pDoIPChannelFactory { new DoIPChannelFactory() };
   DoipChannelCreator*             pDoIPChannelCreator { new DoipChannelCreator() };
   const DoIPChannelCreationParams DoIPChannelCreationParams_obj { *m_connection_p, DOIP_LOCAL, m_localCfg.busNumber, 0xA, 0xE001, 0, 0 };

   pDoIPChannelFactory->registerCreator( pDoIPChannelCreator );
   ASSERT_NE( nullptr, pDoIPChannelFactory->createChannel( DoIPChannelCreationParams_obj ) );

   // delete pDoIPChannelCreator;
   pDoIPChannelCreator = nullptr;
   delete pDoIPChannelFactory;
   pDoIPChannelFactory = nullptr;
}

/// Description:
///    Coverage for createChannel()
///
/// Expected result:
///    Should increase code coverage
TEST_F( DoipChannelCreator_UT, createChannel_CommChannelDoIP_is_nullptr )
{
   DoIPChannelFactory*             pDoIPChannelFactory { new DoIPChannelFactory() };
   DoipChannelCreator*             pDoIPChannelCreator { new DoipChannelCreator() };
   const DoIPChannelCreationParams DoIPChannelCreationParams_obj { *m_connection_p, DOIP_LOCAL, m_localCfg.busNumber, 0xA, 0xB, 0, 0 };

   pDoIPChannelFactory->registerCreator( pDoIPChannelCreator );

   MockCommChannelDoIP::m_setCommChannelDoIPInstanceNullptr = true;
   ASSERT_EQ( nullptr, pDoIPChannelFactory->createChannel( DoIPChannelCreationParams_obj ) );
   MockCommChannelDoIP::m_setCommChannelDoIPInstanceNullptr = false;

   // delete pDoIPChannelCreator;
   pDoIPChannelCreator = nullptr;
   delete pDoIPChannelFactory;
   pDoIPChannelFactory = nullptr;
}

class CommChannelDoIP_UT
   : public ::testing::Test,
     public BasicSetup
{
protected:
   CommChannelDoIP* m_pCommChannelDoIP { nullptr };

   void SetUp() override
   {
      BasicSetup::init();
      m_busNumber                                = 0x0A;
      m_localCfg.portNumber                      = m_port;
      m_localCfg.localTargetSA                   = m_targetAddress;
      m_localCfg.aliveCheckResponseTimeout       = m_aliveCheckResponseTimeout;
      m_localCfg.generalInactivityTime           = m_generalInactivityTime;
      m_localCfg.initialInactivityTime           = m_initialInactivityTime;
      m_localCfg.initialVehicleAnnouncementTime  = m_initialVehicleAnnouncementTime;
      m_localCfg.vehicleAnnouncementInterval     = m_vehicleAnnouncementInterval;
      m_localCfg.vehicle_Announcement_Repetition = m_vehicleAnnouncementRepetition;
      m_localCfg.tcpBufferSize                   = m_tcpBufferSize;
      m_localCfg.tcpMaxMessageSize               = m_tcpMaxMessageSize;
      m_localCfg.udpBufferSize                   = m_udpBufferSize;

      m_pCommChannelDoIP = doip::getInstanceOfCommChannelDoIP();

      ASSERT_EQ( DIA_SUCCESS, dia::setCoreAffinitySingleCore() );
   }

   void TearDown() override
   {
      BasicSetup::deinit();
      doip::releaseInstanceOfCommChannelDoIP();
      m_pCommChannelDoIP = nullptr;
   }
};

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( CommChannelDoIP_UT, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   m_pCommChannelDoIP->getInstance();
   (void) m_pCommChannelDoIP->getSyncObj();
   m_pCommChannelDoIP->deleteInstance();
   // second call to check behavior with mpInstance being a nullptr
   m_pCommChannelDoIP->deleteInstance();
}

/// Description:
///    Coverage of disconnect().
///
/// Expected result:
///    This test case for the coverage of the disconnect. As this is void function and m_Sender is private variable, this test case is only for
///    coverage and nothing to be validated
TEST_F( CommChannelDoIP_UT, disconnect )
{
   ASSERT_NE( nullptr, m_pCommChannelDoIP );
   // As this function always return SUCCESS, this test case is only for coverage and nothing to be validated.
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->disconnect( 0x1234U ) );
}

/// Description:
///    Coverage of connect().
///
/// Expected result:
///    This test case for the coverage of the connect. As this is void function and function always returns success, this test case is only for
///    coverage and nothing to be validated
TEST_F( CommChannelDoIP_UT, connect )
{
   ASSERT_NE( nullptr, m_pCommChannelDoIP );
   // As this function always return SUCCESS, this test case is only for coverage and nothing to be validated.
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->connect( 0x1234U ) );
}

/// Description:
///    Coverage of connect().
///
/// Expected result:
///    This test case for the coverage of the connect. As this is void function and function always returns success,
///    this test case is only for coverage and nothing to be validated
TEST_F( CommChannelDoIP_UT, connect_CbFunctions )
{
   ASSERT_NE( nullptr, m_pCommChannelDoIP );
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->connect( 0x1234U, nullptr, nullptr, nullptr ) );
}

/// Description:
///    Coverage of registerCallbackNotification().
///
/// Expected result:
///    This test case for the coverage of the registerCallbackNotification. As this is void function and function always returns success,
///    this test case is only for coverage and nothing to be validated
TEST_F( CommChannelDoIP_UT, registerCallbackNotification )
{
   ASSERT_NE( nullptr, m_pCommChannelDoIP );
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->registerCallbackNotification( 0x1234U, nullptr ) );
}

/// Description:
///    Coverage of registerCallbackRxIndication().
///
/// Expected result:
///    This test case for the coverage of the registerCallbackRxIndication. As this is void function and function always returns success,
///    this test case is only for coverage and nothing to be validated
TEST_F( CommChannelDoIP_UT, registerCallbackRxIndication )
{
   ASSERT_NE( nullptr, m_pCommChannelDoIP );
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->registerCallbackRxIndication( 0x1234U, nullptr ) );
}

/// Description:
///    Coverage of sendAsync( UID /*f_uid*/, std::shared_ptr<ukernel::Message> /*f_msgTx_sp*/, CbFuncAck /*f_msgAck*/ ).
///
/// Expected result:
///    This test case for the coverage of the sendAsync. As this is void function and function always returns success,
///    this test case is only for coverage and nothing to be validated
TEST_F( CommChannelDoIP_UT, sendAsync )
{
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   // TX confirmation callback
   std::function<tDiaResult ( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress )>
   cbFuncTxAck = []( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress )
                 {
                    UNUSED( msgAck );
                    UNUSED( testerAddress );

                    return ack;
                 };

   ASSERT_NE( nullptr, cbFuncTxAck );

   // MsgTx Null
   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendAsync( 0x1234U, nullptr, nullptr ) );

   // MsgTx not null
   std::vector<uint8_t> data = { 0x22U, 0x02U, 0x03U };
   auto                 msg  = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   // Tester address is missing
   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendAsync( 0x1234U, msg, nullptr ) );

   // Tester address not missing
   msg->setPropertyUInt64( "TesterAddress", m_targetAddress );
   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendAsync( 0x1234U, msg, nullptr ) );

   // Message is internal
   msg->setInternal( true );
   // no callback function Tx Ack
   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendAsync( 0x1234U, msg, nullptr ) );
   // with callback function Tx Ack
   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendAsync( 0x1234U, msg, cbFuncTxAck ) );

   // Message is not internal
   msg->setInternal( false );

   // No cbNotification
   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendAsync( 0x1234U, msg, nullptr ) );

   // Register cbNotification
   std::function<tDiaResult ( const udd::udd_IDriver::eNotification info, uint16_t testerAddress, std::shared_ptr<ukernel::Message> msg )> cbFunction =
      []( const udd::udd_IDriver::eNotification info, uint16_t testerAddress, std::shared_ptr<ukernel::Message> msg )
      {
         UNUSED( info );
         UNUSED( testerAddress );
         UNUSED( msg );

         return DIA_SUCCESS;
      };

   ASSERT_NE( nullptr, cbFunction );
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->registerCallbackNotification( 0x1234U, cbFunction ) );

   // Suppress response true
   msg->setPropertyBool( "SuppressResponse", true );
   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendAsync( 0x1234U, msg, nullptr ) );

   // Suppress response false
   msg->setPropertyBool( "SuppressResponse", false );

   // SenderMap empty
   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendAsync( 0x1234U, msg, nullptr ) );

   // SenderMap not empty
   MockIDoIPSender DoIPSenderObj;
   uint16_t        u16TesterAddress { 0x767U };

   m_pCommChannelDoIP->setSender( &DoIPSenderObj, u16TesterAddress );
   msg->setPropertyUInt64( "TesterAddress", u16TesterAddress );
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->sendAsync( 0x1234U, msg, nullptr ) );

   msg->setPropertyBool( "CanceledRequest", true );
   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendAsync( 0x1234U, msg, nullptr ) );
}

///@if DIA_TEST_CASES
///@verbatim embed:rst:leading-slashes
///.. test_spec:: CommChannelDoIP_UT::sendAsync_suppressResponseOnCancelling
///    :id: TS_UT_CommChannelDoIP_UT_sendAsync_suppressResponseOnCancelling
///    :status: accepted
///    :tests: SWS_DM_00279, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Diagnostic Server instance shall skip sending any response
///
///    Procedure
///    ~~~~~~~~~
///
///    Set the UDS is canceled.
///    Execute the UDS responding with sendAsync.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check if not calling pSender->onDiagnosisResponse.
///
///    Test Steps
///    ----------
///
///    1. Verify if not calling pSender->onDiagnosisResponse
///
///        **Expected Result:**
///        pSender->onDiagnosisResponse is not called
///@endverbatim
///@endif
TEST_F( CommChannelDoIP_UT, sendAsync_suppressResponseOnCancelling )
{
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   // Setup parameter
   std::function<tDiaResult ( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress )>
   cbFuncTxAck = []( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress )
                 {
                    UNUSED( msgAck );
                    UNUSED( testerAddress );

                    return ack;
                 };

   ASSERT_NE( nullptr, cbFuncTxAck );

   // Setup Messge
   std::vector<uint8_t> data = { 0x22U, 0x02U, 0x03U };
   auto                 msg  = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   msg->setPropertyUInt64( "TesterAddress", m_targetAddress );
   // not set msg->setPropertyBool( "SuppressResponse", false );
   msg->setPropertyBool( "CanceledRequest", true );

   // Setup Sender
   MockIDoIPSender DoIPSenderObj;
   uint16_t        u16TesterAddress { 0x767U };

   DoIPSenderObj.m_messageLength = 0U;

   m_pCommChannelDoIP->setSender( &DoIPSenderObj, u16TesterAddress );
   msg->setPropertyUInt64( "TesterAddress", u16TesterAddress );

   // Execute sendAsync (skip pSender->onDiagnosisResponse calll == DIA_FAILED)
   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendAsync( 0x1234U, msg, cbFuncTxAck ) );

   // Verify if the pSender->onDiagnosisResponse not called
   EXPECT_EQ( 0U, DoIPSenderObj.m_messageLength );
}

///@if DIA_TEST_CASES
///@verbatim embed:rst:leading-slashes
///.. test_spec:: CommChannelDoIP_UT::sendAsync_notSuppressResponseOnCancelling
///    :id: TS_UT_CommChannelDoIP_UT_sendAsync_notSuppressResponseOnCancelling
///    :status: accepted
///    :tests: SWS_DM_00280, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Diagnostic Server instance shall not skip sending response
///
///    Procedure
///    ~~~~~~~~~
///
///    Set the UDS is not canceled.
///    Execute the UDS responding with sendAsync.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check if calling pSender->onDiagnosisResponse.
///
///    Test Steps
///    ----------
///
///    1. Verify if calling pSender->onDiagnosisResponse
///
///        **Expected Result:**
///        pSender->onDiagnosisResponse is called
///@endverbatim
///@endif
TEST_F( CommChannelDoIP_UT, sendAsync_notSuppressResponseOnCancelling )
{
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   // Setup parameter
   std::function<tDiaResult ( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress )>
   cbFuncTxAck = []( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress )
                 {
                    UNUSED( msgAck );
                    UNUSED( testerAddress );

                    return ack;
                 };

   ASSERT_NE( nullptr, cbFuncTxAck );

   // Setup Messge
   std::vector<uint8_t> data = { 0x22U, 0x02U, 0x03U };
   auto                 msg  = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   msg->setPropertyUInt64( "TesterAddress", m_targetAddress );
   // not set msg->setPropertyBool( "SuppressResponse", false );
   // not set msg->setPropertyBool( "CanceledRequest", false );

   // Setup Sender
   MockIDoIPSender DoIPSenderObj;
   uint16_t        u16TesterAddress { 0x767U };

   DoIPSenderObj.m_messageLength = 0U;

   m_pCommChannelDoIP->setSender( &DoIPSenderObj, u16TesterAddress );
   msg->setPropertyUInt64( "TesterAddress", u16TesterAddress );

   // Execute sendAsync
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->sendAsync( 0x1234U, msg, cbFuncTxAck ) );

   // Verify if the pSender->onDiagnosisResponse called
   EXPECT_EQ( msg->getData()->size(), DoIPSenderObj.m_messageLength );
}

/// Description:
///    Coverage of sendAsync( UID /*f_uid*/, std::shared_ptr<ukernel::Message> /*f_msgTx_sp*/, CbFuncAck /*f_msgAck*/ ).
///
/// Expected result:
///    This test case for the coverage of the sendAsync, and calls sendInternalResponse().
TEST_F( CommChannelDoIP_UT, sendAsync_callingSendInternalResponse_True )
{
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   // Set the data so that the data size is over 0xFF for coverage of sendInternalResponse()
   std::vector<uint8_t> data( 0x10000U, 0x1U );
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );
   msg->setPropertyBool( "CallingSendInternalResponse", true );

   // SenderMap not empty
   MockIDoIPSender DoIPSenderObj;
   uint16_t        u16TesterAddress { 0x0747U };

   m_pCommChannelDoIP->setSender( &DoIPSenderObj, u16TesterAddress );
   msg->setPropertyUInt64( "TesterAddress", u16TesterAddress );

   // Tester address not missing
   msg->setPropertyUInt64( "TesterAddress", m_targetAddress );
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->sendAsync( m_targetAddress, msg, nullptr ) );
}

/// Description:
///    Coverage of sendAsync( UID /*f_uid*/, std::shared_ptr<ukernel::Message> /*f_msgTx_sp*/, CbFuncAck /*f_msgAck*/ ).
///
/// Expected result:
///    This test case verifies to return DIA_FAILED due to pSender is nullptr.
TEST_F( CommChannelDoIP_UT, sendAsync_pSender_is_nullptr )
{
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   uint16_t u16TesterAddress { 0x0747U };

   // MsgTx not null
   std::vector<uint8_t> data = { 0x22U, 0x02U, 0x03U };
   auto                 msg  = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );
   msg->setPropertyUInt64( "TesterAddress", u16TesterAddress );

   // SenderMap not empty but nullptr
   m_pCommChannelDoIP->setSender( nullptr, u16TesterAddress );

   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendAsync( u16TesterAddress, msg, nullptr ) );
}

/// Description:
///    Testing of rxStartOfReception().
///
/// Expected result:
///    This test case for the coverage of the rxStartOfReception. This function return the passed length as it is and hence returned length is
///    validated.
TEST_F( CommChannelDoIP_UT, rxStartOfReception )
{
   IDoIPChannelListenerMock listenerObj;
   Mock_DoIP_Protocol*      protocol_p { new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );

   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* connection_p { new Mock_DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );
   DoIPChannelMock* channel_p { new DoIPChannelMock( *connection_p, 0xE000U, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   // This is a void function and hence if isPhysicalTA() returns false then nothing can be validated.
   uint32_t length { m_pCommChannelDoIP->rxStartOfReception( *channel_p, 25U ) };

   EXPECT_EQ( 25U, length );

   auto cbFuncStartOfReceptionSuccess { [](std::shared_ptr<ukernel::Message> /*f_msgRx_sp*/, size_t /*f_length*/) -> tDiaResult
                                        {
                                           DIA_TR_LAMBDA_INF( "Calling cbFuncStartOfReceptionSuccess" );

                                           return DIA_SUCCESS;
                                        } };

   m_pCommChannelDoIP->connect( 1, cbFuncStartOfReceptionSuccess, nullptr, nullptr );
   m_pCommChannelDoIP->rxStartOfReception( *channel_p, 25U );

   auto cbFuncStartOfReceptionFailed { [](std::shared_ptr<ukernel::Message> /*f_msgRx_sp*/, size_t /*f_length*/) -> tDiaResult
                                       {
                                          DIA_TR_LAMBDA_INF( "Calling cbFuncStartOfReceptionFailed" );

                                          return DIA_FAILED;
                                       } };

   m_pCommChannelDoIP->connect( 1, cbFuncStartOfReceptionFailed, nullptr, nullptr );
   m_pCommChannelDoIP->rxStartOfReception( *channel_p, 25U );

   auto cbFuncStartOfReceptionResponsePending { [](std::shared_ptr<ukernel::Message> /*f_msgRx_sp*/, size_t /*f_length*/) -> tDiaResult
                                                {
                                                   DIA_TR_LAMBDA_INF( "Calling cbFuncStartOfReceptionResponsePending" );

                                                   return DIA_E_RESPONSE_PENDING;
                                                } };

   m_pCommChannelDoIP->connect( 1, cbFuncStartOfReceptionResponsePending, nullptr, nullptr );
   m_pCommChannelDoIP->rxStartOfReception( *channel_p, 25U );

   EXPECT_CALL( *connection_p, bRemove( channel_p ) ).WillOnce( ::testing::Return( true ) );
   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Testing of vRxIndication().
///
/// Expected result:
///    This test case for the coverage of the vRxIndication. This function generated UDS MessageBuffer and callback RxIndication function.
TEST_F( CommChannelDoIP_UT, vRxIndication )
{
   IDoIPChannelListenerMock listenerObj;
   Mock_DoIP_Protocol*      protocol_p { new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* connection_p { new Mock_DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );
   DoIPChannelMock* channel_p { new DoIPChannelMock( *connection_p, 0xE000U, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   uint8_t data[] { 0x01u, 0x02u, 0x03u };

   // no callback registered
   m_pCommChannelDoIP->vRxIndication( *channel_p, data, 0x03U );

   // register callback for success usecase
   std::function<tDiaResult ( std::shared_ptr<ukernel::Message> )> rxCbFunction_Success = []( std::shared_ptr<ukernel::Message> msg )
                                                                                          {
                                                                                             EXPECT_EQ( ukernel::getHashCodeFromString( "UDS" ), msg->getProtocolUID() );

                                                                                             return DIA_SUCCESS;
                                                                                          };

   ASSERT_NE( nullptr, rxCbFunction_Success );

   m_pCommChannelDoIP->registerCallbackRxIndication( 0x1234U, rxCbFunction_Success );
   m_pCommChannelDoIP->vRxIndication( *channel_p, data, 0x03U );

   // register callback for fail usecase
   std::function<tDiaResult ( std::shared_ptr<ukernel::Message> )> rxCbFunction_Fail = []( std::shared_ptr<ukernel::Message> msg )
                                                                                       {
                                                                                          UNUSED( msg );

                                                                                          return DIA_FAILED;
                                                                                       };

   ASSERT_NE( nullptr, rxCbFunction_Fail );

   m_pCommChannelDoIP->registerCallbackRxIndication( 0x1234U, rxCbFunction_Fail );
   m_pCommChannelDoIP->vRxIndication( *channel_p, data, 0x03U );

   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;
}

TEST_F( CommChannelDoIP_UT, vRxIndication_withMeasurementPoint )
{
   bool measuringActive { ukernel::Profiler::isActivated() };

   if( measuringActive )
   {
      ukernel::Profiler::deactivate();
   }
   else
   {
      ukernel::Profiler::activate();
   }

   IDoIPChannelListenerMock listenerObj;
   Mock_DoIP_Protocol*      protocol_p { new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* connection_p { new Mock_DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );
   DoIPChannelMock* channel_p { new DoIPChannelMock( *connection_p, 0xE000U, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   uint8_t data[] { 0x01U, 0x02U, 0x03U };

   // no callback registered
   m_pCommChannelDoIP->vRxIndication( *channel_p, data, 0x03U );

   // register callback for success usecase
   std::function<tDiaResult ( std::shared_ptr<ukernel::Message> )> rxCbFunction_Success { []( std::shared_ptr<ukernel::Message> msg )
                                                                                          {
                                                                                             EXPECT_EQ( ukernel::getHashCodeFromString( "UDS" ), msg->getProtocolUID() );

                                                                                             return DIA_SUCCESS;
                                                                                          } };

   ASSERT_NE( nullptr, rxCbFunction_Success );

   m_pCommChannelDoIP->registerCallbackRxIndication( 0x1234U, rxCbFunction_Success );
   m_pCommChannelDoIP->vRxIndication( *channel_p, data, 0x03U );

   // register callback for fail usecase
   std::function<tDiaResult ( std::shared_ptr<ukernel::Message> )> rxCbFunction_Fail { []( std::shared_ptr<ukernel::Message> msg )
                                                                                       {
                                                                                          UNUSED( msg );

                                                                                          return DIA_FAILED;
                                                                                       } };

   ASSERT_NE( nullptr, rxCbFunction_Fail );

   m_pCommChannelDoIP->registerCallbackRxIndication( 0x1234U, rxCbFunction_Fail );
   m_pCommChannelDoIP->vRxIndication( *channel_p, data, 0x03U );

   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;

   // set to original values
   if( measuringActive )
   {
      ukernel::Profiler::activate();
   }
   else
   {
      ukernel::Profiler::deactivate();
   }
}

/// Description:
///    Testing of vRxIndication().
///
/// Expected result:
///    This test case for the coverage of the vRxIndication with not Functional TargetAddress.
TEST_F( CommChannelDoIP_UT, vRxIndication_FunctionalTA_is_False )
{
   IDoIPChannelListenerMock listenerObj;
   Mock_DoIP_Protocol*      protocol_p { new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* connection_p { new Mock_DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );
   // TargetAddress is not Functional
   DoIPChannelMock* channel_p { new DoIPChannelMock( *connection_p, 0xFFFFU, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   uint8_t data[] { 0x01U, 0x02U, 0x03U };

   // no callback registered
   m_pCommChannelDoIP->vRxIndication( *channel_p, data, 0x03U );

   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Testing of vRxIndication().
///
/// Expected result:
///    This test case for the coverage of the vRxIndication. This function generated UDS MessageBuffer and callback RxIndication function.
///    This test case for the coverage of the DoIP_Connection::u8GetTesterPriority.
TEST_F( CommChannelDoIP_UT, vRxIndication_with_rActiveTesterCfg_isValid )
{
   IDoIPChannelListenerMock listenerObj;
   Mock_DoIP_Protocol*      protocol_p { new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );

   Mock_DoIP_Connection* connection_p { new Mock_DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );

   uint16_t        testerAddress { 0xE001U };
   DoIP_TesterCfg* testerConfig_p { protocol_p->poAddTesterCfg( testerAddress, 0x05U, 10U ) };

   ASSERT_NE( nullptr, testerConfig_p );

   connection_p->m_activeTesterCfg = DoIP_ActiveTesterCfg( testerAddress, ( const DoIP_TesterCfg& ) *testerConfig_p, true );

   DoIPChannelMock* channel_p { new DoIPChannelMock( *connection_p, 0xE000U, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   uint8_t data[] { 0x01U, 0x02U, 0x03U };

   // no callback registered
   m_pCommChannelDoIP->vRxIndication( *channel_p, data, 0x03U );

   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Testing of vTxConfirmation().
///
/// Expected result:
///    This test case for the coverage of the vTxConfirmation. This function sends a TX confirmation to the callback function registered with
///    sendAsync.
TEST_F( CommChannelDoIP_UT, vTxConfirmation )
{
   MockIDoIPSender DoIPSenderObj;

   IDoIPChannelListenerMock listenerObj;
   Mock_DoIP_Protocol*      protocol_p { new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* connection_p { new Mock_DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );
   DoIPChannelMock* channel_p { new DoIPChannelMock( *connection_p, 0x767U, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   MockCommChannelDoIP* pMockCommChannelDoIP { (MockCommChannelDoIP*) UTgetInstanceOfCommChannelDoIP() };

   ASSERT_NE( nullptr, pMockCommChannelDoIP );

   // Internal response in progress TRUE
   pMockCommChannelDoIP->mock_setIsInternalResponseInProgress( true );
   pMockCommChannelDoIP->vTxConfirmation( *channel_p, true );
   EXPECT_FALSE( pMockCommChannelDoIP->mock_getIsInternalResponseInProgress() );

   // Internal reponse in progress FALSE
   // set a callback TX
   std::function<tDiaResult ( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress )>
   cbFunction = []( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress )
                {
                   UNUSED( msgAck );
                   UNUSED( testerAddress );

                   return ack;
                };

   ASSERT_NE( nullptr, cbFunction );

   pMockCommChannelDoIP->mock_setCallbackTXAck( cbFunction );
   pMockCommChannelDoIP->vTxConfirmation( *channel_p, true );
   EXPECT_EQ( nullptr, pMockCommChannelDoIP->mock_getCallbackTXAck() );

   pMockCommChannelDoIP->mock_setCallbackTXAck( cbFunction );
   pMockCommChannelDoIP->vTxConfirmation( *channel_p, false );
   EXPECT_EQ( nullptr, pMockCommChannelDoIP->mock_getCallbackTXAck() );

   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;

   UTreleaseInstanceOfCommChannelDoIP();
}

/// Description:
///    Testing of vTxConfirmation().
///
/// Expected result:
///    This test case for the coverage of the vTxConfirmation.
///    this test case is only for coverage and nothing to be validated
TEST_F( CommChannelDoIP_UT, vTxConfirmation_without_CallbackTXAck )
{
   MockIDoIPSender DoIPSenderObj;

   IDoIPChannelListenerMock listenerObj;
   Mock_DoIP_Protocol*      protocol_p { new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* connection_p { new Mock_DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );
   DoIPChannelMock* channel_p { new DoIPChannelMock( *connection_p, 0x767U, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   MockCommChannelDoIP* pMockCommChannelDoIP { (MockCommChannelDoIP*) UTgetInstanceOfCommChannelDoIP() };

   ASSERT_NE( nullptr, pMockCommChannelDoIP );

   // Internal response in progress FALSE
   pMockCommChannelDoIP->mock_setIsInternalResponseInProgress( false );
   pMockCommChannelDoIP->vTxConfirmation( *channel_p, true );
   EXPECT_FALSE( pMockCommChannelDoIP->mock_getIsInternalResponseInProgress() );

   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;

   UTreleaseInstanceOfCommChannelDoIP();
}

/// Description:
///    Testing of onDoipChnDestroy() when isPhysicalTA() returns false.
///
/// Expected result:
///    This test case for the coverage of the onDoipChnDestroy. isPhysicalTA() function will be invoked and it will be simulated to return false. As
///    this is void function nothing can be validated.
TEST_F( CommChannelDoIP_UT, onDoipChnDestroy1 )
{
   IDoIPChannelListenerMock listenerObj;
   Mock_DoIP_Protocol*      protocol_p { new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* connection_p { new Mock_DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );
   DoIPChannelMock* channel_p { new DoIPChannelMock( *connection_p, 0xE000U, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   // This is a void function and hence if isPhysicalTA() returns false then nothing can be validated.
   m_pCommChannelDoIP->onDoipChnDestroy( *channel_p );
   bool retVal { channel_p->isPhysicalTA() };

   EXPECT_EQ( 0xE000U, channel_p->cu16TargetAddress );
   EXPECT_FALSE( retVal );

   // EXPECT_CALL(listenerObj, onDoipChnDestroy(*channel_p)).WillOnce(::testing::Return(false));
   EXPECT_CALL( *connection_p, bRemove( channel_p ) ).WillOnce( ::testing::Return( true ) );
   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Testing of onDoipChnDestroy() when isPhysicalTA() returns true.
///
/// Expected result:
///    This test case for the coverage of the onDoipChnDestroy. isPhysicalTA() function will be invoked and it will be simulated to return true which
///    in turn will invoke internal function setDefaultSession(). As setDefaultSession() function uses all the local variables and is a void function
///    nothing can be validated.
TEST_F( CommChannelDoIP_UT, onDoipChnDestroy2 )
{
   IDoIPChannelListenerMock listenerObj;
   Mock_DoIP_Protocol*      protocol_p { new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* connection_p { new Mock_DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );
   DoIPChannelMock* channel_p { new DoIPChannelMock( *connection_p, 0xDFFFU, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   // Register cbNotification
   std::function<tDiaResult ( const udd::udd_IDriver::eNotification info, uint16_t testerAddress, std::shared_ptr<ukernel::Message> msg )> cbFunction =
      []( const udd::udd_IDriver::eNotification info, uint16_t testerAddress, std::shared_ptr<ukernel::Message> msg )
      {
         UNUSED( info );
         UNUSED( testerAddress );
         UNUSED( msg );

         return DIA_SUCCESS;
      };

   ASSERT_NE( nullptr, cbFunction );
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->registerCallbackNotification( 0x1234U, cbFunction ) );

   // Add a sender into SenderMap with tester address 0xDFFFU
   MockIDoIPSender DoIPSenderObj;

   m_pCommChannelDoIP->setSender( &DoIPSenderObj, 0xDFFFU );

   // This is a void function and hence if isPhysicalTA() returns false then nothing can be validated.
   m_pCommChannelDoIP->onDoipChnDestroy( *channel_p );

   bool retVal { channel_p->isPhysicalTA() };

   EXPECT_EQ( 0xDFFFU, channel_p->cu16TargetAddress );
   EXPECT_TRUE( retVal );

   // EXPECT_CALL(listenerObj, onDoipChnDestroy(*channel_p)).WillOnce(::testing::Return(false));
   EXPECT_CALL( *connection_p, bRemove( channel_p ) ).WillOnce( ::testing::Return( true ) );
   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Testing of onDoipChnDestroy() when isPhysicalTA() returns true and m_cbNotification is nullptr.
///
/// Expected result:
///    This test case for the coverage of the onDoipChnDestroy. isPhysicalTA() function will be invoked and it will be simulated to return true. As
///    this is void function nothing can be validated.
TEST_F( CommChannelDoIP_UT, onDoipChnDestroy_without_CallbackNotification )
{
   IDoIPChannelListenerMock listenerObj;
   Mock_DoIP_Protocol*      protocol_p { new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* connection_p { new Mock_DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );
   DoIPChannelMock* channel_p { new DoIPChannelMock( *connection_p, 0x767U, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   // for coverage set nullptr to m_cbNotification.
   m_pCommChannelDoIP->m_cbNotification = nullptr;

   m_pCommChannelDoIP->onDoipChnDestroy( *channel_p );
   bool retVal { channel_p->isPhysicalTA() };

   EXPECT_EQ( 0x767U, channel_p->cu16TargetAddress );
   EXPECT_TRUE( retVal );

   EXPECT_CALL( *connection_p, bRemove( channel_p ) ).WillOnce( ::testing::Return( true ) );
   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Testing of onDoipChnDestroy() when tester is registered to m_senderMap.
///
/// Expected result:
///    This test case for the coverage of the onDoipChnDestroy. Validate if m_senderMap[testerAddress] is nullptr.
///    As this is void function nothing can be validated.
TEST_F( CommChannelDoIP_UT, onDoipChnDestroy_with_IDoIPSender )
{
   IDoIPChannelListenerMock listenerObj;
   DoIP_Protocol*           protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );

   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   DoIP_Connection* connection_p { new DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );

   uint16_t testerAddress { 0xE001U };

   DoIP_TesterCfg* testerConfig_p { protocol_p->poAddTesterCfg( testerAddress, 0x05U, 10U ) };

   ASSERT_NE( nullptr, testerConfig_p );

   connection_p->m_activeTesterCfg = DoIP_ActiveTesterCfg( testerAddress, ( const DoIP_TesterCfg& ) *testerConfig_p, true );

   DoIPChannel* channel_p { new DoIPChannel( *connection_p, testerAddress, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   m_pCommChannelDoIP->setSender( channel_p, testerAddress );

   ASSERT_NE( nullptr, m_pCommChannelDoIP->m_senderMap[testerAddress] );

   m_pCommChannelDoIP->onDoipChnDestroy( *channel_p );

   ASSERT_EQ( nullptr, m_pCommChannelDoIP->m_senderMap[testerAddress] );
   EXPECT_EQ( testerAddress, channel_p->cu16TargetAddress );

   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Testing of onDoipChnDestroy() when tester is registered to m_senderMap but used for different connection
///
/// Expected result:
///    This test case for the coverage of the onDoipChnDestroy. Validate if m_senderMap[testerAddress] is not nullptr.
///    As this is void function nothing can be validated.
TEST_F( CommChannelDoIP_UT, onDoipChnDestroy_with_IDoIPSender_otherConnection )
{
   IDoIPChannelListenerMock listenerObj;
   DoIP_Protocol*           protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );

   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   DoIP_Connection* connection_p { new DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );

   uint16_t testerAddress { 0xE001U };

   DoIP_TesterCfg* testerConfig_p { protocol_p->poAddTesterCfg( testerAddress, 0x05U, 10U ) };

   ASSERT_NE( nullptr, testerConfig_p );

   connection_p->m_activeTesterCfg = DoIP_ActiveTesterCfg( testerAddress, ( const DoIP_TesterCfg& ) *testerConfig_p, true );

   DoIPChannel* channel_p { new DoIPChannel( *connection_p, testerAddress, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   // Add a sender into SenderMap with tester address
   MockIDoIPSender DoIPSenderObj;

   m_pCommChannelDoIP->setSender( &DoIPSenderObj, testerAddress );

   ASSERT_NE( nullptr, m_pCommChannelDoIP->m_senderMap[testerAddress] );

   m_pCommChannelDoIP->onDoipChnDestroy( *channel_p );

   ASSERT_NE( nullptr, m_pCommChannelDoIP->m_senderMap[testerAddress] );
   EXPECT_EQ( testerAddress, channel_p->cu16TargetAddress );

   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Testing of sendInternalResponse( std::shared_ptr<ukernel::Message> f_msgTx )
///      - f_msgTx == nullptr
///
/// Expected result:
///    This test case for the coverage of the sendAsync. This function sends an nullptr via sendInternalResponse.
TEST_F( CommChannelDoIP_UT, sendInternalResponseNullptr )
{
   // MsgTx not null
   std::shared_ptr<ukernel::Message> msg { nullptr };

   ASSERT_EQ( nullptr, msg );

   // TesterAddress missing
   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendInternalResponse( msg ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Testing of sendInternalResponse( std::shared_ptr<ukernel::Message> f_msgTx ).
///
/// Expected result:
///    This test case for the coverage of the sendAsync. This function sends an internal diagnosis response to the sender.
TEST_F( CommChannelDoIP_UT, sendInternalResponse )
{
   // MsgTx not null
   std::vector<uint8_t> data = { 0x22u, 0x02u, 0x03u };
   auto                 msg  = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   // TesterAddress missing
   m_pCommChannelDoIP->sendInternalResponse( msg );

   // TesterAddress present -- because Properties only support uint64_t
   // \todo: use ConfigurationTree
   uint64_t testerAddress { 0xDFFFU };

   msg->setPropertyUInt64( "TesterAddress", testerAddress );
   m_pCommChannelDoIP->sendInternalResponse( msg );

   // // NO DoIP Sender
   m_pCommChannelDoIP->sendInternalResponse( msg );

   // Add a DoIP Sender with wrong tester address
   MockIDoIPSender* pDoIPSenderObj { new MockIDoIPSender() };

   m_pCommChannelDoIP->setSender( pDoIPSenderObj, static_cast<uint16_t>( 0xFFFFU ) );
   m_pCommChannelDoIP->sendInternalResponse( msg );

   // Add a DoIP Sender with correct tester address
   m_pCommChannelDoIP->setSender( pDoIPSenderObj, static_cast<uint16_t>( testerAddress ) );
   m_pCommChannelDoIP->sendInternalResponse( msg );

   delete pDoIPSenderObj;
   pDoIPSenderObj = nullptr;
}

/// Description:
///    Testing of sendInternalResponse( std::shared_ptr<ukernel::Message> f_msgTx ).
///
/// Expected result:
///    This test case for the coverage of the sendAsync. This function sends an internal diagnosis response to the sender.
TEST_F( CommChannelDoIP_UT, sendInternalResponse_pSender_is_nullptr )
{
   uint16_t u16TesterAddress { 0x0747U };

   // MsgTx not null
   std::vector<uint8_t> data = { 0x22U, 0x02U, 0x03U };
   auto                 msg  = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );
   msg->setPropertyUInt64( "TesterAddress", u16TesterAddress );

   // SenderMap not empty but nullptr
   m_pCommChannelDoIP->setSender( nullptr, u16TesterAddress );

   EXPECT_EQ( DIA_FAILED, m_pCommChannelDoIP->sendInternalResponse( msg ) );
}

/// Description:
///    Testing of vRxError().
///
/// Expected result:
///    This test case for the coverage of the vRxError. This is a blank function and hence nothing can be validated.
TEST_F( CommChannelDoIP_UT, vRxError )
{
   IDoIPChannelListenerMock listenerObj;
   Mock_DoIP_Protocol*      protocol_p { new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* connection_p { new Mock_DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   ASSERT_NE( nullptr, connection_p );
   DoIPChannelMock* channel_p { new DoIPChannelMock( *connection_p, 0xE000U, listenerObj ) };

   ASSERT_NE( nullptr, channel_p );
   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   m_pCommChannelDoIP->vRxError( *channel_p, 0x01U );

   EXPECT_CALL( *connection_p, bRemove( channel_p ) ).WillOnce( ::testing::Return( true ) );
   delete channel_p;
   channel_p = nullptr;
   delete connection_p;
   connection_p = nullptr;
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Testing of setSender() .
///
/// Expected result:
///    Pointer of DoIPSender shall be updated in m_Sender.
TEST_F( CommChannelDoIP_UT, setSender )
{
   MockIDoIPSender DoIPSenderObj;

   ASSERT_NE( nullptr, m_pCommChannelDoIP );

   // Without sender
   EXPECT_FALSE( m_pCommChannelDoIP->isConnected( 0x767U ) );

   // With Sender
   m_pCommChannelDoIP->setSender( &DoIPSenderObj, 0x767U );
   EXPECT_TRUE( m_pCommChannelDoIP->isConnected( 0x767U ) );
}

/// Description:
///    Test successful execution of setup and tearDown
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( CommChannelDoIP_UT, setupTearDownSuccess )
{
   // CAUTION! SETUP CAN ONLY RUN ONCE SUCCESSFULLY FOR ALL TESTCASES.
   // IF YOU NEED THE SETUP FUNCTION IN ANOTHER TESTCASE (FOR EXAMPLE TO CREATE THE mpMsgQueue)
   // YOU HAVE TO MERGE IT INTO THIS TESTCASE
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->setup() );
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->setup() );    // check also double call of setup
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->tearDown() );
   EXPECT_EQ( DIA_SUCCESS, m_pCommChannelDoIP->tearDown() ); // check also double call of tearDown
}

} // namespace doip

} // namespace dia
