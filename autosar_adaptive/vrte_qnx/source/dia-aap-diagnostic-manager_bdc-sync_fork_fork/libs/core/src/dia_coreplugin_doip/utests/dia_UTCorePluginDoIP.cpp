/*!
 * \file
 *
 * \brief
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
// project headers
#include <dia_CorePluginDoIP.h>
#include "dia_MockCommChannelDoIPRealMock.h"
#include "dia_MockDoIPStack.h"
#include "dia_MockMicroCoreRealMock.h"
#include "dia_MockConfigurationItem.h"
#include "dia_MockConfigurationManagerRealMock.h"
#include "dia_MockUddDriverFacadeRealMock.h"
#include "dia_defsProps.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers


using namespace ::testing;

using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::ReturnPointee;
using ::testing::SetArgReferee;
using ::testing::Mock;
using ::testing::_;

namespace dia {

namespace doip {

class CorePluginDoIPAdapter
   : public CorePluginDoIP
{
public:
   CorePluginDoIPAdapter()
      : CorePluginDoIP( "dia_coreplugin_doip_UT" )
   {
   }

   ~CorePluginDoIPAdapter()
   {
   }

   tDiaResult shutdownChannelDoIP()
   {
      return CorePluginDoIP::shutdownChannelDoIP();
   }

   tDiaResult readConfigurationForDoIP()
   {
      return CorePluginDoIP::readConfigurationForDoIP();
   }

   GenericDoIPCfg readDataFromConfigurationTree( std::vector<std::string> const& f_ConfigPath )
   {
      return CorePluginDoIP::readDataFromConfigurationTree( f_ConfigPath );
   }

   void registerCommunicationChannels( CommChannelDoIP* f_pCommChannelDoIP )
   {
      CorePluginDoIP::registerCommunicationChannels( f_pCommChannelDoIP );
   }

   void setEmptyFactoryMethod()
   {
      CorePluginDoIP::m_FactoryMethod.clear();
   }

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return CorePluginDoIP::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return CorePluginDoIP::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return CorePluginDoIP::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return CorePluginDoIP::factoryMethodDeinstall( f_ctxtId );
   }

   void set_m_DoIPStackToNullptr()
   {
      m_myDoIPStackStorage = std::move( m_DoIPStack );
   }

   void restoreDoIPStack()
   {
      m_DoIPStack = std::move( m_myDoIPStackStorage );
   }

   tDiaResult makeChannelDoIP() override
   {
      if( m_skipMakeCommChannelDoIP )
      {
         return DIA_SUCCESS;
      }

      return CorePluginDoIP::makeChannelDoIP();
   }

   void setSkipMakeCommChannelDoIP( bool f_skip )
   {
      m_skipMakeCommChannelDoIP = f_skip;
   }

   bool m_skipMakeCommChannelDoIP { false };

   std::unique_ptr<DoIPStack> m_myDoIPStackStorage { nullptr };
};

// ------------------------------------------------------------------------------------------------------------------ //

class UTCorePluginDoIP
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      // store the original function pointers
      getCommChannelDoIPFunctionPointers( m_orgGetInstanceOfCommChannelDoIP_fp, m_orgReleaseInstanceOfCommChannelDoIP_fp );
      getConfigurationManagerFunctionPointers( m_orgGetInstanceOfConfigurationManager_fp, m_orgReleaseInstanceOfConfigurationManager_fp );
      getMicroCoreFunctionPointers( m_orgCreateInstanceOfMicroCore_fp, m_orgGetInstanceOfMicroCore_fp, m_orgReleaseInstanceOfMicroCore_fp );

      // initialize the mocks with the function pointer of the RealMock classes
      setCommChannelDoIPFunctionPointers( UTgetInstanceOfCommChannelDoIPRealMock, UTreleaseInstanceOfCommChannelDoIPRealMock );
      setConfigurationManagerFunctionPointers( UTgetInstanceOfConfigurationManagerRealMock, UTreleaseInstanceOfConfigurationManagerRealMock );
      setMicroCoreFunctionPointers( UTcreateInstanceOfMicroCoreRealMock, UTgetInstanceOfMicroCoreRealMock, UTreleaseInstanceOfMicroCoreRealMock );

      m_TestObj_sp = std::make_shared<CorePluginDoIPAdapter>();
      ASSERT_NE( nullptr, m_TestObj_sp );
      MockCommChannelDoIPRealMock::s_useRealMockSingleton = true;
   }

   void TearDown() override
   {
      MockCommChannelDoIPRealMock::s_useRealMockSingleton = false;
      m_TestObj_sp                                        = nullptr;
      Mock::VerifyAndClearExpectations( MockCommChannelDoIPRealMock::MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p );
      Mock::VerifyAndClearExpectations( mockDoIPStack_p );
      Mock::VerifyAndClearExpectations( MockMicroCore::s_mockMicroCore_p );
      Mock::VerifyAndClearExpectations( s_myMockConfigurationItem_p );
      Mock::VerifyAndClearExpectations( MockConfigurationManagerRealMock::s_mockConfigurationManager_p );
      Mock::VerifyAndClearExpectations( mockDriverFacade_p );

      // restore the mock
      setMicroCoreFunctionPointers( m_orgCreateInstanceOfMicroCore_fp, m_orgGetInstanceOfMicroCore_fp, m_orgReleaseInstanceOfMicroCore_fp );
      setConfigurationManagerFunctionPointers( m_orgGetInstanceOfConfigurationManager_fp, m_orgReleaseInstanceOfConfigurationManager_fp );
      setCommChannelDoIPFunctionPointers( m_orgGetInstanceOfCommChannelDoIP_fp, m_orgReleaseInstanceOfCommChannelDoIP_fp );
   }

   static void SetUpTestCase()
   {
      MockCommChannelDoIPRealMock::MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p = new MockCommChannelDoIPRealMock();
      mockDoIPStack_p                                                                   = new MockDoIPStack();
      MockMicroCore::s_mockMicroCore_p                                                  = new MockMicroCore();
      s_myMockConfigurationItem_p                                                       = new MockConfigurationItem();
      MockConfigurationManagerRealMock::s_mockConfigurationManager_p                    = new dia::ukernel::MockConfigurationManagerRealMock();
      mockDriverFacade_p                                                                = new MockDriverFacade();
   }

   static void TearDownTestCase()
   {
      delete mockDriverFacade_p;
      mockDriverFacade_p = nullptr;
      delete MockConfigurationManagerRealMock::s_mockConfigurationManager_p;
      MockConfigurationManagerRealMock::s_mockConfigurationManager_p = nullptr;
      delete s_myMockConfigurationItem_p;
      s_myMockConfigurationItem_p = nullptr;
      delete MockMicroCore::s_mockMicroCore_p;
      MockMicroCore::s_mockMicroCore_p = nullptr;
      delete mockDoIPStack_p;
      mockDoIPStack_p = nullptr;
      delete MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p;
      MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p = nullptr;
   }

protected:
   std::shared_ptr<CorePluginDoIPAdapter> m_TestObj_sp;

   static MockConfigurationItem* s_myMockConfigurationItem_p;

   t_CommChannelDoIPFP m_orgGetInstanceOfCommChannelDoIP_fp { nullptr };
   t_voidFP            m_orgReleaseInstanceOfCommChannelDoIP_fp { nullptr };

   t_ConfigurationManagerFP m_orgGetInstanceOfConfigurationManager_fp { nullptr };
   t_voidFP                 m_orgReleaseInstanceOfConfigurationManager_fp { nullptr };

   t_CreateInstanceOfMicroCoreFP  m_orgCreateInstanceOfMicroCore_fp { nullptr };
   t_GetInstanceOfMicroCoreFP     m_orgGetInstanceOfMicroCore_fp { nullptr };
   t_ReleaseInstanceOfMicroCoreFP m_orgReleaseInstanceOfMicroCore_fp { nullptr };
};

MockConfigurationItem* UTCorePluginDoIP::s_myMockConfigurationItem_p { nullptr };

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTCorePluginDoIP, pluginInstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj_sp->install() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj_sp->factoryMethodInstall( ctxtId ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test fail case 1 for activate
///    DISABLED because of sporadic failure
///    \todo Analyse sporadic failures
/// Expected result:
///    Return DIA_E_ERROR
TEST_F( UTCorePluginDoIP, DISABLED_pluginActivate )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj_sp->activate() );

   UID ctxtId { 0U };

   ASSERT_EQ( DIA_E_ERROR, m_TestObj_sp->factoryMethodActivate( ctxtId ) );
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTCorePluginDoIP, pluginDeInstall )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->deinstall() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj_sp->factoryMethodDeinstall( ctxtId ) );
}

/// Description:
///    Test deactivate()
///
/// Expected result:
///    The function deactivate() must return DIA_SUCCESS
TEST_F( UTCorePluginDoIP, deactivate )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->deactivate() );
}

/// Description:
///    Test shutdown()
///
/// Expected result:
///    The function shutdown() must return DIA_SUCCESS
TEST_F( UTCorePluginDoIP, shutdown )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->shutdown() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test successful execution of deactivate
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( UTCorePluginDoIP, deactivateSuccess )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->deactivate() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj_sp->factoryMethodDeactivate( ctxtId ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of readConfigurationForDoIP when MicroCore is a nullptr
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( UTCorePluginDoIP, readConfigurationForDoIPMicroCoreNullptr )
{
   // call readConfigurationForDoIP indirectly over setup()
   EXPECT_CALL( *MockMicroCore::s_mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->setup() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of registerCommunicationChannels for failcase 1
///
/// Expected result:
TEST_F( UTCorePluginDoIP, registerCommunicationChannels_failcase_1 )
{
   m_TestObj_sp->registerCommunicationChannels( nullptr );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of registerCommunicationChannels for failcase 2
///
/// Expected result:
/// Expected function calls are called
TEST_F( UTCorePluginDoIP, registerCommunicationChannels_failcase_2 )
{
   EXPECT_CALL( *mockDriverFacade_p, getInstanceOfFacadeUDD() ).Times( 1 ).WillOnce( Return( nullptr ) );
   m_TestObj_sp->registerCommunicationChannels( MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of registerCommunicationChannels for failcase 3
///
/// Expected result:
/// Expected function calls are called
TEST_F( UTCorePluginDoIP, registerCommunicationChannels_failcase_3 )
{
   EXPECT_CALL( *mockDriverFacade_p, getInstanceOfFacadeUDD() ).Times( 1 ).WillOnce( Return( mockDriverFacade_p ) );
   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( nullptr ) );
   m_TestObj_sp->registerCommunicationChannels( MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of registerCommunicationChannels for failcase 4
///
/// Expected result:
/// Expected function calls are called
TEST_F( UTCorePluginDoIP, registerCommunicationChannels_failcase_4 )
{
   EXPECT_CALL( *mockDriverFacade_p, getInstanceOfFacadeUDD() ).Times( 1 ).WillOnce( Return( mockDriverFacade_p ) );
   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( MockConfigurationManagerRealMock::s_mockConfigurationManager_p ) );
   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );
   m_TestObj_sp->registerCommunicationChannels( MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of registerCommunicationChannels for failcase 5
///
/// Expected result:
/// Expected function calls are called
TEST_F( UTCorePluginDoIP, registerCommunicationChannels_failcase_5 )
{
   EXPECT_CALL( *mockDriverFacade_p, getInstanceOfFacadeUDD() ).Times( 1 ).WillOnce( Return( mockDriverFacade_p ) );
   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( MockConfigurationManagerRealMock::s_mockConfigurationManager_p ) );
   std::shared_ptr<ukernel::ConfigurationItem const> ptr( std::make_shared<ukernel::ConfigurationItem const>( "dummy" ) );

   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( ptr ) );
   m_TestObj_sp->registerCommunicationChannels( MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of registerCommunicationChannels for failcase 6
///
/// Expected result:
/// Expected function calls are called
TEST_F( UTCorePluginDoIP, registerCommunicationChannels_failcase_6 )
{
   EXPECT_CALL( *mockDriverFacade_p, getInstanceOfFacadeUDD() ).Times( 1 ).WillOnce( Return( mockDriverFacade_p ) );
   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( MockConfigurationManagerRealMock::s_mockConfigurationManager_p ) );
   std::shared_ptr<ukernel::ConfigurationItem const> ptr( std::make_shared<ukernel::ConfigurationItem const>( "dummy" ) );

   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( ptr ) );
   m_TestObj_sp->registerCommunicationChannels( MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of registerCommunicationChannels for failcase 7
///
/// Expected result:
/// Expected function calls are called
TEST_F( UTCorePluginDoIP, registerCommunicationChannels_failcase_7 )
{
   EXPECT_CALL( *mockDriverFacade_p, getInstanceOfFacadeUDD() ).Times( 1 ).WillOnce( Return( mockDriverFacade_p ) );
   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( MockConfigurationManagerRealMock::s_mockConfigurationManager_p ) );
   std::shared_ptr<ukernel::ConfigurationItem const> ptr( std::make_shared<ukernel::ConfigurationItem const>( "dummy" ) );

   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( ptr ) );
   std::string protocolName( "wrongName" );

   m_TestObj_sp->registerCommunicationChannels( MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of registerCommunicationChannels for failcase 8
///
/// Expected result:
/// Expected function calls are called
TEST_F( UTCorePluginDoIP, registerCommunicationChannels_failcase_8 )
{
   EXPECT_CALL( *mockDriverFacade_p, getInstanceOfFacadeUDD() ).Times( 1 ).WillOnce( Return( mockDriverFacade_p ) );
   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( MockConfigurationManagerRealMock::s_mockConfigurationManager_p ) );
   std::shared_ptr<ukernel::ConfigurationItem const> ptr( std::make_shared<ukernel::ConfigurationItem const>( "dummy" ) );

   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( ptr ) );
   std::string protocolName( "DoIP" );

   m_TestObj_sp->registerCommunicationChannels( MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of registerCommunicationChannels for failcase 9
///
/// Expected result:
/// Expected function calls are called
TEST_F( UTCorePluginDoIP, DISABLED_registerCommunicationChannels_failcase_9 )
{
   EXPECT_CALL( *mockDriverFacade_p, getInstanceOfFacadeUDD() ).Times( 1 ).WillOnce( Return( mockDriverFacade_p ) );
   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( MockConfigurationManagerRealMock::s_mockConfigurationManager_p ) );
   std::shared_ptr<ukernel::ConfigurationItem const> ptr( std::make_shared<ukernel::ConfigurationItem const>( "dummy" ) );

   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( ptr ) );
   EXPECT_CALL( *s_myMockConfigurationItem_p, getNumberOfChildren() ).Times( 3 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *s_myMockConfigurationItem_p, getChildren( 0U ) ).Times( 1 ).WillOnce( Return( ptr ) );
   std::string protocolName( "DoIP" );

   EXPECT_CALL( *mockDriverFacade_p, addCommChannel( _, _ ) ).Times( 1 ).WillOnce( Return( DIA_E_ERROR ) );
   m_TestObj_sp->registerCommunicationChannels( MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of readConfigurationForDoIP for empty m_FactoryMethod
///
/// Expected result:
/// return DIA_SUCCESS
TEST_F( UTCorePluginDoIP, readConfigurationForDoIP_m_FactoryMethod_empty )
{
   m_TestObj_sp->setEmptyFactoryMethod();
   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).WillRepeatedly( Return( MockConfigurationManagerRealMock::s_mockConfigurationManager_p ) );
   std::shared_ptr<ConfigurationItem> ptr = std::make_shared<MockConfigurationItem>();

   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).WillRepeatedly( Return( ptr ) );
   EXPECT_CALL( *s_myMockConfigurationItem_p, getNumberOfChildren() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *s_myMockConfigurationItem_p, getChildren( _ ) ).WillRepeatedly( Return( ptr ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->readConfigurationForDoIP() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of readConfigurationForDoIP for empty configuration item
///
/// Expected result:
/// return DIA_SUCCESS
TEST_F( UTCorePluginDoIP, readConfigurationForDoIP_configItem_empty )
{
   m_TestObj_sp->setEmptyFactoryMethod();
   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).WillRepeatedly( Return( MockConfigurationManagerRealMock::s_mockConfigurationManager_p ) );
   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).WillRepeatedly( Return( nullptr ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->readConfigurationForDoIP() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test execution of readConfigurationForDoIP for pMicroCore nullptr
///
/// Expected result:
/// return DIA_SUCCESS
TEST_F( UTCorePluginDoIP, readConfigurationForDoIP_pMicroCore_nullptr )
{
   EXPECT_CALL( *MockMicroCore::s_mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->readConfigurationForDoIP() );
}

//------------------------------------------------------------------------------------------------------------------ //

/// Description:
///    Test execution of readConfigurationForDoIP for callFactoryMethodGeneric failed
///
/// Expected result:
/// return DIA_SUCCESS
TEST_F( UTCorePluginDoIP, readConfigurationForDoIP_callFactoryMethodGeneric_Failed )
{
   EXPECT_CALL( *MockMicroCore::s_mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( MockMicroCore::s_mockMicroCore_p ) );

   dia::doip::DoIPConfig                 dia_DoIPConfig {};
   std::pair<tDiaResult, GenericDoIPCfg> pair( std::make_pair( DIA_E_ERROR, dia_DoIPConfig ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->readConfigurationForDoIP() );
}

//------------------------------------------------------------------------------------------------------------------ //

/// Description:
///    Test execution of readConfigurationForDoIP for callFactoryMethodGeneric success
///
/// Expected result:
/// return DIA_SUCCESS
TEST_F( UTCorePluginDoIP, readConfigurationForDoIP_callFactoryMethodGeneric_success )
{
   EXPECT_CALL( *MockMicroCore::s_mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( MockMicroCore::s_mockMicroCore_p ) );

   dia::doip::DoIPConfig                 dia_DoIPConfig {};
   std::pair<tDiaResult, GenericDoIPCfg> pair( std::make_pair( DIA_SUCCESS, dia_DoIPConfig ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->readConfigurationForDoIP() );
}

//------------------------------------------------------------------------------------------------------------------ //

// This test is for coverage of  tDiaResult CorePluginDoIP::factoryMethodActivate( UID f_ctxtId )
TEST_F( UTCorePluginDoIP, factoryMethodActivateXX )
{
   UID ctxtId { 0U };

   EXPECT_CALL( *MockMicroCore::s_mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( MockMicroCore::s_mockMicroCore_p ) );


   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->readConfigurationForDoIP() );

   ASSERT_EQ( DIA_FAILED, m_TestObj_sp->factoryMethodActivate( ctxtId ) );
}

//------------------------------------------------------------------------------------------------------------------ //

// This test is for coverage of tDiaResult CorePluginDoIP::factoryMethodActivate( UID f_ctxtId )
// for the case that m_DoIPStack is a nullptr
TEST_F( UTCorePluginDoIP, factoryMethodActivate_m_DoIPStack_nullptr )
{
   UID ctxtId { 0U };

   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p, mock_getInstanceOfCommChannelDoIP() ).Times( 1 ).WillOnce( Return( MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p ) );
   EXPECT_CALL( *mockDriverFacade_p, getInstanceOfFacadeUDD() ).Times( 1 ).WillOnce( Return( mockDriverFacade_p ) );

   // set m_DoIPStack to nullptr
   m_TestObj_sp->set_m_DoIPStackToNullptr();
   m_TestObj_sp->setSkipMakeCommChannelDoIP( true );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj_sp->factoryMethodActivate( ctxtId ) );

   // cleanup
   m_TestObj_sp->setSkipMakeCommChannelDoIP( false );
   m_TestObj_sp->restoreDoIPStack();
}

// ------------------------------------------------------------------------------------------------------------------ //

// This test is for coverage of tDiaResult CorePluginDoIP::factoryMethodActivate( UID f_ctxtId )
// for the case that getInstanceOfCommChannelDoIP() returns a nullptr
TEST_F( UTCorePluginDoIP, factoryMethodActivate_getInstanceOfCommChannelDoIP_nullptr )
{
   UID ctxtId { 0U };

   EXPECT_CALL( *MockConfigurationManagerRealMock::s_mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p, mock_getInstanceOfCommChannelDoIP() ).Times( 1 ).WillOnce( Return( nullptr ) );

   // set m_DoIPStack to nullptr
   m_TestObj_sp->set_m_DoIPStackToNullptr();
   m_TestObj_sp->setSkipMakeCommChannelDoIP( true );

   ASSERT_EQ( DIA_FAILED, m_TestObj_sp->factoryMethodActivate( ctxtId ) );

   // cleanup
   m_TestObj_sp->setSkipMakeCommChannelDoIP( false );
   m_TestObj_sp->restoreDoIPStack();
}

// ------------------------------------------------------------------------------------------------------------------ //

// This test is for coverage of struct PropertyBagInfoHolder::PropertyBagInfoHolder()
TEST_F( UTCorePluginDoIP, PropertyBagInfoHolder )
{
   props::PropertyBagInfoHolder propBagInfoHolder{};
}

// ------------------------------------------------------------------------------------------------------------------ //

// This test is for coverage of shutdownChannelDoIP with valid m_DoIPStack
TEST_F( UTCorePluginDoIP, shutdownChannelDoIP )
{
   m_TestObj_sp->makeChannelDoIP();
   m_TestObj_sp->shutdownChannelDoIP();
}

} // namespace doip

} // namespace dia
