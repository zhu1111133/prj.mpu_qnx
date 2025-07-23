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
#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_ConfigurationManager.h>
#include <dia_MockEngineServer.h>
#include <dia_MockSession.h>
#include <dia_MockSecurityLevel.h>
#include <dia_MockSessionController.h>
#include <dia_MockEngineManager.h>
#include <dia_MockConfigurationManager.h>
#include <dia_security.h>
#include <dia_LookupKey.h>
#include <dia_EngineServerConfiguration.h>
#include <dia_MockEngineServerConfiguration.h>
#include "dia_defsUds.h"
#include "dia_MessageBufferUDS.h"
#include "dia_ServiceAccessInfo.h"
// #include <dia_MockMicroCoreRealMock.h>  // \ todo: activate again after examining why the test which uses this lets another test fail
using namespace ::testing;
namespace dia {

namespace engine {

using namespace engine::defsUds;

static EngineServerConfiguration::ServiceInfo serviceInfoRep[] = {
//   SID                                        AccessInfo                          DIDlen  SupportedSessions         SupportedSecurityLevels
   { DIA_C_U8_UDS_SID_SESSION_CONTROL,          DIA_C_U8_UDS_SERVICE_SUPPORTED,     0x01, { 0x01, 0x03, 0x60, 0x61 }, {} },
   { DIA_C_U8_UDS_SID_ECU_RESET,                DIA_C_U8_UDS_SERVICE_SUPPORTED,     0x01, { 0x01, 0x03, 0x60, 0x61 }, {} },
   { DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER,  DIA_C_U8_UDS_SERVICE_SUPPORTED,     0x02, { 0x60,0x61 }, {} },
   { DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, DIA_C_U8_UDS_SERVICE_SUPPORTED,     0x02, { 0x03, 0x60,0x61 }, {    } },
   { DIA_C_U8_UDS_SID_READ_MEMORY_BY_ADDRESS,   DIA_C_U8_UDS_SERVICE_SUPPORTED,     0x01, { 0x60,0x61 }, {} },
   { DIA_C_U8_UDS_SID_WRITE_MEMORY_BY_ADDRESS,  DIA_C_U8_UDS_SERVICE_SUPPORTED,     0x01, { 0x03, 0x60,0x61 }, {    } },
   { DIA_C_U8_UDS_SID_IOCONTROL_BY_IDENTIFIER,  DIA_C_U8_UDS_SERVICE_SUPPORTED,     0x02, { 0x03, 0x60,0x61 }, {    } },
   { DIA_C_U8_UDS_SID_ROUTINE_CONTROL,          DIA_C_U8_UDS_SERVICE_SUPPORTED,     0x02, { 0x03, 0x60,0x61 }, {    } },
   { DIA_C_U8_UDS_SID_RESPONSE_ON_EVENT,        DIA_C_U8_UDS_SERVICE_NOT_SUPPORTED, 0x00, {},     {} }
};

static EngineServerConfiguration::ServiceDataItem serviceDataInfoRep[] = {
//   SID                                        DID     DIDlen RunLevel              SupportedSessions           SupportedSecurityLevels
   { DIA_C_U8_UDS_SID_SESSION_CONTROL,          0x0001, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x01, 0x03,                                        0x60 }, { security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE } },
   { DIA_C_U8_UDS_SID_ECU_RESET,                0x0001, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x01, 0x03,                                        0x60 }, { security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE } },
   { DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER,  0x4711, 0x02, DIA_C_U8_RUNLEVEL_1, { 0x01, 0x03,                                  0x60, 0x61 }, { security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE } },
   { DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER,  0x1234, 0x02, DIA_C_U8_RUNLEVEL_1, { 0x03, 0x60,                                        0x61 }, { security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE } },
   { DIA_C_U8_UDS_SID_READ_MEMORY_BY_ADDRESS,   0x0012, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x60,0x61 }, { security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE } },
   { DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, 0x1234, 0x02, DIA_C_U8_RUNLEVEL_1, { 0x03, 0x60,                                        0x61 }, { security::DIA_UID_SECURITY_LEVEL_UNIT_TEST  } },
   { DIA_C_U8_UDS_SID_IOCONTROL_BY_IDENTIFIER,  0x2345, 0x02, DIA_C_U8_RUNLEVEL_1, { 0x03, 0x60,                                        0x61 }, { security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE } },
   { DIA_C_U8_UDS_SID_ROUTINE_CONTROL,          0x3456, 0x02, DIA_C_U8_RUNLEVEL_1, { 0x03, 0x60,                                        0x61 }, { security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE } },
   { DIA_C_U8_UDS_SID_WRITE_MEMORY_BY_ADDRESS,  0x0012, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x01,0x03 }, { security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE } },
   { DIA_C_U8_UDS_SID_WRITE_MEMORY_BY_ADDRESS,  0x0012, 0x01, DIA_C_U8_RUNLEVEL_1, { 0x60,0x61 }, {                                           } },
   { DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER,  0x6789, 0x02, DIA_C_U8_RUNLEVEL_1, { 0x60,0x61 }, { security::DIA_UID_SECURITY_LEVEL_NOT_ACTIVE }, 3, 3, 3, 3 }
};

//-----------------------------------------------------------------------------

class dia_MyTestEngineServerConfiguration
   : public EngineServerConfiguration
{
public:
   //! class constructor
   dia_MyTestEngineServerConfiguration( void )
      : EngineServerConfiguration( "TestEngSerProvConf" ),
        mRunResult( DIA_SUCCESS )
   {
   }

   //! class destructor
   ~dia_MyTestEngineServerConfiguration() override
   {
   }

   //! load the configuration
   virtual tDiaResult loadConfiguration( void )
   {
      return mRunResult;
   }

   void setReturnValueOfLoadConfigurationMethod( tDiaResult retCode )
   {
      mRunResult = retCode;
   }

   virtual tDiaResult mock_loadSessions( const std::vector<uint8_t>& vec )
   {
      return EngineServerConfiguration::loadSessions( vec );
   }

   virtual tDiaResult mock_loadSessions( std::vector<std::string> const& f_ConfigPath )
   {
      return EngineServerConfiguration::loadSessions( f_ConfigPath );
   }

   virtual tDiaResult mock_loadServiceInfo( const std::vector<EngineServerConfiguration::ServiceInfo>& srvInfoRep )
   {
      return EngineServerConfiguration::loadServiceInfo( srvInfoRep );
   }

   virtual tDiaResult mock_loadServiceInfo( const std::vector<ServiceDataItem>& srvDataRep )
   {
      return EngineServerConfiguration::loadServiceInfo( srvDataRep );
   }

   virtual tDiaResult mock_loadServiceInfo( std::vector<std::string> const& f_ConfigTreePath )
   {
      return EngineServerConfiguration::loadServiceInfo( f_ConfigTreePath );
   }

   virtual const std::map<uint8_t, std::shared_ptr<ServiceAccessInfo>>& mock_getServiceInfoRepository( void ) const
   {
      return mServiceRep;
   }

   virtual const std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>>& mock_getServiceDataRepository() const
   {
      return mSubFuncRep;
   }

   void mock_loadSessionTimingParameters( t_SessionTimingParameterMap const& f_SessionTimingParametersMap )
   {
      return EngineServerConfiguration::loadSessionTimingParameters( f_SessionTimingParametersMap );
   }

   void mock_loadSessionTimingParameters( std::vector<std::string> const& f_ConfigTreePath )
   {
      return EngineServerConfiguration::loadSessionTimingParameters( f_ConfigTreePath );
   }

   tDiaResult mock_updateSessions( std::vector<uint8_t> const& f_SupportedSessions )
   {
      return EngineServerConfiguration::updateSessions( f_SupportedSessions );
   }

   tDiaResult mock_updateSessions( std::vector<std::string> const& f_ConfigTreePath )
   {
      return EngineServerConfiguration::updateSessions( f_ConfigTreePath );
   }

   uint32_t mock_calcSubFuncKey( std::shared_ptr<ServiceAccessInfo> const& f_Key ) const
   {
      return EngineServerConfiguration::calcSubFuncKey( f_Key );
   }

protected:
   //!
   tDiaResult mRunResult { DIA_SUCCESS };
};

//-----------------------------------------------------------------------------

class UTEngineServerConfiguration
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   void loadLookupInformation()
   {
      m_testObj_p->mock_loadSessions( *mpSupportedSessions );
      m_testObj_p->mock_loadServiceInfo( mSrvInfoRep );
      m_testObj_p->mock_loadServiceInfo( mSrvDataRep );
   }

   SessionController* fakeGetSessionController() const;

protected:
   dia_MyTestEngineServerConfiguration* m_testObj_p;
   dia_MockEngineServer*                mpMockEngineServer;
   std::vector<uint8_t>*                mpSupportedSessions;
   t_SessionTimingParameterMap*         mpSessionTimingParameters;

   dia_MockSessionController* mpMockSessionController;

   std::vector<EngineServerConfiguration::ServiceInfo>     mSrvInfoRep;
   std::vector<EngineServerConfiguration::ServiceDataItem> mSrvDataRep;

   static constexpr uint16_t mParameter1234 { 0x1234U };
   static constexpr uint16_t mParameter2345 { 0x2345U };
   static constexpr uint16_t mParameter3456 { 0x3456U };
   static constexpr uint16_t mParameter5678 { 0x5678U };

   static constexpr uint8_t  mParameter01 { 0x01U };
   static constexpr uint16_t mParameter0001 { 0x0001U };
   static constexpr uint16_t mParameter0002 { 0x0002U };
   static constexpr uint16_t mParameter00EE { 0x00EEU };
   static constexpr uint16_t mParameter0012 { 0x0012U };
   static constexpr uint16_t mParameter0034 { 0x0034U };
   static constexpr uint16_t mParameter6789 { 0x6789U };
};

//-----------------------------------------------------------------------------

void UTEngineServerConfiguration::SetUp()
{
   m_testObj_p = new dia_MyTestEngineServerConfiguration;
   ASSERT_NE( nullptr, m_testObj_p );

   auto pConfigurationManager { dia::ukernel::getInstanceOfConfigurationManager() };
   auto cfgItemDCM { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   auto cfgItemServiceTable { std::make_unique<ukernel::ConfigurationItem>( "ServiceTable" ) };
   auto cfgItemDiagnosticSession { std::make_unique<ukernel::ConfigurationItem>( std::to_string( dia::engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) ) };

   cfgItemDiagnosticSession->setAttributeByID( "SessionId", static_cast<uint8_t>( dia::engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );
   cfgItemServiceTable->addChild( cfgItemDiagnosticSession );
   cfgItemDCM->addChild( cfgItemServiceTable );

   std::unique_ptr<ukernel::Configuration> upCfg { std::make_unique<ukernel::Configuration>( "dia_UTDiagnosticSession_Test" ) };

   upCfg->addConfigItem( cfgItemDCM );
   pConfigurationManager->addConfiguration( "dia_UTDiagnosticSession_Test_Config", std::move( upCfg ) );

   std::string const                       configName { "ROOT_Config_Test" };
   std::unique_ptr<ukernel::Configuration> config { std::make_unique<ukernel::Configuration>( configName ) };

   std::unique_ptr<ukernel::ConfigurationItem> configItem_RootTPLayer { std::make_unique<ukernel::ConfigurationItem>( "TPLayer" ) };
   std::unique_ptr<ukernel::ConfigurationItem> configItem_CommChannels { std::make_unique<ukernel::ConfigurationItem>( "CommChannels" ) };
   std::unique_ptr<ukernel::ConfigurationItem> configItem_CommChannelDoIP { std::make_unique<ukernel::ConfigurationItem>( "CommChannelDoIP" ) };

   configItem_CommChannelDoIP->setAttributeByID( "FactoryMethod", std::string( "FactoryMethodCommChannelDoIP" ) );
   configItem_CommChannels->addChild( configItem_CommChannelDoIP );
   configItem_RootTPLayer->addChild( configItem_CommChannels );
   config->addConfigItem( configItem_RootTPLayer );
   pConfigurationManager->addConfiguration( "ROOT_Config_Test_Config", std::move( config ) );

   mpSupportedSessions = new std::vector<uint8_t>;
   mpSupportedSessions->push_back( DIA_C_U8_UDS_SESSION_DEFAULT );
   mpSupportedSessions->push_back( DIA_C_U8_UDS_SESSION_EXTENDED );
   mpSupportedSessions->push_back( DIA_C_U8_UDS_SESSION_RBCM_PRODUCTION );
   mpSupportedSessions->push_back( DIA_C_U8_UDS_SESSION_RBCM_ADR );
   // m_testObj_p->mock_loadSessions(*mpSupportedSessions);

   mpSessionTimingParameters                                            = new t_SessionTimingParameterMap;
   ( *mpSessionTimingParameters )[DIA_C_U8_UDS_SESSION_DEFAULT]         = SessionTimingParameter( 50U, 5000U, 10U, 500U );
   ( *mpSessionTimingParameters )[DIA_C_U8_UDS_SESSION_EXTENDED]        = SessionTimingParameter( 50U, 5000U, 10U, 500U );
   ( *mpSessionTimingParameters )[DIA_C_U8_UDS_SESSION_RBCM_PRODUCTION] = SessionTimingParameter( 50U, 5000U, 10U, 500U );
   ( *mpSessionTimingParameters )[DIA_C_U8_UDS_SESSION_RBCM_ADR]        = SessionTimingParameter( 50U, 5000U, 10U, 500U );

   size_t const serviceRepSize { sizeof( serviceInfoRep ) / sizeof( serviceInfoRep[0U] ) };

   mSrvInfoRep.clear();
   mSrvInfoRep.insert( mSrvInfoRep.end(), &serviceInfoRep[0U], &serviceInfoRep[serviceRepSize] );

   size_t const subfuncRepSize { sizeof( serviceDataInfoRep ) / sizeof( serviceDataInfoRep[0U] ) };

   mSrvDataRep.clear();
   mSrvDataRep.insert( mSrvDataRep.end(), &serviceDataInfoRep[0U], &serviceDataInfoRep[subfuncRepSize] );

   mpMockEngineServer = new dia_MockEngineServer( "dia_MockEngineServer", *m_testObj_p );
   ASSERT_NE( nullptr, mpMockEngineServer );
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTEngineServerConfiguration::fakeGetSessionController ) );

   mpMockSessionController = new dia_MockSessionController( *mpMockEngineServer );
   ASSERT_NE( nullptr, mpMockSessionController );

   EXPECT_CALL( *mpMockSessionController, addListener( testing::An<ISessionListener*>() ) ).Times( testing::AtLeast( 0 ) );

   tDiaResult result { mpMockSessionController->loadSessions( *mpSupportedSessions, *mpSessionTimingParameters ) };

   EXPECT_EQ( DIA_SUCCESS, result );
}

//-------------------------------------------------------------------------

void UTEngineServerConfiguration::TearDown()
{
   delete mpSupportedSessions;
   mpSupportedSessions = nullptr;
   delete mpSessionTimingParameters;
   mpSessionTimingParameters = nullptr;
   delete m_testObj_p;
   m_testObj_p = nullptr;
   delete mpMockEngineServer;
   mpMockEngineServer = nullptr;
   delete mpMockSessionController;
   mpMockSessionController = nullptr;
}

/*!
 *
 * method for invoking method getSessionController() of dia_MockEngineServer
 *
 * \return     returns a pointer to m_pMockSessionController
 *
 * \ingroup    dia_Conversation
 *
 */
SessionController* UTEngineServerConfiguration::fakeGetSessionController() const
{
   return mpMockSessionController;
}

// ----------------------------------------------------------------------------

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTEngineServerConfiguration, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   m_testObj_p->mock_loadSessionTimingParameters( *mpSessionTimingParameters );
}

//-----------------------------------------------------------------------------

/// Description:
///    Update Session call with wrong configuration path.
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTEngineServerConfiguration, loadSessionTimingParameters_wrongPath )
{
   std::vector<std::string> confPath { "doesNotExist" };

   m_testObj_p->mock_loadSessionTimingParameters( confPath );
}

//-----------------------------------------------------------------------------
// This UT tests the empty constructor of the class EngineServerConfiguration::ServiceDataItem
TEST_F( UTEngineServerConfiguration, emptyConstructor )
{
   auto testObj_sp = std::make_shared<EngineServerConfiguration::ServiceDataItem>();
}

//-----------------------------------------------------------------------------

/// Description:
///    Update Session call with wrong configuration path.
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTEngineServerConfiguration, updateSessions_wrongPath )
{
   std::vector<std::string> confPath { "doesNotExist" };

   EXPECT_EQ( DIA_FAILED, m_testObj_p->updateSessions( confPath ) );
}

//-----------------------------------------------------------------------------

/// Description:
///    Update Session call with empty vector list.
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTEngineServerConfiguration, updateSessions_emptySessionList )
{
   std::vector<uint8_t> sessions {};

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->updateSessions( sessions ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, loadAndGetSupportedSessions )
{
   m_testObj_p->mock_loadSessions( *mpSupportedSessions );
   std::vector<uint8_t> const& sessionVec = m_testObj_p->getSessions();

   ASSERT_EQ( 4U, sessionVec.size() );
   ASSERT_EQ( DIA_C_U8_UDS_SESSION_DEFAULT, sessionVec.at( 0 ) );
   ASSERT_EQ( DIA_C_U8_UDS_SESSION_EXTENDED, sessionVec.at( 1 ) );
   ASSERT_EQ( DIA_C_U8_UDS_SESSION_RBCM_PRODUCTION, sessionVec.at( 2 ) );
   ASSERT_EQ( DIA_C_U8_UDS_SESSION_RBCM_ADR, sessionVec.at( 3 ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, loadServiceInfo_ServiceInfoItems )
{
   m_testObj_p->mock_loadServiceInfo( mSrvInfoRep );

   const std::map<uint8_t, std::shared_ptr<ServiceAccessInfo>>& serviceRep = m_testObj_p->mock_getServiceInfoRepository();

   // one service is not supported therefore we should only find two entries
   ASSERT_EQ( 8U, serviceRep.size() );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, loadServiceInfo_ConfigTree )
{
   std::vector<std::string> path;

   path.push_back( "empty" );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_p->mock_loadServiceInfo( path ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, loadServiceInfo_ServiceDataItems )
{
   m_testObj_p->mock_loadServiceInfo( mSrvDataRep );

   const std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>>& serviceRep = m_testObj_p->mock_getServiceDataRepository();

   // check number of services
   ASSERT_EQ( 10U, serviceRep.size() );
}

//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, querySubFuncIDs_read0x22HighBytes_expectMatchList )
{
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList UT PREPARATION ." );

   loadLookupInformation();

   std::vector<uint8_t> availableDIDs;

   dia_MockSession* mpMockSession = new dia_MockSession( 0x01, *mpMockEngineServer );

   //   EXPECT_CALL(*mpMockSession, getActiveSessionID()).WillRepeatedly(testing::Return(DIA_C_U8_UDS_SESSION_DEFAULT));

   m_testObj_p->querySubFuncIDs( mpMockSession, 0x22, availableDIDs, 0xFFFF );

   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list has size %d .", availableDIDs.size() );
   EXPECT_EQ( 1U, availableDIDs.size() );  // fix coding to one because of one fitting element SID 0x22 und
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list[%d] = 0x%02x .", 0, availableDIDs.at( 0 ) );
   EXPECT_EQ( 0x47, availableDIDs.at( 0 ) );

   delete mpMockSession;
   mpMockSession = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, querySubFuncIDs_read0x22LowBytesOfHighByte0x47 )
{
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList UT PREPARATION ." );

   loadLookupInformation();

   std::vector<uint8_t> availableDIDs;

   dia_MockSession* mpMockSession = new dia_MockSession( 0x01, *mpMockEngineServer );

   //   EXPECT_CALL(*mpMockSession, getActiveSessionID()).WillRepeatedly(testing::Return(DIA_C_U8_UDS_SESSION_DEFAULT));

   m_testObj_p->querySubFuncIDs( mpMockSession, 0x22, availableDIDs, 0x47FF );

   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list has size %d .", availableDIDs.size() );
   EXPECT_EQ( 1U, availableDIDs.size() );  // fix coding to one because of one fitting element SID 0x22 und
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list[%d] = 0x%02x .", 0, availableDIDs.at( 0 ) );
   EXPECT_EQ( 0x11, availableDIDs.at( 0 ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, querySubFuncIDs_read0x2EHighBytes_expectMatchList )
{
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList UT PREPARATION ." );

   loadLookupInformation();

   std::vector<uint8_t> availableDIDs;

   dia_MockSession* mpMockSession = new dia_MockSession( 0x03, *mpMockEngineServer );

   //   EXPECT_CALL(*mpMockSession, getActiveSessionID()).WillRepeatedly(testing::Return(DIA_C_U8_UDS_SESSION_DEFAULT));

   m_testObj_p->querySubFuncIDs( mpMockSession, 0x2E, availableDIDs, 0xFFFF );

   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list has size %d .", availableDIDs.size() );
   EXPECT_EQ( 1U, availableDIDs.size() );
   // fix coding to one because of one fitting element SID 0x22 und
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list[%d] = 0x%02x .", 0, availableDIDs.at( 0 ) );
   EXPECT_EQ( 0x12, availableDIDs.at( 0 ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, querySubFuncIDs_read0x2ELowBytesOfHighByte0x12 )
{
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList UT PREPARATION ." );

   loadLookupInformation();

   std::vector<uint8_t> availableDIDs;

   dia_MockSession* mpMockSession = new dia_MockSession( 0x03, *mpMockEngineServer );

   //   EXPECT_CALL(*mpMockSession, getActiveSessionID()).WillRepeatedly(testing::Return(DIA_C_U8_UDS_SESSION_DEFAULT));

   m_testObj_p->querySubFuncIDs( mpMockSession, 0x2E, availableDIDs, 0x12FF );

   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list has size %d .", availableDIDs.size() );
   EXPECT_EQ( 1U, availableDIDs.size() );
   // fix coding to one because of one fitting element SID 0x22 und
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list[%d] = 0x%02x .", 0, availableDIDs.at( 0 ) );
   EXPECT_EQ( 0x34, availableDIDs.at( 0 ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, querySubFuncIDs_read0x2FHighBytes_expectMatchList )
{
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList UT PREPARATION ." );

   loadLookupInformation();

   std::vector<uint8_t> availableDIDs;

   dia_MockSession* mpMockSession = new dia_MockSession( 0x03, *mpMockEngineServer );

   //   EXPECT_CALL(*mpMockSession, getActiveSessionID()).WillRepeatedly(testing::Return(DIA_C_U8_UDS_SESSION_DEFAULT));

   m_testObj_p->querySubFuncIDs( mpMockSession, 0x2F, availableDIDs, 0xFFFF );

   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list has size %d .", availableDIDs.size() );
   EXPECT_EQ( 1U, availableDIDs.size() );
   // fix coding to one because of one fitting element SID 0x22 und
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list[%d] = 0x%02x .", 0, availableDIDs.at( 0 ) );
   EXPECT_EQ( 0x23, availableDIDs.at( 0 ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, querySubFuncIDs_read0x2FLowBytesOfHighByte0x23 )
{
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList UT PREPARATION ." );

   loadLookupInformation();

   std::vector<uint8_t> availableDIDs;

   dia_MockSession* mpMockSession = new dia_MockSession( 0x03, *mpMockEngineServer );

   //   EXPECT_CALL(*mpMockSession, getActiveSessionID()).WillRepeatedly(testing::Return(DIA_C_U8_UDS_SESSION_DEFAULT));

   m_testObj_p->querySubFuncIDs( mpMockSession, 0x2F, availableDIDs, 0x23FF );

   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list has size %d .", availableDIDs.size() );
   EXPECT_EQ( 1U, availableDIDs.size() );
   // fix coding to one because of one fitting element SID 0x22 und
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list[%d] = 0x%02x .", 0, availableDIDs.at( 0 ) );
   EXPECT_EQ( 0x45, availableDIDs.at( 0 ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, querySubFuncIDs_read0x31HighBytes_expectMatchList )
{
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList UT PREPARATION ." );

   loadLookupInformation();

   std::vector<uint8_t> availableDIDs;

   dia_MockSession* mpMockSession = new dia_MockSession( 0x03, *mpMockEngineServer );

   //   EXPECT_CALL(*mpMockSession, getActiveSessionID()).WillRepeatedly(testing::Return(DIA_C_U8_UDS_SESSION_DEFAULT));

   m_testObj_p->querySubFuncIDs( mpMockSession, 0x31, availableDIDs, 0xFFFF );

   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list has size %d .", availableDIDs.size() );
   EXPECT_EQ( 1U, availableDIDs.size() );
   // fix coding to one because of one fitting element SID 0x22 und
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list[%d] = 0x%02x .", 0, availableDIDs.at( 0 ) );
   EXPECT_EQ( 0x34, availableDIDs.at( 0 ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, querySubFuncIDs_read0x31LowBytesOfHighByte0x34 )
{
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList UT PREPARATION ." );

   loadLookupInformation();

   std::vector<uint8_t> availableDIDs;

   dia_MockSession* mpMockSession = new dia_MockSession( 0x03, *mpMockEngineServer );

   //   EXPECT_CALL(*mpMockSession, getActiveSessionID()).WillRepeatedly(testing::Return(DIA_C_U8_UDS_SESSION_DEFAULT));

   m_testObj_p->querySubFuncIDs( mpMockSession, 0x31, availableDIDs, 0x34FF );

   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list has size %d .", availableDIDs.size() );
   EXPECT_EQ( 1U, availableDIDs.size() );
   // fix coding to one because of one fitting element SID 0x22 und
   DIA_TR_INF( "querySubFuncIDs_readHighBytes_expectMatchList response list[%d] = 0x%02x .", 0, availableDIDs.at( 0 ) );
   EXPECT_EQ( 0x56, availableDIDs.at( 0 ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, loadSessions_string_doesNotExist )
{
   std::vector<std::string> inputSeesions { "doesNotExist" };

   EXPECT_NE( DIA_SUCCESS, m_testObj_p->mock_loadSessions( inputSeesions ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, loadSessions_string_exist )
{
   std::vector<std::string> inputSeesions { "DCM", "ServiceTable" };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->mock_loadSessions( inputSeesions ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, loadSessionTimingParameters_string_exist )
{
   std::vector<std::string> inputSeesions { "DCM", "ServiceTable" };

   m_testObj_p->mock_loadSessionTimingParameters( inputSeesions );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, updateSessions )
{
   std::vector<uint8_t> supportedSessions = { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->mock_updateSessions( supportedSessions ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, updateSessions_existingSessions )
{
   std::vector<uint8_t> supportedSessions { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->mock_updateSessions( supportedSessions ) );
   // now the sessions exist
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->mock_updateSessions( supportedSessions ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, updateSessions_case_1 )
{
   std::vector<std::string> inputSeesions { "TPLayer", "CommChannels" };

   EXPECT_EQ( DIA_FAILED, m_testObj_p->mock_updateSessions( inputSeesions ) );
}

//-----------------------------------------------------------------------------
#if 0 // \todo: disabled because of some strange interference with UTCorePluginEngines.setupWithValidMicroCore which then gives a segmenation fault
TEST_F( UTEngineServerConfiguration, DISABLED_updateSessions_case_1_validMicroCore )
{
   // prepare MockMicroCore
   t_CreateInstanceOfMicroCoreFP  m_orgCreateInstanceOfMicroCore_fp { nullptr };
   t_GetInstanceOfMicroCoreFP     m_orgGetInstanceOfMicroCore_fp { nullptr };
   t_ReleaseInstanceOfMicroCoreFP m_orgReleaseInstanceOfMicroCore_fp { nullptr };

   getMicroCoreFunctionPointers( m_orgCreateInstanceOfMicroCore_fp, m_orgGetInstanceOfMicroCore_fp, m_orgReleaseInstanceOfMicroCore_fp );
   setMicroCoreFunctionPointers( UTcreateInstanceOfMicroCoreRealMock, UTgetInstanceOfMicroCoreRealMock, UTreleaseInstanceOfMicroCoreRealMock );

   // create mock object and  add test factory method
   ukernel::MockMicroCore::s_mockMicroCore_p = new MockMicroCore;

   // prepare expected calls
   EXPECT_CALL( *ukernel::MockMicroCore::s_mockMicroCore_p, getInstanceOfMicroCore() ).WillRepeatedly( Return( ukernel::MockMicroCore::s_mockMicroCore_p ) );

   std::vector<std::string> inputSeesions { "TPLayer", "CommChannels" };

   EXPECT_EQ( DIA_FAILED, m_testObj_p->mock_updateSessions( inputSeesions ) );

   // cleanup and restore original state of MockConfigurationManager and MockMicroCore
   delete ukernel::MockMicroCore::s_mockMicroCore_p;
   ukernel::MockMicroCore::s_mockMicroCore_p = nullptr;

   // restore the mock
   setMicroCoreFunctionPointers( m_orgCreateInstanceOfMicroCore_fp, m_orgGetInstanceOfMicroCore_fp, m_orgReleaseInstanceOfMicroCore_fp );
}
#endif

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, loadServiceInfo )
{
   std::vector<std::string> loadServiceInfo { "DCM", "ServiceTable" };

   EXPECT_EQ( DIA_E_NOT_FOUND, m_testObj_p->mock_loadServiceInfo( loadServiceInfo ) );
}

//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------

/// Description:
///    Test function getSubFunctionConfiguration
///
/// Expected result:
///    Function returns correct map information.
TEST_F( UTEngineServerConfiguration, test_getSubFunctionConfiguration )
{
   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> l_subfuncConfig = m_testObj_p->getSubFunctionConfiguration();

   EXPECT_EQ( 0U, l_subfuncConfig.size() );

   loadLookupInformation();
   ASSERT_EQ( 10U, m_testObj_p->getSubFunctionConfiguration().size() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test function getManufacturerPermissionCheckValue
///
/// Expected result:
///    Function returns correct value.
TEST_F( UTEngineServerConfiguration, test_getManufacturerPermissionCheckValue )
{
   EXPECT_FALSE( m_testObj_p->getManufacturerPermissionCheckValue() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test function getSupplierPermissionCheckValue
///
/// Expected result:
///    Function returns correct value.
TEST_F( UTEngineServerConfiguration, test_getSupplierPermissionCheckValue )
{
   EXPECT_FALSE( m_testObj_p->getSupplierPermissionCheckValue() );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test functions updateServiceInfo, getServiceInfos and isServiceAllowed
///
/// Expected result:
///    Functions fill correct values.
TEST_F( UTEngineServerConfiguration, test_updateServiceInfo )
{
   std::map<uint8_t, std::shared_ptr<ServiceAccessInfo>> l_srvInfo;

   l_srvInfo[0U] = nullptr;
   l_srvInfo[1U] = std::make_shared<ServiceAccessInfo>();
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->updateServiceInfo( l_srvInfo ) );

   std::vector<ServiceAccessInfo const*> l_accessInfos;

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->getServiceInfos( l_accessInfos ) );
   ASSERT_EQ( 1U, l_accessInfos.size() );
   EXPECT_EQ( 0xFFU, l_accessInfos[0U]->getServiceID() );

   std::vector<uint8_t>                            l_sessions;
   std::vector<UID>                                l_secLevels;
   std::vector<std::shared_ptr<ServiceAccessInfo>> l_srvInfoVec;

   l_srvInfoVec.push_back( std::make_shared<ServiceAccessInfo>( 3U, 3U, l_sessions, l_secLevels ) );
   l_srvInfoVec.push_back( std::make_shared<ServiceAccessInfo>( 4U, 4U, l_sessions, l_secLevels ) );
   l_srvInfoVec.push_back( nullptr );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->updateServiceInfo( l_srvInfoVec ) );

   l_accessInfos.clear();
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->getServiceInfos( l_accessInfos ) );
   ASSERT_EQ( 3U, l_accessInfos.size() );
   EXPECT_EQ( 3U, l_accessInfos[0U]->getServiceID() );
   EXPECT_EQ( 4U, l_accessInfos[1U]->getServiceID() );
   EXPECT_EQ( 0xFFU, l_accessInfos[2U]->getServiceID() );

   // service 2 does not exist
//   EXPECT_EQ( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED, m_testObj_p->isServiceAllowed( 2U, 100U, 1U ) );

//   // service 3 exists, but has no sessions
//   EXPECT_EQ( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION, m_testObj_p->isServiceAllowed( 3U, 100U, 1U ) );
}

//-----------------------------------------------------------------------------

/// Description:
///    Test functions updateServiceSubfunctionInfo and getSubfunctionInfos
///
/// Expected result:
///    Functions fill correct values.
TEST_F( UTEngineServerConfiguration, test_updateServiceSubfunctionInfo )
{
   std::vector<uint8_t> l_sessions;
   // TODO: This UT should be debugged to get rid of the TODOs
// TODO   l_sessions.push_back(1);
// TODO   l_sessions.push_back(2);
   std::vector<UID> l_secLevels;

   std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>                     l_srvInfoEmpty;
   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> l_srvSubfuncInfoWithEmptyElem;

   l_srvSubfuncInfoWithEmptyElem[0U] = std::move( l_srvInfoEmpty );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->updateServiceSubfunctionInfo( l_srvSubfuncInfoWithEmptyElem ) );

   std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>> l_srvInfo;

   l_srvInfo[0U] = nullptr;
   l_srvInfo[1U] = std::make_shared<ServiceAccessInfo>( 3U, 3U, l_sessions, l_secLevels );
   l_srvInfo[2U] = std::make_shared<ServiceAccessInfo>( 4U, 4U, l_sessions, l_secLevels );
   l_srvInfo[3U] = std::make_shared<ServiceAccessInfo>();

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> l_srvSubfuncInfo;

   l_srvSubfuncInfo[0U] = std::move( l_srvInfo );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->updateServiceSubfunctionInfo( l_srvSubfuncInfo ) );

   std::vector<ServiceAccessInfo> l_accessInfos;

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->getSubfunctionInfos( l_accessInfos ) );
   ASSERT_EQ( 3U, l_accessInfos.size() );

   EXPECT_EQ( 3U, l_accessInfos[0U].getServiceID() );
   EXPECT_EQ( 4U, l_accessInfos[1U].getServiceID() );
   EXPECT_EQ( 0xFFU, l_accessInfos[2U].getServiceID() );

//   // service 2 does not exist
//   EXPECT_EQ( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED, m_testObj_p->isServiceAllowed( 2U, 100U, 1U ) );
//
//   // service 3 exists, but has no sessions TODO: correct return value?
//   EXPECT_EQ( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED, m_testObj_p->isServiceAllowed( 3U, 100U, 1U ) );
//
   uint8_t   l_parameter { 3U };
   LookupKey l_keyPresent( 3U, l_parameter );

   l_parameter = 5U;
   LookupKey            l_keyNotPresent( 5U, l_parameter );
   std::vector<uint8_t> l_supportedSessions;

   EXPECT_EQ( DIA_FAILED, m_testObj_p->querySessions( l_keyNotPresent, l_supportedSessions ) );
   EXPECT_EQ( 0U, l_supportedSessions.size() );
// TODO   EXPECT_EQ(DIA_SUCCESS, m_testObj_p->querySessions(l_keyPresent, l_supportedSessions));
// TODO   EXPECT_EQ(2U, l_supportedSessions.size());
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, test_functionsWhichHandleExisting_mSubFuncRep )
{
   std::vector<uint8_t> sessions;
   std::vector<UID>     secLevels;

   std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>                     srvInfoEmpty;
   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> srvSubfuncInfoWithEmptyElem;

   srvSubfuncInfoWithEmptyElem[0U] = std::move( srvInfoEmpty );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->updateServiceSubfunctionInfo( srvSubfuncInfoWithEmptyElem ) );

   std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>> srvInfo;

   srvInfo[0U] = nullptr;
   srvInfo[1U] = std::make_shared<ServiceAccessInfo>( DIA_C_U8_UDS_SID_SESSION_CONTROL, 3U, sessions, secLevels );
   srvInfo[2U] = std::make_shared<ServiceAccessInfo>( 4U, 0U, 2U, 1U, sessions, secLevels );
   srvInfo[3U] = std::make_shared<ServiceAccessInfo>();

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> srvSubfuncInfo;

   srvSubfuncInfo[0U] = std::move( srvInfo );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->updateServiceSubfunctionInfo( srvSubfuncInfo ) );

   std::vector<ServiceAccessInfo> accessInfos;

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->getSubfunctionInfos( accessInfos ) );
   ASSERT_EQ( 3U, accessInfos.size() );

   EXPECT_EQ( 4U, accessInfos[0U].getServiceID() );
   EXPECT_EQ( DIA_C_U8_UDS_SID_SESSION_CONTROL, accessInfos[1U].getServiceID() );
   EXPECT_EQ( 0xFFU, accessInfos[2U].getServiceID() );

   // fill mSubFuncRep with some data
   std::vector<EngineServerConfiguration::ServiceInfo> serviceInfo;

   EngineServerConfiguration::ServiceInfo initialServiceInfo;

   initialServiceInfo.mSID                   = 0x4U;
   initialServiceInfo.mAccessInfo            = 1U;
   initialServiceInfo.mDIDLen                = 1U;
   initialServiceInfo.mSupportedSessions[0U] = 1U;

   serviceInfo.push_back( initialServiceInfo );

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->mock_loadServiceInfo( serviceInfo ) );
   EXPECT_EQ( 1U, serviceInfo.size() );

   // test getSubFunctionConfiguration
   std::vector<uint8_t> byteBuffer { 4U, 4U, 0U };  // 4U is existing subfunction
   MessageBufferUDS     msgBuffer( byteBuffer, nullptr );
   uint8_t              sessionId { DIA_C_U8_UDS_SESSION_EXTENDED };
   tDiaResult           errorCode { DIA_SUCCESS };

   EXPECT_EQ( nullptr, m_testObj_p->getSubFunctionConfiguration( msgBuffer, sessionId, errorCode ) );
   EXPECT_EQ( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION, errorCode );
   errorCode = DIA_SUCCESS;

   sessionId = DIA_C_U8_UDS_SESSION_PROGRAMMING;
   // test getSubFunctionConfiguration with existing sessionId
   EXPECT_NE( nullptr, m_testObj_p->getSubFunctionConfiguration( msgBuffer, sessionId, errorCode ) );
   EXPECT_EQ( DIA_SUCCESS, errorCode );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, test_functionsWhichHandleExisting_mSubFuncRep_For_Srv_DIA_C_U8_UDS_SID_SESSION_CONTROL )
{
   std::vector<uint8_t> sessions;
   std::vector<UID>     secLevels;

   std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>                     srvInfoEmpty;
   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> srvSubfuncInfoWithEmptyElem;

   srvSubfuncInfoWithEmptyElem[0U] = std::move( srvInfoEmpty );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->updateServiceSubfunctionInfo( srvSubfuncInfoWithEmptyElem ) );

   std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>> srvInfo;

   srvInfo[0U] = nullptr;
   srvInfo[1U] = std::make_shared<ServiceAccessInfo>( DIA_C_U8_UDS_SID_SESSION_CONTROL, 0U, 2U, 3U, sessions, secLevels );
   srvInfo[2U] = std::make_shared<ServiceAccessInfo>( 4U, 0U, 2U, 1U, sessions, secLevels );
   srvInfo[3U] = std::make_shared<ServiceAccessInfo>();

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> srvSubfuncInfo;

   srvSubfuncInfo[0U] = std::move( srvInfo );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->updateServiceSubfunctionInfo( srvSubfuncInfo ) );

   std::vector<ServiceAccessInfo> accessInfos;

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->getSubfunctionInfos( accessInfos ) );
   ASSERT_EQ( 3U, accessInfos.size() );

   EXPECT_EQ( 4U, accessInfos[0U].getServiceID() );
   EXPECT_EQ( DIA_C_U8_UDS_SID_SESSION_CONTROL, accessInfos[1U].getServiceID() );
   EXPECT_EQ( 0xFFU, accessInfos[2U].getServiceID() );

   // fill mSubFuncRep with some data
   std::vector<EngineServerConfiguration::ServiceInfo> serviceInfo;

   EngineServerConfiguration::ServiceInfo initialServiceInfo;

   initialServiceInfo.mSID                   = 0x4U;
   initialServiceInfo.mAccessInfo            = 1U;
   initialServiceInfo.mDIDLen                = 1U;
   initialServiceInfo.mSupportedSessions[0U] = 1U;

   serviceInfo.push_back( initialServiceInfo );

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->mock_loadServiceInfo( serviceInfo ) );
   EXPECT_EQ( 1U, serviceInfo.size() );

   // test getSubFunctionConfiguration
   std::vector<uint8_t> byteBuffer { DIA_C_U8_UDS_SID_SESSION_CONTROL, 1U, 0U };  // DIA_C_U8_UDS_SID_SESSION_CONTROL is existing subfunction
   MessageBufferUDS     msgBuffer( byteBuffer, nullptr );
   uint8_t              sessionId { DIA_C_U8_UDS_SESSION_EXTENDED };
   tDiaResult           errorCode { DIA_SUCCESS };

   EXPECT_EQ( nullptr, m_testObj_p->getSubFunctionConfiguration( msgBuffer, sessionId, errorCode ) );
   EXPECT_EQ( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION, errorCode );
   errorCode = DIA_SUCCESS;

   // test updateSessions
   std::vector<uint8_t> supportedSessions { DIA_C_U8_UDS_SESSION_INVALID, DIA_C_U8_UDS_SESSION_DEFAULT, DIA_C_U8_UDS_SESSION_PROGRAMMING, DIA_C_U8_UDS_SESSION_EXTENDED };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->updateSessions( supportedSessions ) );

   // test getSubFunctionConfiguration with now existing sessionId
   EXPECT_NE( nullptr, m_testObj_p->getSubFunctionConfiguration( msgBuffer, sessionId, errorCode ) );
   EXPECT_EQ( DIA_SUCCESS, errorCode );
}

//-----------------------------------------------------------------------------

// This UT tests some functions where m_conversationManager_sp is nullptr
TEST_F( UTEngineServerConfiguration, test_variousFunctions_where_m_conversationManager_sp_is_nullptr )
{
   ukernel::releaseInstanceOfConfigurationManager();
   bool const origPreventSingletonCreation { ukernel::MockConfigurationManager::preventSingletonCreation };
   bool const origUseMockSingleton { ukernel::MockConfigurationManager::useMockSingleton };

   ukernel::MockConfigurationManager::preventSingletonCreation = true;
   ukernel::MockConfigurationManager::useMockSingleton         = true;

   std::vector<std::string> const configTreePath { "Test", "DCM", "ServiceTable" };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->mock_loadSessions( configTreePath ) );
   m_testObj_p->mock_loadSessionTimingParameters( configTreePath );  // just call for coverage. No return value which can be tested
   EXPECT_TRUE( m_testObj_p->getSessionTimingParameters().empty() ); // just call for coverage. No return value which can be tested
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->mock_updateSessions( configTreePath ) );
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->mock_loadServiceInfo( configTreePath ) );

   ukernel::releaseInstanceOfConfigurationManager();

   ukernel::MockConfigurationManager::preventSingletonCreation = origPreventSingletonCreation;
   ukernel::MockConfigurationManager::useMockSingleton         = origUseMockSingleton;
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, test_validateProtocol_For_UDS_Protocol_returns_DIA_SUCCESS )
{
   std::vector<uint8_t> byteBuffer { 0x1U, 0x2U, 0x3U };
   MessageBufferUDS     msgBuffer( byteBuffer, nullptr );

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->validateProtocol( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, test_validateProtocol_For_NonUDS_Protocol_returns_DIA_FAILED )
{
   std::vector<uint8_t> byteBuffer { 0x1U, 0x2U, 0x3U };
   MessageBufferUDS     msgBuffer( byteBuffer, nullptr );

   msgBuffer.setProtocol( dia_enProtocol::DIA_EN_PROTOCOL_UNKNOWN );

   EXPECT_EQ( DIA_FAILED, m_testObj_p->validateProtocol( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, test_calcSubFuncKey_nullptr_Key_returns_MaxValue )
{
   std::shared_ptr<ServiceAccessInfo> key { nullptr };

   EXPECT_EQ( std::numeric_limits<uint32_t>::max(), m_testObj_p->mock_calcSubFuncKey( key ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, test_getServiceConfiguration_noValidConfiguration_returns_nullptr )
{
   uint8_t    svcId { 0x10U };
   uint8_t    sessionID { 0x1U };
   tDiaResult errorCode { DIA_FAILED };

   EXPECT_EQ( nullptr, m_testObj_p->getServiceConfiguration( svcId, sessionID, errorCode ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, test_getServiceConfiguration_existingServiceId_existingSessionId )
{
   std::vector<EngineServerConfiguration::ServiceInfo> serviceInfoVec;

   EngineServerConfiguration::ServiceInfo srvInfo;

   srvInfo.mSID                         = 0x10U;
   srvInfo.mAccessInfo                  = 1U;
   srvInfo.mDIDLen                      = 1U;
   srvInfo.mSupportedSessions[0U]       = 1U;
   srvInfo.mSupportedSessions[1U]       = 2U;
   srvInfo.mSupportedSessions[2U]       = 3U;
   srvInfo.mSupportedSecurityLevels[0U] = 1U;
   srvInfo.mSupportedSecurityLevels[1U] = 2U;

   serviceInfoVec.push_back( srvInfo );

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->mock_loadServiceInfo( serviceInfoVec ) );
   EXPECT_EQ( 1U, serviceInfoVec.size() );

   uint8_t    svcId { 0x10U };
   uint8_t    sessionID { 0x1U };
   tDiaResult errorCode { DIA_SUCCESS };

   EXPECT_NE( nullptr, m_testObj_p->getServiceConfiguration( svcId ) );
   EXPECT_NE( nullptr, m_testObj_p->getServiceConfiguration( svcId, sessionID, errorCode ) );
   EXPECT_EQ( DIA_SUCCESS, errorCode );
}

//-----------------------------------------------------------------------------

TEST_F( UTEngineServerConfiguration, test_getServiceConfiguration_existingServiceId_nonExistingSessionId )
{
   std::vector<EngineServerConfiguration::ServiceInfo> serviceInfoVec;

   EngineServerConfiguration::ServiceInfo srvInfo;

   srvInfo.mSID                         = 0x10U;
   srvInfo.mAccessInfo                  = 1U;
   srvInfo.mDIDLen                      = 1U;
   srvInfo.mSupportedSessions[0U]       = 1U;
   srvInfo.mSupportedSessions[1U]       = 2U;
   srvInfo.mSupportedSessions[2U]       = 3U;
   srvInfo.mSupportedSecurityLevels[0U] = 1U;
   srvInfo.mSupportedSecurityLevels[1U] = 2U;

   serviceInfoVec.push_back( srvInfo );

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->mock_loadServiceInfo( serviceInfoVec ) );
   EXPECT_EQ( 1U, serviceInfoVec.size() );

   uint8_t    svcId { 0x10U };
   uint8_t    sessionID { 0x4U };
   tDiaResult errorCode { DIA_SUCCESS };

   EXPECT_EQ( nullptr, m_testObj_p->getServiceConfiguration( svcId, sessionID, errorCode ) );
   EXPECT_EQ( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION, errorCode );
}

//-----------------------------------------------------------------------------

class UTEngineServerConfigurationEmptySetUp
   : public UTEngineServerConfiguration
{
public:
   UTEngineServerConfigurationEmptySetUp()
      : m_mockEngineServer( "MyMockEngineServer", m_mockEngineServerConfiguration )
   {
   };

   SessionController* fakeGetSessionController() const
   {
      return m_mockSessionController_p;
   }

   tDiaResult fakeQueryEngineServer( UID f_uid, engine::EngineServer** f_engine_pp )
   {
      static uint8_t counter { 0U };

      (void) f_uid;

      if( nullptr != f_engine_pp )
      {
         *f_engine_pp = &m_mockEngineServer;
      }

      // ensure that DIA_FAILED and DIA_SUCCESS is returned alternating
      ++counter;

      if( counter % 2 == 0 )
      {
         return DIA_FAILED;
      }

      return DIA_SUCCESS;
   }

protected:
   void SetUp() override;

   dia_MockSessionController*    m_mockSessionController_p { nullptr };
   MockEngineServerConfiguration m_mockEngineServerConfiguration;
   dia_MockEngineServer          m_mockEngineServer;
};

//-----------------------------------------------------------------------------
void UTEngineServerConfigurationEmptySetUp::SetUp()
{
   m_testObj_p = new dia_MyTestEngineServerConfiguration;
   ASSERT_NE( nullptr, m_testObj_p );

   mpSupportedSessions = new std::vector<uint8_t>;
   mpSupportedSessions->push_back( DIA_C_U8_UDS_SESSION_DEFAULT );
   mpSupportedSessions->push_back( DIA_C_U8_UDS_SESSION_EXTENDED );
   mpSupportedSessions->push_back( DIA_C_U8_UDS_SESSION_RBCM_PRODUCTION );
   mpSupportedSessions->push_back( DIA_C_U8_UDS_SESSION_RBCM_ADR );
   // m_testObj_p->mock_loadSessions(*mpSupportedSessions);

   mpSessionTimingParameters                                            = new t_SessionTimingParameterMap;
   ( *mpSessionTimingParameters )[DIA_C_U8_UDS_SESSION_DEFAULT]         = SessionTimingParameter( 50U, 5000U, 10U, 500U );
   ( *mpSessionTimingParameters )[DIA_C_U8_UDS_SESSION_EXTENDED]        = SessionTimingParameter( 50U, 5000U, 10U, 500U );
   ( *mpSessionTimingParameters )[DIA_C_U8_UDS_SESSION_RBCM_PRODUCTION] = SessionTimingParameter( 50U, 5000U, 10U, 500U );
   ( *mpSessionTimingParameters )[DIA_C_U8_UDS_SESSION_RBCM_ADR]        = SessionTimingParameter( 50U, 5000U, 10U, 500U );

   size_t const serviceRepSize { sizeof( serviceInfoRep ) / sizeof( serviceInfoRep[0U] ) };

   mSrvInfoRep.clear();
   mSrvInfoRep.insert( mSrvInfoRep.end(), &serviceInfoRep[0U], &serviceInfoRep[serviceRepSize] );

   size_t const subfuncRepSize { sizeof( serviceDataInfoRep ) / sizeof( serviceDataInfoRep[0U] ) };

   mSrvDataRep.clear();
   mSrvDataRep.insert( mSrvDataRep.end(), &serviceDataInfoRep[0U], &serviceDataInfoRep[subfuncRepSize] );

   mpMockEngineServer = new dia_MockEngineServer( "dia_MockEngineServer", *m_testObj_p );
   ASSERT_NE( nullptr, mpMockEngineServer );
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTEngineServerConfigurationEmptySetUp::fakeGetSessionController ) );

   mpMockSessionController = new dia_MockSessionController( *mpMockEngineServer );
   ASSERT_NE( nullptr, mpMockSessionController );

   EXPECT_CALL( *mpMockSessionController, addListener( testing::An<ISessionListener*>() ) ).Times( testing::AtLeast( 0 ) );

   tDiaResult result { mpMockSessionController->loadSessions( *mpSupportedSessions, *mpSessionTimingParameters ) };

   EXPECT_EQ( DIA_SUCCESS, result );
}

//-------------------------------------------------------------------------

TEST_F( UTEngineServerConfigurationEmptySetUp, test_loadSessions_updateSession_noFactoryMethod )
{
   dia::ukernel::releaseInstanceOfConfigurationManager();
   auto pConfigurationManager { dia::ukernel::getInstanceOfConfigurationManager() };
   auto cfgItemDCM { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   auto cfgItemServiceTable { std::make_unique<ukernel::ConfigurationItem>( "ServiceTable" ) };
   auto cfgItemDiagnosticSession { std::make_unique<ukernel::ConfigurationItem>( std::to_string( dia::engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) ) };

   cfgItemDiagnosticSession->setAttributeByID( "SessionId", static_cast<uint8_t>( dia::engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );
   cfgItemServiceTable->addChild( cfgItemDiagnosticSession );
   cfgItemDCM->addChild( cfgItemServiceTable );

   std::unique_ptr<ukernel::Configuration> upCfg { std::make_unique<ukernel::Configuration>( "dia_UTDiagnosticSession_Test" ) };

   upCfg->addConfigItem( cfgItemDCM );
   pConfigurationManager->addConfiguration( "dia_UTDiagnosticSession_Test_Config", std::move( upCfg ) );

   std::string const                       configName { "ROOT_Config_Test" };
   std::unique_ptr<ukernel::Configuration> config { std::make_unique<ukernel::Configuration>( configName ) };

   std::unique_ptr<ukernel::ConfigurationItem> configItem_RootTPLayer { std::make_unique<ukernel::ConfigurationItem>( "TPLayer" ) };
   std::unique_ptr<ukernel::ConfigurationItem> configItem_CommChannels { std::make_unique<ukernel::ConfigurationItem>( "CommChannels" ) };
   std::unique_ptr<ukernel::ConfigurationItem> configItem_CommChannelDoIP { std::make_unique<ukernel::ConfigurationItem>( "CommChannelDoIP" ) };

   configItem_CommChannels->addChild( configItem_CommChannelDoIP );
   configItem_RootTPLayer->addChild( configItem_CommChannels );
   config->addConfigItem( configItem_RootTPLayer );
   pConfigurationManager->addConfiguration( "ROOT_Config_Test_Config", std::move( config ) );

   std::vector<uint8_t> supportedSessions { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };

   std::vector<std::string> inputSeesions { "TPLayer", "CommChannels" };
   std::vector<std::string> inputSeesions2 { "TPLayerNonExisting", "CommChannels" };

   EXPECT_EQ( DIA_FAILED, m_testObj_p->mock_loadSessions( inputSeesions2 ) );

   MockEngineManager* mockEngineManager_p { (MockEngineManager*) getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );

   EXPECT_CALL( m_mockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTEngineServerConfigurationEmptySetUp::fakeGetSessionController ) );
   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<engine::EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTEngineServerConfigurationEmptySetUp::fakeQueryEngineServer ) );

   // call mock_updateSessions twice. Here queryEngineServer returns DIA_SUCCESS
   EXPECT_EQ( DIA_FAILED, m_testObj_p->mock_updateSessions( inputSeesions ) );
   // Here queryEngineServer returns DIA_FAILED
   EXPECT_EQ( DIA_FAILED, m_testObj_p->mock_updateSessions( inputSeesions ) );

   m_mockSessionController_p = new engine::dia_MockSessionController( m_mockEngineServer );
   ASSERT_NE( nullptr, m_mockSessionController_p );
   // call mock_updateSessions twice. Here queryEngineServer returns DIA_SUCCESS
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->mock_updateSessions( inputSeesions ) );
   // Here queryEngineServer returns DIA_FAILED
   EXPECT_EQ( DIA_FAILED, m_testObj_p->mock_updateSessions( inputSeesions ) );

   delete m_mockSessionController_p;
   mockEngineManager_p = nullptr;
   releaseInstanceOfEngineManager();
}

//-------------------------------------------------------------------------

} // namespace engine

} // namespace dia
