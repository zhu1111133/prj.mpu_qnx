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
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// 3rd library headers
#include "gtest/gtest.h"

// C++ standard library headers
#include <string>
#include <ifaddrs.h>

// project headers
// \todo Substitute this ugly hack which is necessary for DoIP UTs by i.e. adapter classes
#define private     public
#define protected   public

#include "mocks/mock_DoIP_EthernetBus.h"
#include "dia_UTbasicSetup.h"
#include "DoIP_Types.h"
#include "dia_DoIP.h"
#include "dia_DoIPFeatureToggle.h"

#undef private
#undef protected

using ::testing::Return;
using ::testing::_;
using ::testing::Invoke;

namespace dia {

namespace doip {

constexpr uint8_t g_doIpProtocolVersion { 0x55U };
constexpr uint8_t g_doIpProtocolVersionInv { 0xAAU };

#if defined ( __QNX__ )
constexpr char g_ethernetName[] { "lo0" };
#else
constexpr char g_ethernetName[] { "eth0" };
#endif

constexpr uint8_t  g_busNumberEthernet { 0U };
constexpr uint16_t g_port { 13400U };
constexpr uint16_t g_doIpSaLocal { 1863U };
constexpr char     g_eid[] { "000000000000" };
constexpr char     g_gid[] { "000000000042" };
constexpr char     g_vin[] { "00000000000000000" };
constexpr bool     g_useOemSpecificRoutingActRespBytes { false };
constexpr bool     g_useGidVinStatusByte { false };
constexpr uint32_t g_aliveCheckResponseTimeout { 500U };
constexpr uint32_t g_generalInactivityTime { 300000U };
constexpr uint32_t g_initialInactivityTime { 2000U };
constexpr uint32_t g_initialVehicleAnnouncementTime { 100U };
constexpr uint32_t g_tcpBufferSize { 131072U };
constexpr uint32_t g_tcpMaxMessageSize { 1048596U };
constexpr uint32_t g_udpBufferSize { 128U };
constexpr uint32_t g_vehicleAnnouncementInterval { 500U };
constexpr uint8_t  g_vehicleAnnouncementRepetition { 3U };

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
                                      g_tcpMaxMessageSize,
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
///    Call Interface methods to satisfy code coverage when f_deviceName_p is nullptr
///
/// Expected result:
///    No return values
TEST_F( TestEthernetBus, satisfynullwhenDevicenameisnull )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, nullptr );
   auto                 result = static_cast<std::string>( dummyEthernetBus.pszGetDeviceName() );

   EXPECT_EQ( 0U, result.size() );
}

/// Description:
///    Call Interface methods to satisfy code coverage when Device name is empty
///
/// Expected result:
///    0
TEST_F( TestEthernetBus, satisfyEmptyDeviceName )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, "" );
   auto                 result = static_cast<std::string>( dummyEthernetBus.pszGetDeviceName() );

   EXPECT_EQ( 0U, result.size() );
}

/// Description:
///    Call Interface methods to satisfy code coverage when device name is valid with valid length
///
/// Expected result:
///    Device name passed
TEST_F( TestEthernetBus, satisfyValidDeviceNameLength )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, "test" );
   auto                 result = static_cast<std::string>( dummyEthernetBus.pszGetDeviceName() );

   EXPECT_EQ( "test", result );
}

/// Description:
///    Test Execution of shutdown when m_doIPProtocol_p is NULL.
///
/// Expected result:
///    None
TEST_F( TestEthernetBus, shutdown_DoipProtocolNull )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );

   dummyEthernetBus.shutdown();
}

/// Description:
///    Test Execution of vTraceStackDump when m_doIPProtocol_p is valid.
///
/// Expected result:
///    None
TEST_F( TestEthernetBus, vTraceStackDump_DoipProtocolValid )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );
   dia_DoIP_Factory*    dummyDoipFactory_p { new dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p );

   dummyEthernetBus.vTraceStackDump();

   delete dummyDoipFactory_p;
   dummyDoipFactory_p = nullptr;
}

/// Description:
///    Test Execution of bStart when m_doIPProtocol_p is NULL.
///
/// Expected result:
///    Return true
TEST_F( TestEthernetBus, bStart_DoipProtocolNull )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );

   EXPECT_TRUE( dummyEthernetBus.bStart() );
}

/// Description:
///    Test Execution of bStart when m_doIPProtocol_p is valid.
///
/// Expected result:
///    Return true
TEST_F( TestEthernetBus, bStart_DoipProtocolValid )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );
   dia_DoIP_Factory*    dummyDoipFactory_p { new dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p );

   EXPECT_TRUE( dummyEthernetBus.bStart() );

   delete dummyDoipFactory_p;
   dummyDoipFactory_p = nullptr;
}

/// Description:
///    Test Execution of bStop when m_doIPProtocol_p is valid.
///
/// Expected result:
///    Return true
TEST_F( TestEthernetBus, bStop_DoipProtocolValid )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );
   dia_DoIP_Factory*    dummyDoipFactory_p { new dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p );

   EXPECT_TRUE( dummyEthernetBus.bStop() );

   delete dummyDoipFactory_p;
   dummyDoipFactory_p = nullptr;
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
///    Test Execution of checkIPAssignment when bCheckIPAddress is true.
///
/// Expected result:
///    None
TEST_F( TestEthernetBus, bCheckIPAddress_communicationDisabled )
{
   Dummy_tclEthernetBus dummyEthernetBus( g_busNumberEthernet, g_ethernetName );

   dummyEthernetBus.access_bIPv4allocated() = true;
   DoIP_Protocol::setEnableCommunication( false );

   EXPECT_TRUE( dummyEthernetBus.bCheckIPAddress() );
   EXPECT_FALSE( dummyEthernetBus.access_bIPv4allocated() );
   DoIP_Protocol::setEnableCommunication( FeatureToggle::FEATURE_DOIP_AUTO_START );
}

// This test is for coverage of tclEthernetBus::bCheckIPAddress()
// for the case that DoIP_Protocol::getEnableCommunication() returns false
// and m_ipv4allocated is false and m_ipv6allocated is false
TEST_F( TestEthernetBus, bCheckIPAddress_communicationDisabled_2 )
{
   Mock_tclEthernetBus mockBus( 1U, "dummy" );

   EXPECT_CALL( mockBus, bCheckIPAddress() ).WillOnce( Invoke( [&mockBus]()
         {
            return mockBus.tclEthernetBus::bCheckIPAddress();
         } ) );
   DoIP_Protocol::setEnableCommunication( false );
   mockBus.access_bIPv4allocated() = false;
   mockBus.access_bIPv6allocated() = false;
   EXPECT_FALSE( mockBus.bCheckIPAddress() );
}

/// Description:
///    Test Execution of checkIPAssignment when m_doIPProtocol_p  is valid.
///
/// Expected result:
///    None
TEST_F( TestEthernetBus, checkIPAssignment_DoipProtocolValid )
{
   Dummy_tclEthernetBus dummyEthernetBus( g_busNumberEthernet, g_ethernetName );
   dia_DoIP_Factory*    dummyDoipFactory_p { new dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p );

   dummyEthernetBus.checkIPAssignment();

   delete dummyDoipFactory_p;
   dummyDoipFactory_p = nullptr;
}

/// Description:
///    Test Execution of poSetDoIPConfig when called twice.
///
/// Expected result:
///    Return valid object
TEST_F( TestEthernetBus, poSetDoIPConfig_CalledTwice )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );
   dia_DoIP_Factory*    dummyDoipFactory_p { new dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   EXPECT_NE( nullptr, dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p ) );
   EXPECT_NE( nullptr, dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p ) );

   delete dummyDoipFactory_p;
   dummyDoipFactory_p = nullptr;
}

/// Description:
///    Test Execution of bCheckIPAddress when m_pszDeviceName is valid.
///
/// Expected result:
///    Return true
TEST_F( TestEthernetBus, bCheckIPAddress_DeviceNameValid )
{
   Dummy_tclEthernetBus dummyEthernetBus( g_busNumberEthernet, g_ethernetName );
   dia_DoIP_Factory*    dummyDoipFactory_p { new dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   EXPECT_NE( nullptr, dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p ) );

   EXPECT_TRUE( dummyEthernetBus.bCheckIPAddress() );

   delete dummyDoipFactory_p;
   dummyDoipFactory_p = nullptr;
}

/// Description:
///    Test Execution of bCheckIPAddress when m_pszDeviceName is NULL.
///
/// Expected result:
///    Return false
TEST_F( TestEthernetBus, bCheckIPAddress_DeviceNameNull )
{
   Dummy_tclEthernetBus dummyEthernetBus( g_busNumberEthernet, g_ethernetName );
   dia_DoIP_Factory*    dummyDoipFactory_p { new dia_DoIP_Factory() };

   ASSERT_NE( nullptr, dummyDoipFactory_p );

   EXPECT_NE( nullptr, dummyEthernetBus.poSetDoIPConfig( dummyDoipLocalCfg, *dummyDoipFactory_p ) );
   dummyEthernetBus.m_pszDeviceName        = nullptr;
   dummyEthernetBus.m_IPv4.sin_addr.s_addr = 0x100007F;

   EXPECT_TRUE( dummyEthernetBus.bCheckIPAddress() );

   delete dummyDoipFactory_p;
   dummyDoipFactory_p = nullptr;
}

/// Description:
///    Test Execution of bRegister when m_doIPProtocol_p is NULL.
///
/// Expected result:
///    Return false
TEST_F( TestEthernetBus, bRegister_DoipProtocolNull )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );

   EXPECT_FALSE( dummyEthernetBus.bRegister( nullptr, nullptr, 0U ) );
}

/// Description:
///    Test Execution of bRemove when m_doIPProtocol_p is NULL.
///
/// Expected result:
///    Return false
TEST_F( TestEthernetBus, bRemove_DoipProtocolNull )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );

   EXPECT_FALSE( dummyEthernetBus.bRemove( nullptr ) );
}

/// Description:
///    Test Execution of pszGetDeviceName when m_pszDeviceName is NULL.
///
/// Expected result:
///    Return empty C string
TEST_F( TestEthernetBus, pszGetDeviceName_DeviceNameNull )
{
   Dummy_tclEthernetBus dummyEthernetBus( m_busNumber, ethDeviceName.c_str() );
   char*                temp_p { dummyEthernetBus.m_pszDeviceName };

   dummyEthernetBus.m_pszDeviceName = nullptr;

   EXPECT_EQ( std::string( "" ), std::string( dummyEthernetBus.pszGetDeviceName() ) );

   dummyEthernetBus.m_pszDeviceName = temp_p;
   temp_p                           = nullptr;
}

// This test is for coverage of tclEthernetBus::bStart()
// for the case that m_ipv4allocated is false.
TEST_F( TestEthernetBus, bStart_Ipv4NotAllocated )
{
   DoIPLocalCfg        localCfg;
   Mock_tclEthernetBus mockBus( 1U, "dummy" );
   Mock_DoIP_Thread*   mockThread_p { new Mock_DoIP_Thread() };
   Mock_DoIP_Factory   mockFactory;

   EXPECT_CALL( mockFactory, createTimer() );
   EXPECT_CALL( mockFactory, createThread( _ ) ).WillRepeatedly( Return( mockThread_p ) );

   Mock_DoIP_Protocol* mockProtocol_p { new Mock_DoIP_Protocol( mockFactory, mockBus, localCfg ) };

   // mockProtocol_p is owned by mockBus and will be free on destruction
   *( mockBus.access_m_doIPProtocol_p() ) = mockProtocol_p;

   // the method returns true in every case
   EXPECT_CALL( mockBus, bStart() ).WillRepeatedly( Invoke( [&mockBus]()
         {
            return mockBus.tclEthernetBus::bStart();
         } ) );
   EXPECT_CALL( mockBus, bCheckIPAddress() ).WillOnce( Return( true ) );
   EXPECT_TRUE( mockBus.bStart() );
}

// This test is for coverage of void tclEthernetBus::checkIPAssignment()
TEST_F( TestEthernetBus, checkIPAssignment_bCheckIPAddress_failed )
{
   Dummy_tclEthernetBus dummyEthernetBus( g_busNumberEthernet, g_ethernetName );

   dummyEthernetBus.access_bIPv4allocated()      = true;
   dummyEthernetBus.access_bIPv6allocated()      = true;
   dummyEthernetBus.access_bListenToAllDevices() = true;
   dummyEthernetBus.checkIPAssignment();
}

// This test is for coverage of bIsIPv4Allocated()
TEST_F( TestEthernetBus, bIsIPv4Allocated )
{
   Dummy_tclEthernetBus dummyEthernetBus( g_busNumberEthernet, g_ethernetName );

   dummyEthernetBus.access_bIPv4allocated() = true;
   EXPECT_TRUE( dummyEthernetBus.bIsIPv4Allocated() );
}

// This test is for coverage of vTraceStackDump()
// for the case that m_pszDeviceName is nullptr.
TEST_F( TestEthernetBus, vTraceStackDump_DeviceNameNull )
{
   Dummy_tclEthernetBus dummyEthernetBus( g_busNumberEthernet, g_ethernetName );

   dummyEthernetBus.m_pszDeviceName = nullptr;
   dummyEthernetBus.vTraceStackDump();
}

// This test is for coverage of tclEthernetBus::bCheckIPAddress()
// for the case that ifa->ifa_addr is nullptr
TEST_F( TestEthernetBus, bCheckIPAddress_ifaAddrNull )
{
   Mock_tclEthernetBus mockBus( 1U, "dummy" );

   EXPECT_CALL( mockBus, determine_ifaddrs( _ ) ).WillOnce( [](struct ifaddrs*& f_addressStruct_p) {
            f_addressStruct_p           = new ifaddrs;
            f_addressStruct_p->ifa_addr = nullptr;
            f_addressStruct_p->ifa_next = nullptr;

            return 0;
         } );
   EXPECT_CALL( mockBus, free_ifaddrs( _ ) ).WillOnce( [](struct ifaddrs*& f_addressStruct_p) {
            delete f_addressStruct_p;
            f_addressStruct_p = nullptr;
         } );
   EXPECT_CALL( mockBus, bCheckIPAddress() ).WillOnce( Invoke( [&mockBus]()
         {
            return mockBus.tclEthernetBus::bCheckIPAddress();
         } ) );
   EXPECT_CALL( mockBus, bIsListenToAllDevicesRequested() ).WillOnce( Return( false ) );

   EXPECT_FALSE( mockBus.bCheckIPAddress() );
}

TEST_F( TestEthernetBus, bCheckIPAddress_ip_changed_IPV4 )
{
   // Create a mock EthernetBus object
   Mock_tclEthernetBus mockBus( 1U, nullptr );

   // Expect that the determine_ifaddrs method will be called once
   EXPECT_CALL( mockBus, determine_ifaddrs( _ ) ).WillOnce( [](struct ifaddrs*& f_addressStruct_p) {
            // Allocate a new ifaddrs structure and a new sockaddr structure
            f_addressStruct_p           = new ifaddrs;
            f_addressStruct_p->ifa_addr = new sockaddr;

            // Set the sa_family field to AF_INET to indicate an IPv4 address
            f_addressStruct_p->ifa_addr->sa_family = AF_INET;

            // Set the IPv4 address
            ( (struct sockaddr_in*) f_addressStruct_p->ifa_addr )->sin_addr.s_addr = 0x12345678;

            // init the rest of the ifaddrs structure
            f_addressStruct_p->ifa_name    = new char[5U] { 0 };
            f_addressStruct_p->ifa_netmask = new sockaddr;
            f_addressStruct_p->ifa_next    = nullptr;

            return 0;
         } );

   // Expect that the free_ifaddrs method will be called once
   EXPECT_CALL( mockBus, free_ifaddrs( _ ) ).WillOnce( [](struct ifaddrs*& f_addressStruct_p) {
            // Free the memory allocated for the ifa_addr, ifa_name, and ifa_netmask fields
            delete f_addressStruct_p->ifa_addr;
            f_addressStruct_p->ifa_addr = nullptr;
            delete f_addressStruct_p->ifa_name;
            f_addressStruct_p->ifa_name = nullptr;
            delete f_addressStruct_p->ifa_netmask;
            f_addressStruct_p->ifa_netmask = nullptr;

            // Free the memory allocated for the ifaddrs structure itself
            delete f_addressStruct_p;
            f_addressStruct_p = nullptr;
         } );

   // Expect that the bCheckIPAddress method will be called once
   EXPECT_CALL( mockBus, bCheckIPAddress() ).WillOnce( Invoke( [&mockBus]()
         {
            // Call the real bCheckIPAddress method
            return mockBus.tclEthernetBus::bCheckIPAddress();
         } ) );

   // Expect that the bIsListenToAllDevicesRequested method will be called once
   EXPECT_CALL( mockBus, bIsListenToAllDevicesRequested() ).WillOnce( Return( false ) );

   // Set the IPv4 address
   mockBus.access_m_IPv4().sin_addr.s_addr = 0x12345678;

   // Set the bIPv4allocated field to true
   mockBus.access_bIPv4allocated() = true;

   // Expect that the bCheckIPAddress method will return false
   EXPECT_FALSE( mockBus.bCheckIPAddress() );
}

// This test is for coverage of tclEthernetBus::bCheckIPAddress()
// for the case of IPV6 handling
TEST_F( TestEthernetBus, bCheckIPAddress_ip_changed_IPV6 )
{
   // Create a mock EthernetBus object
   Mock_tclEthernetBus mockBus( 1U, nullptr );

   // Expect that the determine_ifaddrs method will be called once
   EXPECT_CALL( mockBus, determine_ifaddrs( _ ) ).WillOnce( [](struct ifaddrs*& f_addressStruct_p) {
            // Allocate a new ifaddrs structure and a new sockaddr_in6 structure
            f_addressStruct_p           = new ifaddrs;
            f_addressStruct_p->ifa_addr = reinterpret_cast<sockaddr*>( new sockaddr_in6 );

            // Cast the ifa_addr field to a sockaddr_in6 pointer and set the IPv6 address
            struct sockaddr_in6* addr_in6 = reinterpret_cast<struct sockaddr_in6*>( f_addressStruct_p->ifa_addr );
            struct in6_addr& tmpAddr      = addr_in6->sin6_addr;
            tmpAddr.s6_addr[0]            = 0x11;
            tmpAddr.s6_addr[1]            = 0x11;
            tmpAddr.s6_addr[2]            = 0x11;
            tmpAddr.s6_addr[3]            = 0x11;
            tmpAddr.s6_addr[4]            = 0x22;
            tmpAddr.s6_addr[5]            = 0x22;
            tmpAddr.s6_addr[6]            = 0x22;
            tmpAddr.s6_addr[7]            = 0x22;
            tmpAddr.s6_addr[8]            = 0x33;
            tmpAddr.s6_addr[9]            = 0x33;
            tmpAddr.s6_addr[10]           = 0x33;
            tmpAddr.s6_addr[11]           = 0x33;
            tmpAddr.s6_addr[12]           = 0x44;
            tmpAddr.s6_addr[13]           = 0x44;
            tmpAddr.s6_addr[14]           = 0x44;
            tmpAddr.s6_addr[15]           = 0x44;

            // Set the sa_family field to AF_INET6 to indicate an IPv6 address
            f_addressStruct_p->ifa_addr->sa_family = AF_INET6;

            // init the rest of the ifaddrs structure
            f_addressStruct_p->ifa_name    = new char[10U] { 0 };
            f_addressStruct_p->ifa_netmask = new sockaddr;
            f_addressStruct_p->ifa_next    = nullptr;

            return 0;
         } );

   // Expect that the free_ifaddrs method will be called once
   EXPECT_CALL( mockBus, free_ifaddrs( _ ) ).WillOnce( [](struct ifaddrs*& f_addressStruct_p) {
            // Free the memory allocated for the ifa_addr, ifa_name, and ifa_netmask fields
            delete f_addressStruct_p->ifa_addr;
            f_addressStruct_p->ifa_addr = nullptr;
            delete f_addressStruct_p->ifa_name;
            f_addressStruct_p->ifa_name = nullptr;
            delete f_addressStruct_p->ifa_netmask;
            f_addressStruct_p->ifa_netmask = nullptr;
            // Free the memory allocated for the ifaddrs structure itself
            delete f_addressStruct_p;
            f_addressStruct_p = nullptr;
         } );

   // Expect that the bCheckIPAddress method will be called once
   EXPECT_CALL( mockBus, bCheckIPAddress() ).WillOnce( Invoke( [&mockBus]()
         {
            // Call the real bCheckIPAddress method
            return mockBus.tclEthernetBus::bCheckIPAddress();
         } ) );
   EXPECT_CALL( mockBus, bIsListenToAllDevicesRequested() ).WillOnce( Return( false ) );

   // Get a reference to the m_IPv6 field of the mockBus object and set the IPv6 address
   auto& mbTempAddr = mockBus.access_m_IPv6();

   mbTempAddr.sin6_addr.s6_addr[0]  = 0x11;
   mbTempAddr.sin6_addr.s6_addr[1]  = 0x11;
   mbTempAddr.sin6_addr.s6_addr[2]  = 0x11;
   mbTempAddr.sin6_addr.s6_addr[3]  = 0x11;
   mbTempAddr.sin6_addr.s6_addr[4]  = 0x22;
   mbTempAddr.sin6_addr.s6_addr[5]  = 0x22;
   mbTempAddr.sin6_addr.s6_addr[6]  = 0x22;
   mbTempAddr.sin6_addr.s6_addr[7]  = 0x22;
   mbTempAddr.sin6_addr.s6_addr[8]  = 0x33;
   mbTempAddr.sin6_addr.s6_addr[9]  = 0x33;
   mbTempAddr.sin6_addr.s6_addr[10] = 0x33;
   mbTempAddr.sin6_addr.s6_addr[11] = 0x33;
   mbTempAddr.sin6_addr.s6_addr[12] = 0x44;
   mbTempAddr.sin6_addr.s6_addr[13] = 0x44;
   mbTempAddr.sin6_addr.s6_addr[14] = 0x44;
   mbTempAddr.sin6_addr.s6_addr[15] = 0x44;

   // Set the bIPv6allocated field to false
   mockBus.access_bIPv6allocated() = false;

   // Expect that the bCheckIPAddress method will return true
   EXPECT_TRUE( mockBus.bCheckIPAddress() );
}

// This test is for coverage of tclEthernetBus::bCheckIPAddress()
// for the case that ifa->ifa_addr->sa_family is AF_PACKET
// and ifa->ifa_name is equal to m_pszDeviceName
TEST_F( TestEthernetBus, bCheckIPAddress_ifaAddrFamilyAF_PACKET )
{
   Mock_tclEthernetBus mockBus( 1U, "eth0" );

   EXPECT_CALL( mockBus, determine_ifaddrs( _ ) ).WillOnce( [](struct ifaddrs*& f_addressStruct_p) {
            f_addressStruct_p           = new ifaddrs;
            f_addressStruct_p->ifa_addr = new sockaddr;

            // Set the sa_family field to AF_PACKET to indicate an AF_PACKET address
            #if defined ( __QNXNTO__ ) || defined ( RB_BUILD_DIAG_FOR_QNX )
            f_addressStruct_p->ifa_addr->sa_family = SOCK_RAW;
            #else
            f_addressStruct_p->ifa_addr->sa_family = AF_PACKET;
            #endif

            // init the rest of the ifaddrs structure
            f_addressStruct_p->ifa_name = new char[5U];
            snprintf( f_addressStruct_p->ifa_name, 5, "eth0" );
            f_addressStruct_p->ifa_netmask = new sockaddr;
            f_addressStruct_p->ifa_next    = nullptr;

            return 0;
         } );
   EXPECT_CALL( mockBus, free_ifaddrs( _ ) ).WillOnce( [](struct ifaddrs*& f_addressStruct_p) {
            delete f_addressStruct_p->ifa_addr;
            f_addressStruct_p->ifa_addr = nullptr;
            delete f_addressStruct_p->ifa_name;
            f_addressStruct_p->ifa_name = nullptr;
            delete f_addressStruct_p->ifa_netmask;
            f_addressStruct_p->ifa_netmask = nullptr;
            delete f_addressStruct_p;
            f_addressStruct_p = nullptr;
         } );
   EXPECT_CALL( mockBus, bCheckIPAddress() ).WillOnce( Invoke( [&mockBus]()
         {
            return mockBus.tclEthernetBus::bCheckIPAddress();
         } ) );
   EXPECT_CALL( mockBus, bIsListenToAllDevicesRequested() ).WillOnce( Return( false ) );

   EXPECT_FALSE( mockBus.bCheckIPAddress() );
}

// This test is for coverage of tclEthernetBus::bCheckIPAddress()
// for the case that ifa->ifa_addr->sa_family is AF_PACKET
// and ifa->ifa_name is not equal to m_pszDeviceName
TEST_F( TestEthernetBus, bCheckIPAddress_ifaAddrFamilyAF_PACKET_2 )
{
   Mock_tclEthernetBus mockBus( 1U, "eth0" );

   EXPECT_CALL( mockBus, determine_ifaddrs( _ ) ).WillOnce( [](struct ifaddrs*& f_addressStruct_p) {
            f_addressStruct_p           = new ifaddrs;
            f_addressStruct_p->ifa_addr = new sockaddr;

            // Set the sa_family field to AF_PACKET to indicate an AF_PACKET address
            #if defined ( __QNXNTO__ ) || defined ( RB_BUILD_DIAG_FOR_QNX )
            f_addressStruct_p->ifa_addr->sa_family = SOCK_RAW;
            #else
            f_addressStruct_p->ifa_addr->sa_family = AF_PACKET;
            #endif

            // init the rest of the ifaddrs structure
            f_addressStruct_p->ifa_name = new char[5U];
            snprintf( f_addressStruct_p->ifa_name, 5, "N/A" );
            f_addressStruct_p->ifa_netmask = new sockaddr;
            f_addressStruct_p->ifa_next    = nullptr;

            return 0;
         } );
   EXPECT_CALL( mockBus, free_ifaddrs( _ ) ).WillOnce( [](struct ifaddrs*& f_addressStruct_p) {
            delete f_addressStruct_p->ifa_addr;
            f_addressStruct_p->ifa_addr = nullptr;
            delete f_addressStruct_p->ifa_name;
            f_addressStruct_p->ifa_name = nullptr;
            delete f_addressStruct_p->ifa_netmask;
            f_addressStruct_p->ifa_netmask = nullptr;
            delete f_addressStruct_p;
            f_addressStruct_p = nullptr;
         } );
   EXPECT_CALL( mockBus, bCheckIPAddress() ).WillOnce( Invoke( [&mockBus]()
         {
            return mockBus.tclEthernetBus::bCheckIPAddress();
         } ) );
   EXPECT_CALL( mockBus, bIsListenToAllDevicesRequested() ).WillOnce( Return( false ) );

   EXPECT_FALSE( mockBus.bCheckIPAddress() );
}

} // namespace doip

} // namespace dia
