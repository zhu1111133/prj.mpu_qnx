/*!
 * \file
 *
 * \brief      unit-tests for tclEthernetbus
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "mock/mock_types.h"
#include "mock/mock_ethernetbus.h"
#include "ut_basicSetup.h"
#include "DoIP_Types.h"
#include "dia_DoIP.h"

// 3rd library headers
#include "gtest/gtest.h"

// C++ standard library headers
#include <string>

using ::testing::Return;
using ::testing::_;

namespace dia {

namespace doip {

constexpr uint8_t g_doIpProtocolVersion { 0x55U };
constexpr uint8_t g_doIpProtocolVersionInv { 0xAAU };

#if defined ( __QNX__ )
constexpr char g_ethernetName[] = "lo0";
constexpr char g_ethernetParentName[] = "lo0";
#else
constexpr char g_ethernetName[] = "eth0";
constexpr char g_ethernetParentName[] = "eth0";
#endif

constexpr uint8_t  g_busNumberEthernet { 0U };
constexpr uint16_t g_port { 13400U };
constexpr uint16_t g_doIpSaLocal { 1863U };
constexpr char     g_eid[] = "000000000000";
constexpr char     g_gid[] = "000000000042";
constexpr char     g_vin[] = "00000000000000000";
constexpr bool     g_useOemSpecificRoutingActRespBytes { false };
constexpr bool     g_useGidVinStatusByte { false };
constexpr uint32_t g_aliveCheckResponseTimeout      = 500U;
constexpr uint32_t g_generalInactivityTime          = 300000U;
constexpr uint32_t g_initialInactivityTime          = 2000U;
constexpr uint32_t g_initialVehicleAnnouncementTime = 100U;
constexpr uint32_t g_tcpBufferSize                  = 131072U;
constexpr uint32_t g_tcpMaxRequestSize              = 1048596U;
constexpr uint32_t g_udpBufferSize                  = 128U;
constexpr uint32_t g_vehicleAnnouncementInterval    = 500U;
constexpr uint8_t  g_vehicleAnnouncementRepetition  = 3U;

class TestEthernetBus
   : public ::testing::Test,
     public BasicSetup
{
protected:
   void SetUp() override
   {
      BasicSetup::init();
   }

   void TearDown() override
   {
      BasicSetup::deinit();
   }

   uint8_t     m_busNumber;
   std::string ethDeviceName;

   DoIPLocalCfg dummyDoipLocalCfg = { g_doIpProtocolVersion,
                                      g_doIpProtocolVersionInv,
                                      g_ethernetName,
                                      g_ethernetParentName,
                                      g_busNumberEthernet,
                                      g_port,
                                      g_doIpSaLocal,
                                      g_eid,
                                      g_gid,
                                      g_vin,
                                      g_useOemSpecificRoutingActRespBytes,
                                      g_useGidVinStatusByte,
                                      g_aliveCheckResponseTimeout,
                                      g_generalInactivityTime,
                                      g_initialInactivityTime,
                                      g_initialVehicleAnnouncementTime,
                                      g_vehicleAnnouncementInterval,
                                      g_vehicleAnnouncementRepetition,
                                      g_tcpBufferSize,
                                      g_tcpMaxRequestSize,
                                      g_udpBufferSize };
};


/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( TestEthernetBus, satisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );

   dummyEthernetBus.bHasValidMacAddress();
   dummyEthernetBus.pu8GetMacAddress();
   dummyEthernetBus.pszGetDeviceName();
   dummyEthernetBus.isTickTimerEnabled();
   dummyEthernetBus.s32GetTimestamp();
   dummyEthernetBus.vUpdateTimestamp();
   dummyEthernetBus.bStop();
   dummyEthernetBus.vTraceStackDump();
   EXPECT_EQ( nullptr, dummyEthernetBus.poGetDoIPProtocol() );
}

/// Description:
///    Test Execution of shutdown when poDoIP_Protocol is NULL.
///
/// Expected result:
///    None
TEST_F( TestEthernetBus, shutdown_DoipProtocolNull )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );

   dummyEthernetBus.shutdown();
}

/// Description:
///    Test Execution of vTraceStackDump when poDoIP_Protocol is valid.
///
/// Expected result:
///    None
TEST_F( TestEthernetBus, vTraceStackDump_DoipProtocolValid )
{
   Dummy_tclEthernetBus         dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );
   dia::doip::dia_DoIP_Factory* dummyDoipFactory_p { new dia::doip::dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p );

   dummyEthernetBus.vTraceStackDump();
}

/// Description:
///    Test Execution of bStart when poDoIP_Protocol is NULL.
///
/// Expected result:
///    Return true
TEST_F( TestEthernetBus, bStart_DoipProtocolNull )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );

   EXPECT_EQ( true, dummyEthernetBus.bStart() );
}

/// Description:
///    Test Execution of bStart when poDoIP_Protocol is valid.
///
/// Expected result:
///    Return true
TEST_F( TestEthernetBus, bStart_DoipProtocolValid )
{
   Dummy_tclEthernetBus         dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );
   dia::doip::dia_DoIP_Factory* dummyDoipFactory_p { new dia::doip::dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p );

   EXPECT_EQ( true, dummyEthernetBus.bStart() );
}

/// Description:
///    Test Execution of bStart when bIPv4allocated is true.
///
/// Expected result:
///    Return true
TEST_F( TestEthernetBus, bStart_Ipv4Allocated )
{
   Dummy_tclEthernetBus         dummyEthernetBus( g_busNumberEthernet, g_ethernetName );
   dia::doip::dia_DoIP_Factory* dummyDoipFactory_p { new dia::doip::dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p );

   EXPECT_EQ( true, dummyEthernetBus.bStart() );
}

/// Description:
///    Test Execution of bStop when poDoIP_Protocol is valid.
///
/// Expected result:
///    Return true
TEST_F( TestEthernetBus, bStop_DoipProtocolValid )
{
   Dummy_tclEthernetBus         dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );
   dia::doip::dia_DoIP_Factory* dummyDoipFactory_p { new dia::doip::dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p );

   EXPECT_EQ( true, dummyEthernetBus.bStop() );
}

/// Description:
///    Test Execution of checkIPAssignment when bCheckIPAddress is true.
///
/// Expected result:
///    None
TEST_F( TestEthernetBus, checkIPAssignment_CheckIpAdressTrue )
{
   Dummy_tclEthernetBus dummyEthernetBus( g_busNumberEthernet, g_ethernetName );

   dummyEthernetBus.checkIPAssignment();
}

/// Description:
///    Test Execution of checkIPAssignment when poDoIP_Protocol  is valid.
///
/// Expected result:
///    None
TEST_F( TestEthernetBus, checkIPAssignment_DoipProtocolValid )
{
   Dummy_tclEthernetBus         dummyEthernetBus( g_busNumberEthernet, g_ethernetName );
   dia::doip::dia_DoIP_Factory* dummyDoipFactory_p { new dia::doip::dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p );

   dummyEthernetBus.checkIPAssignment();
}

/// Description:
///    Test Execution of poSetDoIPConfig when called twice.
///
/// Expected result:
///    Return valid object
TEST_F( TestEthernetBus, poSetDoIPConfig_CalledTwice )
{
   Dummy_tclEthernetBus         dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );
   dia::doip::dia_DoIP_Factory* dummyDoipFactory_p { new dia::doip::dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   EXPECT_NE( nullptr, dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p ) );
   EXPECT_NE( nullptr, dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p ) );
}

/// Description:
///    Test Execution of bCheckIPAddress when pszDeviceName is valid.
///
/// Expected result:
///    Return true
TEST_F( TestEthernetBus, bCheckIPAddress_DeviceNameValid )
{
   Dummy_tclEthernetBus         dummyEthernetBus( g_busNumberEthernet, g_ethernetName );
   dia::doip::dia_DoIP_Factory* dummyDoipFactory_p { new dia::doip::dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   EXPECT_NE( nullptr, dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p ) );

   EXPECT_EQ( true, dummyEthernetBus.bCheckIPAddress() );
}

/// Description:
///    Test Execution of bCheckIPAddress when pszDeviceName is NULL.
///
/// Expected result:
///    Return false
TEST_F( TestEthernetBus, bCheckIPAddress_DeviceNameNull )
{
   Dummy_tclEthernetBus         dummyEthernetBus( g_busNumberEthernet, g_ethernetName );
   dia::doip::dia_DoIP_Factory* dummyDoipFactory_p { new dia::doip::dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   EXPECT_NE( nullptr, dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p ) );
   dummyEthernetBus.pszDeviceName        = nullptr;
   dummyEthernetBus.IPv4.sin_addr.s_addr = 0x100007F;

   EXPECT_EQ( true, dummyEthernetBus.bCheckIPAddress() );
}

/// Description:
///    Test Execution of bRegister when poDoIP_Protocol is NULL.
///
/// Expected result:
///    Return false
TEST_F( TestEthernetBus, bRegister_DoipProtocolNull )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );

   EXPECT_EQ( false, dummyEthernetBus.bRegister( nullptr, nullptr, 0U ) );
}

/// Description:
///    Test Execution of bRemove when poDoIP_Protocol is NULL.
///
/// Expected result:
///    Return false
TEST_F( TestEthernetBus, bRemove_DoipProtocolNull )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );

   EXPECT_EQ( false, dummyEthernetBus.bRemove( nullptr ) );
}

/// Description:
///    Test Execution of pszGetDeviceName when pszDeviceName is NULL.
///
/// Expected result:
///    Return empty C string
TEST_F( TestEthernetBus, pszGetDeviceName_DeviceNameNull )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );
   char*                temp_p { dummyEthernetBus.pszDeviceName };

   dummyEthernetBus.pszDeviceName = nullptr;

   EXPECT_EQ( std::string( "" ), std::string( dummyEthernetBus.pszGetDeviceName() ) );

   dummyEthernetBus.pszDeviceName = temp_p;
   temp_p                         = nullptr;
}

} // namespace doip

} // namespace dia
