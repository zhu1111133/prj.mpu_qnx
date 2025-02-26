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
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include <map>
#include <memory>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <dia_DoIP.h>
#include <dia_CommChannelDoIP.h>
#include "doipserver/ut/ut_basicSetup.h"
#include "doipserver/DoIP_IThread.h"
#include <dia_MockDoIP.h>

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

   static bool fake_bChannel_TransmitTest32BitArray( DoIP_Channel* /*poChannel*/, uint8_t const au8Data[], uint32_t u32Len )
   {
      DIA_TR_SCOPE();

      s_result_fake_bChannel_Transmit_Test32BitArray = false;

      DIA_TR_INF( "u32Len = %u", u32Len );

      if( s_testArraySize == u32Len )
      {
         DIA_TR_INF( "au8Data[testArraySize -1U ] = 0x%02X", au8Data[s_testArraySize - 1U] );

         if( s_testBytePattern == au8Data[s_testArraySize - 1U] )
         {
            s_result_fake_bChannel_Transmit_Test32BitArray = true;
         }
      }

      return s_result_fake_bChannel_Transmit_Test32BitArray;
   }

public:
   DoIPChannel*             m_TestObj;
   IDoIPChannelListenerMock m_listenerMock;
   Mock_DoIP_Connection*    m_conn;

   static uint8_t const  s_testBytePattern { 0x55U };
   static uint32_t const s_testArraySize { std::numeric_limits<uint32_t>::max() };
   static bool           s_result_fake_bChannel_Transmit_Test32BitArray;
};

bool DoIPChannel_UT::s_result_fake_bChannel_Transmit_Test32BitArray { false };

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
   localCfg.tcpMaxRequestSize                    = m_tcpMaxRequestSize;
   localCfg.udpBufferSize                        = m_udpBufferSize;

   EXPECT_CALL( m_factory, createThread( m_tcpRcvThreadName ) ).WillOnce(
      ::testing::Return( m_tcpRcvThread_p ) );

   m_ethernetBus_p = new Mock_tclEthernetBus( m_busNumber, m_ethDeviceName );
   ASSERT_NE( nullptr, m_ethernetBus_p );
   m_protocol_p = new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, localCfg );
   ASSERT_NE( nullptr, m_protocol_p );
   m_conn = new Mock_DoIP_Connection( m_factory, *m_protocol_p, m_socket_p );
   ASSERT_NE( nullptr, m_conn );
   m_TestObj = new DoIPChannel( *m_conn, m_targetAddress, m_listenerMock );
   ASSERT_NE( nullptr, m_TestObj );
}

void DoIPChannel_UT::TearDown()
{
   delete m_TestObj;
   m_TestObj = nullptr;
   delete m_conn;
   m_conn = nullptr;
   BasicSetup::deinit();
}

/// Description:
///    Test isFunctionalTA of class DoIPChannel for positive scenario.
///
/// Expected result:
///    Verify that function returns true.
TEST_F( DoIPChannel_UT, isFunctionalTA_true )
{
   DoIPChannel* testObj = new DoIPChannel( *m_conn, 0xE001, m_listenerMock );

   ASSERT_NE( nullptr, testObj );
   ASSERT_EQ( true, testObj->isFunctionalTA() );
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
   DoIPChannel* testObj = new DoIPChannel( *m_conn, 0xDFFF, m_listenerMock );

   ASSERT_NE( nullptr, testObj );
   ASSERT_EQ( false, testObj->isFunctionalTA() );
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
   DoIPChannel* testObj = new DoIPChannel( *m_conn, 0xF000, m_listenerMock );

   ASSERT_NE( nullptr, testObj );
   ASSERT_EQ( false, testObj->isFunctionalTA() );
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
   DoIPChannel* testObj = new DoIPChannel( *m_conn, 0xE001, m_listenerMock );

   ASSERT_NE( nullptr, testObj );
   ASSERT_EQ( false, testObj->isPhysicalTA() );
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
   DoIPChannel* testObj = new DoIPChannel( *m_conn, 0xDFFF, m_listenerMock );

   ASSERT_NE( nullptr, testObj );
   ASSERT_EQ( true, testObj->isPhysicalTA() );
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
   m_TestObj->vTraceStackDump();
}

/// Description:
///    Test onDiagnosisResponse of class DoIPChannel.
///
/// Expected result:
///    Verify the expected calls.
TEST_F( DoIPChannel_UT, onDiagnosisResponse )
{
   const uint8_t messageBuffer[4U] = { 1U, 2U, 3U, 4U };
   uint32_t      messageLength { 4U };

   EXPECT_CALL( *m_conn, bChannel_Transmit( m_TestObj, messageBuffer, messageLength ) ).WillOnce(
      ::testing::Return( true ) );
   m_TestObj->onDiagnosisResponse( messageBuffer, messageLength );
}

TEST_F( DoIPChannel_UT, onDiagnosisResponseTest32BitArray )
{
   uint8_t* messageBuffer_p = new uint8_t[std::numeric_limits<uint32_t>::max()] {};
   uint32_t messageLength { std::numeric_limits<uint32_t>::max() };

   messageBuffer_p[std::numeric_limits<uint32_t>::max() - 1U] = s_testBytePattern;

   DIA_TR_INF( "messageBuffer_p[testArraySize - 1U] = 0x%02X", messageBuffer_p[s_testArraySize - 1U] );

   EXPECT_CALL( *m_conn, bChannel_Transmit( m_TestObj, messageBuffer_p, messageLength ) ).WillOnce( testing::Invoke( DoIPChannel_UT::fake_bChannel_TransmitTest32BitArray ) );
   m_TestObj->onDiagnosisResponse( messageBuffer_p, messageLength );

   EXPECT_TRUE( s_result_fake_bChannel_Transmit_Test32BitArray );

   delete[]messageBuffer_p;
   messageBuffer_p = nullptr;
}

/// Description:
///    Test rxStartOfReception of class DoIPChannel.
///
/// Expected result:
///    Verify value returned is valid.
TEST_F( DoIPChannel_UT, rxStartOfReception )
{
   uint32_t u32Len = 4;

   EXPECT_CALL( m_listenerMock, rxStartOfReception( ::testing::_, u32Len ) ).WillOnce(
      ::testing::Return( 25 ) );
   ASSERT_EQ( 25, m_TestObj->rxStartOfReception( u32Len ) );
}

/// Description:
///    Test vRxIndication of class DoIPChannel.
///
/// Expected result:
///    Verify the expected calls.
TEST_F( DoIPChannel_UT, vRxIndication )
{
   uint32_t u32Len     = 4;
   uint8_t  au8Data[4] = { 1, 2, 3, 4 };

   EXPECT_CALL( m_listenerMock, vRxIndication( ::testing::_, au8Data, u32Len ) );
   m_TestObj->vRxIndication( au8Data, u32Len );
}

/// Description:
///    Test vTxConfirmation of class DoIPChannel.
///
/// Expected result:
///    Verify the expected calls.
TEST_F( DoIPChannel_UT, vTxConfirmation )
{
   EXPECT_CALL( m_listenerMock, vTxConfirmation( ::testing::_, true ) );
   m_TestObj->vTxConfirmation( true );
}

/// Description:
///    Test vRxError of class DoIPChannel.
///
/// Expected result:
///    Verify the expected calls.
TEST_F( DoIPChannel_UT, vRxError )
{
   EXPECT_CALL( m_listenerMock, vRxError( ::testing::_, 0x00 ) );
   m_TestObj->vRxError( 0x00 );
}

} // namespace doip

} // namespace dia
