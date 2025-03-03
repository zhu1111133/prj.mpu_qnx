/*!
 * \file
 *
 * \brief      UT for DoIP Stack Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.
#include "dia_CommChannelDoIP.h"
#include <dia_DoIPStack.h>

namespace dia {

namespace doip {

constexpr uint8_t g_doIpProtocolVersion { 0x55U };
constexpr uint8_t g_doIpProtocolVersionInv { 0xAAU };

constexpr uint16_t g_doIpSaLocal { 1863U };
constexpr uint8_t  g_busNumberEthernet { 0U };
constexpr char     g_ethernetName[] = "lo";
constexpr char     g_ethernetParentName[] = "ko";

constexpr uint16_t g_doipTaIsoFuncLocal { 57344U };
constexpr uint16_t g_doIpTaOemFuncLocal { 58368U };

constexpr uint8_t  g_routeNumberLocal { 0U };
constexpr uint16_t g_doIpSaTester { 1895U };
constexpr uint16_t g_numEchoBytesDiagAckNack { 0U };
constexpr uint16_t g_port { 13400U };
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

class DoIPStack_UT
   : public ::testing::Test
{
protected:
   virtual void SetUp();
   virtual void TearDown();
   void createDoIPConfig( DoIPConfig& );

protected:
   std::shared_ptr<dia::doip::DoIPStack> m_pTestObj;
};

void DoIPStack_UT::createDoIPConfig( DoIPConfig& DoIPConfig_obj )
{
   static dia::doip::DoipChannelCreator creator;
   static const DoIPLocalCfg            DoIPLocalCfg = { g_doIpProtocolVersion,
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
   static IDoIPChannelCreator*          DoIPChannelCreators[] = { &creator };

   DoIPConfig_obj.localCfg               = &DoIPLocalCfg;
   DoIPConfig_obj.numDoIPChannelCreators = DIA_NUM_ARR_ELEMS( DoIPChannelCreators );
   DoIPConfig_obj.doIPChannelCreators    = DoIPChannelCreators;
   static const DoIPConfig::TargetSaToRoutingActivationTarget dia_DoIPTargets[] = {
      { g_doIpSaLocal,        { DOIP_LOCAL, g_doIpSaLocal,        0U, 0U, g_busNumberEthernet } },
      { g_doipTaIsoFuncLocal, { DOIP_LOCAL, g_doipTaIsoFuncLocal, 0U, 0U, g_busNumberEthernet } },
      { g_doIpTaOemFuncLocal, { DOIP_LOCAL, g_doIpTaOemFuncLocal, 0U, 0U, g_busNumberEthernet } }
   };

   for( uint8_t iter = 0; iter < DIA_NUM_ARR_ELEMS( dia_DoIPTargets ); iter++ )
   {
      DoIPConfig_obj.m_Targets.push_back( { dia_DoIPTargets[iter].targetSA, { static_cast<DoIP_ChannelType>( dia_DoIPTargets[iter].routingActivationTarget.type ), dia_DoIPTargets[iter].routingActivationTarget.targetSA, dia_DoIPTargets[iter].routingActivationTarget.targetBaseAddr, dia_DoIPTargets[iter].routingActivationTarget.targetAddrExt, dia_DoIPTargets[iter].routingActivationTarget.busNumber } } );
   }
   static const DoIPConfig::RouteNumber_to_RouteCfg dia_DoIPRoutes[] = { { g_routeNumberLocal, false } };

   for( uint8_t iter = 0; iter < DIA_NUM_ARR_ELEMS( dia_DoIPRoutes ); iter++ )
   {
      DoIPConfig_obj.m_Routes.push_back( { dia_DoIPRoutes[iter].routeNumber, dia_DoIPRoutes[iter].bAuthRequ } );
   }
   static const DoIPConfig::RouteNumberToRouteTarget dia_DoIPRouteTargets[] = {
      { g_routeNumberLocal, g_doIpSaLocal        },
      { g_routeNumberLocal, g_doipTaIsoFuncLocal },
      { g_routeNumberLocal, g_doIpTaOemFuncLocal }
   };

   for( uint8_t iter = 0; iter < DIA_NUM_ARR_ELEMS( dia_DoIPRouteTargets ); iter++ )
   {
      DoIPConfig_obj.m_RouteTargets.push_back( { dia_DoIPRouteTargets[iter].routeNumber, dia_DoIPRouteTargets[iter].targetSA } );
   }

   static const DoIPConfig::TesterSaToTesterCfg dia_DoIPTesters[] = { { g_doIpSaTester, g_numEchoBytesDiagAckNack } };

   for( uint8_t iter = 0; iter < DIA_NUM_ARR_ELEMS( dia_DoIPTesters ); iter++ )
   {
      DoIPConfig_obj.m_Testers.push_back( { dia_DoIPTesters[iter].testerSA, dia_DoIPTesters[iter].numEchoBytesDiagAckNack } );
   }
   static const DoIPConfig::TesterSaToRouteNumber dia_DoIPTesterRoutes[] = { { g_doIpSaTester,
      g_routeNumberLocal } };

   for( uint8_t iter = 0; iter < DIA_NUM_ARR_ELEMS( dia_DoIPTesterRoutes ); iter++ )
   {
      DoIPConfig_obj.m_TesterRoutes.push_back( { dia_DoIPTesterRoutes[iter].testerSA, dia_DoIPTesterRoutes[iter].routeNumber } );
   }
}

//-----------------------------------------------------------------------------

void DoIPStack_UT::SetUp()
{
   m_pTestObj = std::make_shared<dia::doip::DoIPStack>();
}

//-----------------------------------------------------------------------------

void DoIPStack_UT::TearDown()
{
   m_pTestObj = nullptr;
}

//-----------------------------------------------------------------------------

/// Description:
///    Test install()
///
/// Expected result:
///    The function install() must return DIA_SUCCESS
TEST_F( DoIPStack_UT, install )
{
   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->install() );
}

/// Description:
///    Test deinstall()
///
/// Expected result:
///    The function deinstall() must return DIA_SUCCESS
TEST_F( DoIPStack_UT, deinstall )
{
   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->deinstall() );
}

/// Description:
///    Test deactivate()
///
/// Expected result:
///    The function deactivate() must return DIA_SUCCESS
TEST_F( DoIPStack_UT, deactivate )
{
   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->deactivate() );
}

/// Description:
///    Test shutdown()
///
/// Expected result:
///    The function shutdown() must return DIA_SUCCESS
TEST_F( DoIPStack_UT, shutdown )
{
   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );
}

/// Description:
///    Test shutdown() when calling setup before
///
/// Expected result:
///    The function shutdown() must return DIA_SUCCESS
TEST_F( DoIPStack_UT, shutdownWithSetup )
{
   DoIPConfig Config;

   DoIPStack_UT::createDoIPConfig( Config );
   Config.localCfg = nullptr;
   EXPECT_EQ( DIA_FAILED, m_pTestObj->setup( Config ) );
   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->shutdown() );
}

/// Description:
///    Test setup(DoIPConfig const& f_Cfg) with localcfg as null.
///
/// Expected result:
///    The function setup(DoIPConfig const& f_Cfg) must return DIA_FAILED
TEST_F( DoIPStack_UT, setup )
{
   DoIPConfig Config;

   DoIPStack_UT::createDoIPConfig( Config );
   Config.localCfg = nullptr;
   EXPECT_EQ( DIA_FAILED, m_pTestObj->setup( Config ) );
}

/// Description:
///    Call setup with invalid DoIPCfg.
///
/// Expected result:
///    Function returns DIA_FAILED.
TEST_F( DoIPStack_UT, setupWithInvalidDoIPCfg )
{
   DoIPCfg l_DoIPCfg;

   l_DoIPCfg.doIPChannelCreators    = nullptr;
   l_DoIPCfg.numDoIPChannelCreators = 0U;
   l_DoIPCfg.numRoutes              = 0U;
   l_DoIPCfg.numRouteTargets        = 0U;
   l_DoIPCfg.numTargets             = 0U;
   l_DoIPCfg.numTesterRoutes        = 0U;
   l_DoIPCfg.numTesters             = 0U;
   l_DoIPCfg.localCfg               = nullptr;

   EXPECT_EQ( nullptr, l_DoIPCfg.localCfg );
   EXPECT_EQ( DIA_FAILED, m_pTestObj->setup( l_DoIPCfg ) );
}

/// Description:
///    Call activate without calling setup before.
///
/// Expected result:
///    Function returns DIA_FAILED.
TEST_F( DoIPStack_UT, activateWithoutSetup )
{
   EXPECT_EQ( DIA_FAILED, m_pTestObj->activate() );
}

} // namespace doip

} // namespace dia
