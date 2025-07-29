/*!
 * \file
 *
 * \brief      UT for DoIP Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_DoIP.h>
#include <dia_CommChannelDoIP.h>
#include "doipserver/ut/ut_basicSetup.h"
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

class DoIP_UT
   : public ::testing::Test,
     public BasicSetup
{
protected:
   void SetUp() override;
   void TearDown() override;
   DoIPCfg const& createDoIPCfg();

protected:
   DoIP*   mpTestObj = nullptr;
   DoIPCfg mpDoIPConf;
};

// ----------------------------------------------------------------------------------------------------------------- //

void DoIP_UT::SetUp()
{
   BasicSetup::init();
   mpTestObj = DoIP::getInstance();
   EXPECT_NE( nullptr, mpTestObj );
   mpDoIPConf = createDoIPCfg();
}

// ----------------------------------------------------------------------------------------------------------------- //

void DoIP_UT::TearDown()
{
   BasicSetup::deinit();
   DoIP::deleteInstance();
   mpTestObj = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

constexpr uint8_t g_doIpProtocolVersion { 0x55U };
constexpr uint8_t g_doIpProtocolVersionInv { 0xAAU };

constexpr uint16_t g_doIpSaLocal { 1863 };
constexpr uint8_t  g_busNumberEthernet { 0U };
constexpr char     g_ethernetName[] = "lo";
constexpr char     g_ethernetParentName[] = "ko";

constexpr uint16_t g_doIpTaIsoFuncLocal { 57344 };
constexpr uint16_t g_doIpTaOemFuncLocal { 58368 };

constexpr uint8_t g_routeNumberLocal { 0U };

constexpr uint16_t g_testerDoIpSa { 1895U };
constexpr uint16_t g_testerNumEchoBytesDiagAckNack { 0U };
constexpr uint16_t g_testerPriority { 0U };

constexpr uint16_t g_port { 13400U };
constexpr char     g_eid[] = "000000000000";
constexpr char     g_gid[] = "000000000042";
constexpr char     g_vin[] = "00000000000000000";
constexpr bool     g_useOemSpecificRoutingActRespBytes { false };
constexpr bool     g_useGidVinStatusByte { false };

constexpr uint32_t g_aliveCheckResponseTimeout { 500U };
constexpr uint32_t g_generalInactivityTime { 300000U };
constexpr uint32_t g_initialInactivityTime { 2000U };
constexpr uint32_t g_initialVehicleAnnouncementTime { 100U };
constexpr uint32_t g_vehicleAnnouncementInterval { 500U };
constexpr uint8_t  g_vehicle_Announcement_Repetition { 3U };
constexpr uint32_t g_tcpBufferSize { 131072U };
constexpr uint32_t g_tcpMaxRequestSize { 1048596U };
constexpr uint32_t g_udpBufferSize { 128U };

// ----------------------------------------------------------------------------------------------------------------- //

DoIPCfg const& DoIP_UT::createDoIPCfg()
{
   DIA_TR_SCOPE();
   static doip::DoipChannelCreator creator;

   static const DoIPCfg::TargetSaToRoutingActivationTarget dia_DoIPTargets[] = {
      { g_doIpSaLocal,        { DOIP_LOCAL, g_doIpSaLocal,        0U, 0U, g_busNumberEthernet } },
      { g_doIpTaIsoFuncLocal, { DOIP_LOCAL, g_doIpTaIsoFuncLocal, 0U, 0U, g_busNumberEthernet } },
      { g_doIpTaOemFuncLocal, { DOIP_LOCAL, g_doIpTaOemFuncLocal, 0U, 0U, g_busNumberEthernet } }
   };

   static const DoIPCfg::RouteNumber_to_RouteCfg dia_DoIPRoutes[] = { { g_routeNumberLocal, false } };

   static const DoIPCfg::RouteNumberToRouteTarget dia_DoIPRouteTargets[] = {
      { g_routeNumberLocal, g_doIpSaLocal        },
      { g_routeNumberLocal, g_doIpTaIsoFuncLocal },
      { g_routeNumberLocal, g_doIpTaOemFuncLocal }
   };

   static const DoIPCfg::TesterSaToTesterCfg dia_DoIPTesters[] = { { g_testerDoIpSa, g_testerNumEchoBytesDiagAckNack, g_testerPriority } };

   static const DoIPCfg::TesterSaToRouteNumber dia_DoIPTesterRoutes[] = { { g_testerDoIpSa,
      g_routeNumberLocal } };

   std::string eidHexString = "ABCDEF";

   DIA_TR_INF( "getDoipCfg():  EID=%s", eidHexString.c_str() );

   static const DoIPLocalCfg DoIPLocalCfg = { g_doIpProtocolVersion,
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
                                              g_vehicle_Announcement_Repetition,
                                              g_tcpBufferSize,
                                              g_tcpMaxRequestSize,
                                              g_udpBufferSize };

   static IDoIPChannelCreator* DoIPChannelCreators[] = { &creator };

   static DoIPCfg DoIPConfig = {
      &DoIPLocalCfg,

      DIA_NUM_ARR_ELEMS( dia_DoIPTargets ),
      dia_DoIPTargets,

      DIA_NUM_ARR_ELEMS( dia_DoIPRoutes ),
      dia_DoIPRoutes,

      DIA_NUM_ARR_ELEMS( dia_DoIPRouteTargets ),
      dia_DoIPRouteTargets,

      DIA_NUM_ARR_ELEMS( dia_DoIPTesters ),
      dia_DoIPTesters,

      DIA_NUM_ARR_ELEMS( dia_DoIPTesterRoutes ),
      dia_DoIPTesterRoutes,

      DIA_NUM_ARR_ELEMS( DoIPChannelCreators ),
      DoIPChannelCreators,
   };

   return DoIPConfig;
}

// ----------------------------------------------------------------------------
/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( DoIP_UT, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   mpTestObj->shutdown();

   mpTestObj->configure( mpDoIPConf );
   mpTestObj->shutdown();
}

// ----------------------------------------------------------------------------
/// Description:
///    Verify that getTarget returns a nullptr when targetSA is invalid
///
/// Expected result:
///    Return nullptr
TEST_F( DoIP_UT, getTargetTargetSaInvalid )
{
   mpTestObj->configure( mpDoIPConf );
   EXPECT_EQ( nullptr, mpTestObj->getTarget( 0xFFFFU ) );
}

// ----------------------------------------------------------------------------
/// Description:
///    Test successful execution of configure() when vin is empty
///
/// Expected result:
///    Return nullptr
TEST_F( DoIP_UT, configureSuccessVinEmpty )
{
   DoIPLocalCfg testcfg = { g_doIpProtocolVersion,
                            g_doIpProtocolVersionInv,
                            g_ethernetName,
                            g_ethernetParentName,
                            g_busNumberEthernet,
                            g_port,
                            g_doIpSaLocal,
                            g_eid,
                            g_gid,
                            "",
                            g_useOemSpecificRoutingActRespBytes,
                            g_useGidVinStatusByte,
                            g_aliveCheckResponseTimeout,
                            g_generalInactivityTime,
                            g_initialInactivityTime,
                            g_initialVehicleAnnouncementTime,
                            g_vehicleAnnouncementInterval,
                            g_vehicle_Announcement_Repetition,
                            g_tcpBufferSize,
                            g_tcpMaxRequestSize,
                            g_udpBufferSize };

   mpDoIPConf.localCfg = &testcfg;
   EXPECT_EQ( true, mpTestObj->configure( mpDoIPConf ) );
}

// ----------------------------------------------------------------------------
/// Description:
///    Verify that getRoute returns 0 when routeNumber is invalid
///
/// Expected result:
///    Return 0
TEST_F( DoIP_UT, getRouteRouteNumberInvalid )
{
   EXPECT_EQ( 0, mpTestObj->getRoute( 0xFFFFU ) );
}

// ----------------------------------------------------------------------------
/// Description:
///    Verify that getTester returns 0 when testerSa is invalid
///
/// Expected result:
///    Return 0
TEST_F( DoIP_UT, getTesterTesterSaInvalid )
{
   EXPECT_EQ( 0, mpTestObj->getTester( 0xFFFFU ) );
}

// ----------------------------------------------------------------------------
/// Description:
///    Test successful execution of Constructor EthernetDoIPBus(uint8_t, sockaddr_in, Lock)
///
/// Expected result:
///    Valid object was created
TEST_F( DoIP_UT, constructorEthernetDoIPBusSockaddr )
{
   EthernetDoIPBus*   testBus;
   ukernel::Lock      testLock( "DoIP" );
   struct sockaddr_in testAddr;

   memset( &testAddr, 0, sizeof( struct sockaddr_in ) );

   testBus = new EthernetDoIPBus( g_busNumberEthernet, testAddr, testLock );
   EXPECT_NE( nullptr, testBus );
}

// ----------------------------------------------------------------------------

} // namespace doip

} // namespace dia
