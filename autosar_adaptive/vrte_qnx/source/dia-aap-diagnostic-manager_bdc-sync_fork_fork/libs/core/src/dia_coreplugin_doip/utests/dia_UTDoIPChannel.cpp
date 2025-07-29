/*!
 * \file
 *
 * \brief      UT for DoIPChannel Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_DoIP.h>
#include <dia_CommChannelDoIP.h>
#include "doipserver/utests/dia_UTbasicSetup.h"
#include "doipserver/DoIP_IThread.h"
#include <dia_MockDoIP.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

// C++ standard library headers
#include <map>
#include <memory>


namespace dia {

namespace doip {

class DoIPChannel_UT
   : public ::testing::Test,
     public BasicSetup
{
public:
   DoIPChannel_UT()
   {
   }

   ~DoIPChannel_UT()
   {
   }

   virtual void SetUp();
   virtual void TearDown();

   static bool fake_bChannel_TransmitTest32BitArray( DoIP_Channel* /*f_channel_p*/, std::shared_ptr<ukernel::Message> f_msgTx )
   {
      DIA_TR_SCOPE();

      s_result_fake_bChannel_Transmit_Test32BitArray = false;
      uint32_t u32Len { 0U };

      if( ( nullptr != f_msgTx ) && ( nullptr != f_msgTx->getData() ) )
      {
         u32Len = static_cast<uint32_t>( f_msgTx->getData()->size() );
      }

      DIA_TR_INF( "u32Len = %u", u32Len );

      if( s_testArraySize == u32Len )
      {
         DIA_TR_INF( "au8Data[testArraySize -1U ] = 0x%02X", f_msgTx->getData()->data()[s_testArraySize - 1U] );

         if( s_testBytePattern == f_msgTx->getData()->data()[s_testArraySize - 1U] )
         {
            s_result_fake_bChannel_Transmit_Test32BitArray = true;
         }
      }

      return s_result_fake_bChannel_Transmit_Test32BitArray;
   }

public:
   DoIPChannel*             m_testObj_p { nullptr };
   IDoIPChannelListenerMock m_listenerMock;
   Mock_DoIP_Connection*    m_conn_p { nullptr };

   static const uint8_t  s_testBytePattern;
   static const uint32_t s_testArraySize;
   static bool           s_result_fake_bChannel_Transmit_Test32BitArray;
};

uint8_t const  DoIPChannel_UT::s_testBytePattern { 0x55U };
uint32_t const DoIPChannel_UT::s_testArraySize { std::numeric_limits<uint16_t>::max() + 10U };
bool           DoIPChannel_UT::s_result_fake_bChannel_Transmit_Test32BitArray { false };

void DoIPChannel_UT::SetUp()
{
   BasicSetup::init();
   DoIPLocalCfg localCfg;

   localCfg.portNumber                           = m_port;
   localCfg.localTargetSA                        = m_targetAddress;
   localCfg.m_bUseGIDVINStatusByte               = false;
   localCfg.m_bUseOemSpecificRoutingActRespBytes = true;
   localCfg.aliveCheckResponseTimeout            = m_aliveCheckResponseTimeout;
   localCfg.generalInactivityTime                = m_generalInactivityTime;
   localCfg.initialInactivityTime                = m_initialInactivityTime;
   localCfg.initialVehicleAnnouncementTime       = m_initialVehicleAnnouncementTime;
   localCfg.vehicleAnnouncementInterval          = m_vehicleAnnouncementInterval;
   localCfg.vehicle_Announcement_Repetition      = m_vehicleAnnouncementRepetition;
   localCfg.tcpBufferSize                        = m_tcpBufferSize;
   localCfg.tcpMaxMessageSize                    = m_tcpMaxMessageSize;
   localCfg.udpBufferSize                        = m_udpBufferSize;

   EXPECT_CALL( m_factory, createThread( m_tcpRcvThreadName ) ).WillOnce(
      ::testing::Return( m_tcpRcvThread_p ) );

   m_ethernetBus_p = new Mock_tclEthernetBus( m_busNumber, m_ethDeviceName );
   m_protocol_p    = new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, localCfg );
   m_conn_p        = new Mock_DoIP_Connection( m_factory, *m_protocol_p, m_socket_p );
   m_testObj_p     = new DoIPChannel( *m_conn_p, m_targetAddress, m_listenerMock );
}

void DoIPChannel_UT::TearDown()
{
   delete m_testObj_p;
   m_testObj_p = nullptr;
   delete m_conn_p;
   m_conn_p = nullptr;
   BasicSetup::deinit();
}

/// Description:
///    Test isFunctionalTA of class DoIPChannel for positive scenario.
///
/// Expected result:
///    Verify that function returns true.
TEST_F( DoIPChannel_UT, isFunctionalTA_true )
{
   DoIPChannel* testObj { new DoIPChannel( *m_conn_p, 0xE001, m_listenerMock ) };

   ASSERT_TRUE( testObj->isFunctionalTA() );
   delete testObj;
   testObj = nullptr;
}

/// Description:
///    Test isFunctionalTA of class DoIPChannel for negative scenario where TargetAddress lesser than the specified range.
///
/// Expected result:
///    Verify that function returns false.
TEST_F( DoIPChannel_UT, isFunctionalTA_false )
{
   DoIPChannel* testObj { new DoIPChannel( *m_conn_p, 0xDFFF, m_listenerMock ) };

   ASSERT_FALSE( testObj->isFunctionalTA() );
   delete testObj;
   testObj = nullptr;
}

/// Description:
///    Test isFunctionalTA of class DoIPChannel for negative scenario where TargetAddress greater than the specified range.
///
/// Expected result:
///    Verify that function returns false.
TEST_F( DoIPChannel_UT, isFunctionalTA_false1 )
{
   DoIPChannel* testObj { new DoIPChannel( *m_conn_p, 0xF000, m_listenerMock ) };

   ASSERT_FALSE( testObj->isFunctionalTA() );
   delete testObj;
   testObj = nullptr;
}

/// Description:
///    Test isPhysicalTA of class DoIPChannel for negative scenario where TargetAddress is within range.
///
/// Expected result:
///    Verify that function returns false.
TEST_F( DoIPChannel_UT, isPhysicalTA_true )
{
   DoIPChannel* testObj { new DoIPChannel( *m_conn_p, 0xE001, m_listenerMock ) };

   ASSERT_FALSE( testObj->isPhysicalTA() );
   delete testObj;
   testObj = nullptr;
}

/// Description:
///    Test isPhysicalTA of class DoIPChannel for negative scenario where TargetAddress is out of range.
///
/// Expected result:
///    Verify that function returns true.
TEST_F( DoIPChannel_UT, isPhysicalTA_false )
{
   DoIPChannel* testObj { new DoIPChannel( *m_conn_p, 0xDFFF, m_listenerMock ) };

   ASSERT_TRUE( testObj->isPhysicalTA() );
   delete testObj;
   testObj = nullptr;
}

/// Description:
///    Test vTraceStackDump of class DoIPChannel.
///
/// Expected result:
///    Nothing to verify
TEST_F( DoIPChannel_UT, vTraceStackDump )
{
   m_testObj_p->vTraceStackDump();
}

/// Description:
///    Test onDiagnosisResponse of class DoIPChannel.
///
/// Expected result:
///    Verify the expected calls.
TEST_F( DoIPChannel_UT, onDiagnosisResponse )
{
   std::vector<uint8_t>              messageBuffer { 1U, 2U, 3U, 4U };
   std::shared_ptr<ukernel::Message> msgTx { std::make_shared<ukernel::Message>() };

   msgTx->assignData( std::make_shared<std::vector<uint8_t>>( messageBuffer ) );
   msgTx->setPropertyUInt64( static_cast<std::string>( "TesterAddress" ), m_testerAddress );
   msgTx->setPropertyUInt64( static_cast<std::string>( "TargetAddress" ), m_targetAddress );

   EXPECT_CALL( *m_conn_p, bChannel_Transmit( m_testObj_p, msgTx ) ).WillOnce(
      ::testing::Return( true ) );
   m_testObj_p->onDiagnosisResponse( msgTx );
}

// This test is used to check if values > 16 bit are processed correctly, i.e. no u16 cast in the call stack
TEST_F( DoIPChannel_UT, onDiagnosisResponseTest32BitArray )
{
   auto data { std::make_shared<std::vector<uint8_t>>( DoIPChannel_UT::s_testArraySize, DoIPChannel_UT::s_testBytePattern ) };
   auto msgTx { std::make_shared<ukernel::Message>() };

   msgTx->assignData( data );
   msgTx->setPropertyUInt64( static_cast<std::string>( "TesterAddress" ), m_testerAddress );
   msgTx->setPropertyUInt64( static_cast<std::string>( "TargetAddress" ), m_targetAddress );

   EXPECT_CALL( *m_conn_p, bChannel_Transmit( m_testObj_p, msgTx ) ).WillOnce( testing::Invoke( DoIPChannel_UT::fake_bChannel_TransmitTest32BitArray ) );
   m_testObj_p->onDiagnosisResponse( msgTx );

   EXPECT_TRUE( s_result_fake_bChannel_Transmit_Test32BitArray );
}

/// Description:
///    Test rxStartOfReception of class DoIPChannel.
///
/// Expected result:
///    Verify value returned is valid.
TEST_F( DoIPChannel_UT, rxStartOfReception )
{
   uint32_t u32Len { 4U };

   EXPECT_CALL( m_listenerMock, rxStartOfReception( ::testing::_, u32Len ) ).WillOnce(
      ::testing::Return( 25U ) );
   ASSERT_EQ( 25U, m_testObj_p->rxStartOfReception( u32Len ) );
}

/// Description:
///    Test vRxIndication of class DoIPChannel.
///
/// Expected result:
///    Verify the expected calls.
TEST_F( DoIPChannel_UT, vRxIndication )
{
   uint32_t u32Len { 4U };
   uint8_t  au8Data[4] = { 1U, 2U, 3U, 4U };

   EXPECT_CALL( m_listenerMock, vRxIndication( ::testing::_, au8Data, u32Len ) );
   m_testObj_p->vRxIndication( au8Data, u32Len );
}

/// Description:
///    Test vTxConfirmation of class DoIPChannel.
///
/// Expected result:
///    Verify the expected calls.
TEST_F( DoIPChannel_UT, vTxConfirmation )
{
   EXPECT_CALL( m_listenerMock, vTxConfirmation( ::testing::_, true ) );
   m_testObj_p->vTxConfirmation( true );
}

/// Description:
///    Test vRxError of class DoIPChannel.
///
/// Expected result:
///    Verify the expected calls.
TEST_F( DoIPChannel_UT, vRxError )
{
   EXPECT_CALL( m_listenerMock, vRxError( ::testing::_, 0x00U ) );
   m_testObj_p->vRxError( 0x00U );
}

} // namespace doip

} // namespace dia
