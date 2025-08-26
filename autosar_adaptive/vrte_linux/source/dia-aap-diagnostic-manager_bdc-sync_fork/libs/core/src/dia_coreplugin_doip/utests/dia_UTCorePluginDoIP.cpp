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
 */
#include <dia_CorePluginDoIP.h>
#include "dia_MockCommChannelDoIPRealMock.h"
#include "dia_MockDoIPStack.h"
#include "dia_MockMicroCoreRealMock.h"
#include "dia_MockFactoryRealMock.h"
#include "dia_MockConfigurationItemRealMock.h"
#include "dia_MockConfigurationManagerRealMock.h"
#include "dia_MockUddDriverFacadeRealMock.h"

#include "gtest/gtest.h"
#include "gmock/gmock.h"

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
   {
   }

   ~CorePluginDoIPAdapter()
   {
   }

   tDiaResult makeChannelDoIP()
   {
      return CorePluginDoIP::makeChannelDoIP();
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

   tDiaResult factoryMethodInstall( UID f_uid ) override
   {
      return CorePluginDoIP::factoryMethodInstall( f_uid );
   }

   tDiaResult factoryMethodActivate( UID f_uid ) override
   {
      return CorePluginDoIP::factoryMethodActivate( f_uid );
   }

   tDiaResult factoryMethodDeactivate( UID f_uid ) override
   {
      return CorePluginDoIP::factoryMethodDeactivate( f_uid );
   }

   tDiaResult factoryMethodDeinstall( UID f_uid ) override
   {
      return CorePluginDoIP::factoryMethodDeinstall( f_uid );
   }
};
class UTCorePluginDoIP
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      m_TestObj_sp = std::make_shared<CorePluginDoIPAdapter>();
      ASSERT_NE( nullptr, m_TestObj_sp );
      useChannelDoIPRealMock = true;
   }

   void TearDown() override
   {
      useChannelDoIPRealMock = false;
      m_TestObj_sp           = nullptr;
      Mock::VerifyAndClearExpectations( mockCommChannelDoIP_p );
      Mock::VerifyAndClearExpectations( mockDoIPStack_p );
      Mock::VerifyAndClearExpectations( mockMicroCore_p );
      Mock::VerifyAndClearExpectations( mockFactory_p );
      Mock::VerifyAndClearExpectations( mockConfigurationItem_p );
      Mock::VerifyAndClearExpectations( mockConfigurationManager_p );
      Mock::VerifyAndClearExpectations( mockDriverFacade_p );
   }

   static void SetUpTestCase()
   {
      mockCommChannelDoIP_p      = new MockCommChannelDoIPRealMock();
      mockDoIPStack_p            = new MockDoIPStack();
      mockMicroCore_p            = new MockMicroCore();
      mockFactory_p              = new MockFactory();
      mockConfigurationItem_p    = new MockConfigurationItem();
      mockConfigurationManager_p = new dia::ukernel::MockConfigurationManagerRealMock();
      mockDriverFacade_p         = new MockDriverFacade();

      ASSERT_NE( nullptr, mockCommChannelDoIP_p );
      ASSERT_NE( nullptr, mockDoIPStack_p );
      ASSERT_NE( nullptr, mockMicroCore_p );
      ASSERT_NE( nullptr, mockFactory_p );
      ASSERT_NE( nullptr, mockConfigurationItem_p );
      ASSERT_NE( nullptr, mockConfigurationManager_p );
      ASSERT_NE( nullptr, mockDriverFacade_p );
   }

   static void TearDownTestCase()
   {
      delete mockDriverFacade_p;
      mockDriverFacade_p = nullptr;
      delete mockConfigurationManager_p;
      mockConfigurationManager_p = nullptr;
      delete mockConfigurationItem_p;
      mockConfigurationItem_p = nullptr;
      delete mockFactory_p;
      mockFactory_p = nullptr;
      delete mockMicroCore_p;
      mockMicroCore_p = nullptr;
      delete mockDoIPStack_p;
      mockDoIPStack_p = nullptr;
      delete mockCommChannelDoIP_p;
      mockCommChannelDoIP_p = nullptr;
   }

protected:
   std::shared_ptr<CorePluginDoIPAdapter> m_TestObj_sp;
};

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTCorePluginDoIP, pluginInstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj_sp->install() );
   UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj_sp->factoryMethodInstall( uid ) );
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

   UID uid { 0U };

   ASSERT_EQ( DIA_E_ERROR, m_TestObj_sp->factoryMethodActivate( uid ) );
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTCorePluginDoIP, pluginDeInstall )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->deinstall() );
   UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj_sp->factoryMethodDeinstall( uid ) );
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
   UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_TestObj_sp->factoryMethodDeactivate( uid ) );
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
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( nullptr ) );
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
   m_TestObj_sp->registerCommunicationChannels( mockCommChannelDoIP_p );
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
   EXPECT_CALL( *mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( nullptr ) );
   m_TestObj_sp->registerCommunicationChannels( mockCommChannelDoIP_p );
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
   EXPECT_CALL( *mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( mockConfigurationManager_p ) );
   EXPECT_CALL( *mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );
   m_TestObj_sp->registerCommunicationChannels( mockCommChannelDoIP_p );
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
   EXPECT_CALL( *mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( mockConfigurationManager_p ) );
   std::shared_ptr<ukernel::ConfigurationItem const> ptr( std::make_shared<ukernel::ConfigurationItem const>( "dummy" ) );

   EXPECT_CALL( *mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( ptr ) );
   EXPECT_CALL( *mockConfigurationItem_p, getNumberOfChildren() ).Times( 3 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *mockConfigurationItem_p, getChildren( 0U ) ).Times( 1 ).WillOnce( Return( nullptr ) );
   m_TestObj_sp->registerCommunicationChannels( mockCommChannelDoIP_p );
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
   EXPECT_CALL( *mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( mockConfigurationManager_p ) );
   std::shared_ptr<ukernel::ConfigurationItem const> ptr( std::make_shared<ukernel::ConfigurationItem const>( "dummy" ) );

   EXPECT_CALL( *mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( ptr ) );
   EXPECT_CALL( *mockConfigurationItem_p, getNumberOfChildren() ).Times( 3 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *mockConfigurationItem_p, getChildren( 0U ) ).Times( 1 ).WillOnce( Return( ptr ) );
   m_TestObj_sp->registerCommunicationChannels( mockCommChannelDoIP_p );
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
   EXPECT_CALL( *mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( mockConfigurationManager_p ) );
   std::shared_ptr<ukernel::ConfigurationItem const> ptr( std::make_shared<ukernel::ConfigurationItem const>( "dummy" ) );

   EXPECT_CALL( *mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( ptr ) );
   EXPECT_CALL( *mockConfigurationItem_p, getNumberOfChildren() ).Times( 3 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *mockConfigurationItem_p, getChildren( 0U ) ).Times( 1 ).WillOnce( Return( ptr ) );
   std::string protocolName( "wrongName" );

   m_TestObj_sp->registerCommunicationChannels( mockCommChannelDoIP_p );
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
   EXPECT_CALL( *mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( mockConfigurationManager_p ) );
   std::shared_ptr<ukernel::ConfigurationItem const> ptr( std::make_shared<ukernel::ConfigurationItem const>( "dummy" ) );

   EXPECT_CALL( *mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( ptr ) );
   EXPECT_CALL( *mockConfigurationItem_p, getNumberOfChildren() ).Times( 3 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *mockConfigurationItem_p, getChildren( 0U ) ).Times( 1 ).WillOnce( Return( ptr ) );
   std::string protocolName( "DoIP" );

   m_TestObj_sp->registerCommunicationChannels( mockCommChannelDoIP_p );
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
   EXPECT_CALL( *mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( mockConfigurationManager_p ) );
   std::shared_ptr<ukernel::ConfigurationItem const> ptr( std::make_shared<ukernel::ConfigurationItem const>( "dummy" ) );

   EXPECT_CALL( *mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( ptr ) );
   EXPECT_CALL( *mockConfigurationItem_p, getNumberOfChildren() ).Times( 3 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *mockConfigurationItem_p, getChildren( 0U ) ).Times( 1 ).WillOnce( Return( ptr ) );
   std::string protocolName( "DoIP" );

   EXPECT_CALL( *mockDriverFacade_p, addCommChannel( _, _ ) ).Times( 1 ).WillOnce( Return( DIA_E_ERROR ) );
   m_TestObj_sp->registerCommunicationChannels( mockCommChannelDoIP_p );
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
   EXPECT_CALL( *mockConfigurationManager_p, mock_getInstanceOfConfigurationManager() ).WillRepeatedly( Return( mockConfigurationManager_p ) );
   std::shared_ptr<ConfigurationItem> ptr = std::make_shared<MockConfigurationItem>();

   EXPECT_CALL( *mockConfigurationManager_p, mock_queryConfigurationItem( _ ) ).WillRepeatedly( Return( ptr ) );
   EXPECT_CALL( *mockConfigurationItem_p, getNumberOfChildren() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *mockConfigurationItem_p, getChildren( _ ) ).WillRepeatedly( Return( ptr ) );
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
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->readConfigurationForDoIP() );
}

//------------------------------------------------------------------------------------------------------------------ //

/// Description:
///    Test execution of readConfigurationForDoIP for pFactory nullptr
///
/// Expected result:
/// return DIA_SUCCESS
TEST_F( UTCorePluginDoIP, readConfigurationForDoIP_pFactory_nullptr )
{
   MockMicroCore* tempPtr = new MockMicroCore();

   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( tempPtr ) );
   EXPECT_CALL( *mockMicroCore_p, getFactory() ).Times( 1 ).WillOnce( Return( nullptr ) );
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
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( mockMicroCore_p ) );
   EXPECT_CALL( *mockMicroCore_p, getFactory() ).Times( 1 ).WillOnce( Return( mockFactory_p ) );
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
   EXPECT_CALL( *mockMicroCore_p, getInstanceOfMicroCore() ).Times( 1 ).WillOnce( Return( mockMicroCore_p ) );
   EXPECT_CALL( *mockMicroCore_p, getFactory() ).Times( 1 ).WillOnce( Return( mockFactory_p ) );
   dia::doip::DoIPConfig                 dia_DoIPConfig {};
   std::pair<tDiaResult, GenericDoIPCfg> pair( std::make_pair( DIA_SUCCESS, dia_DoIPConfig ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj_sp->readConfigurationForDoIP() );
}

//------------------------------------------------------------------------------------------------------------------ //

} // namespace doip

} // namespace dia
