//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <string>

using ::testing::Return;
using ::testing::_;

#define protected   public
#define private     public
#include <dia/vrteplugin/rbdiag/udsservices/VrtePluginRbDiagUdsServices.h>
#undef private
#undef protected

#include <dia/vrteplugin/rbdiag/udsservices/AraComUdsServiceFactory.h>
#include <dia_ConfigurationManager.h>

using namespace dia::ukernel;

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

/// @brief Test fixture for VrtePluginRbDiagUdsServices class.
class VrtePluginRbDiagUdsServices_UT
   : public ::testing::Test
{
public:

   void SetUp() override
   {
      m_configurationManager_p = dia::ukernel::ConfigurationManager::getInstance();
   }

   void TearDown() override
   {
      dia::ukernel::ConfigurationManager::deleteInstance();
      m_configurationManager_p = nullptr;
   }

   dia::vrteplugin::rbdiag::udsservices::VrtePluginRbDiagUdsServices m_vrtePluginRbDiagUdsServices;
   dia::ukernel::ConfigurationManager*                               m_configurationManager_p { nullptr };
};

/// Test VrtePluginRbDiagUdsServices setup method.
TEST_F( VrtePluginRbDiagUdsServices_UT, setup )
{
   ASSERT_EQ( dia::DIA_SUCCESS, m_vrtePluginRbDiagUdsServices.setup() );
}

/// Test VrtePluginRbDiagUdsServices shutdown method.
TEST_F( VrtePluginRbDiagUdsServices_UT, shutdown )
{
   ASSERT_EQ( dia::DIA_SUCCESS, m_vrtePluginRbDiagUdsServices.shutdown() );
}

/// Verify that VrtePluginRbDiagUdsServices factoryMethodInstall method returns DIA_FAILED if configuration manager is a null pointer.
TEST_F( VrtePluginRbDiagUdsServices_UT, factoryMethodInstall_configurationManager_nullptr )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = true;

   ASSERT_EQ( dia::DIA_FAILED, m_vrtePluginRbDiagUdsServices.factoryMethodInstall( 0U ) );

   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;
}

/// Verify that VrtePluginRbDiagUdsServices factoryMethodInstall method returns DIA_FAILED if daemon config item is a null pointer.
TEST_F( VrtePluginRbDiagUdsServices_UT, factoryMethodInstall_daemonConfigItem_nullptr )
{
   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).WillOnce( Return( nullptr ) );

   ASSERT_EQ( dia::DIA_FAILED, m_vrtePluginRbDiagUdsServices.factoryMethodInstall( 0U ) );
}

/// Verify that VrtePluginRbDiagUdsServices factoryMethodInstall method returns DIA_FAILED if flatbuffers is a null pointer.
TEST_F( VrtePluginRbDiagUdsServices_UT, factoryMethodInstall_flatbuffers_nullptr )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );

   ASSERT_EQ( dia::DIA_FAILED, m_vrtePluginRbDiagUdsServices.factoryMethodInstall( 0U ) );
   ASSERT_EQ( 0U, m_vrtePluginRbDiagUdsServices.m_conversationAdapters.size() );
}

/// Verify that VrtePluginRbDiagUdsServices factoryMethodInstall method returns DIA_FAILED if dia_vrteplugin_rbdiag_udsservices container is a null pointer.
TEST_F( VrtePluginRbDiagUdsServices_UT, factoryMethodInstall_dia_vrteplugin_rbdiag_udsservices_nullptr )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   auto flatBufferPtr        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_udsservices ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr] (auto f_arg0, auto& f_arg1)
               {
                  EXPECT_EQ( f_arg0, "FlatBufferPointer" );
                  f_arg1 = flatBufferPtr;

                  return dia::DIA_SUCCESS;
               } );
   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );

   ASSERT_EQ( dia::DIA_FAILED, m_vrtePluginRbDiagUdsServices.factoryMethodInstall( 0U ) );
   ASSERT_EQ( 0U, m_vrtePluginRbDiagUdsServices.m_conversationAdapters.size() );
}

/// Verify that VrtePluginRbDiagUdsServices factoryMethodInstall method returns DIA_FAILED if no UDS service config is got.
TEST_F( VrtePluginRbDiagUdsServices_UT, factoryMethodInstall_no_uds_service_config_got )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   auto flatBufferPtr        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> diaVrtepluginRbdiagUdsservices;

   diaVrtepluginRbdiagUdsservices.push_back( nullptr );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &diaVrtepluginRbdiagUdsservices ) );
   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr] (auto f_arg0, auto& f_arg1)
               {
                  EXPECT_EQ( f_arg0, "FlatBufferPointer" );
                  f_arg1 = flatBufferPtr;

                  return dia::DIA_SUCCESS;
               } );
   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );

   ASSERT_EQ( dia::DIA_FAILED, m_vrtePluginRbDiagUdsServices.factoryMethodInstall( 0U ) );
   ASSERT_EQ( 0U, m_vrtePluginRbDiagUdsServices.m_conversationAdapters.size() );
}

/// TODO: Change the expectation to be DIA_FAILED when multiple clients feature is enabled
/// Verify that VrtePluginRbDiagUdsServices factoryMethodInstall method returns DIA_SUCCESS if conversation container is a null pointer.
TEST_F( VrtePluginRbDiagUdsServices_UT, factoryMethodInstall_conversation_nullptr )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   auto flatBufferPtr        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices                                          diaVrtepluginRbdiagUdsservice;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> diaVrtepluginRbdiagUdsservices;

   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, externalAuthentication() ).WillOnce( Return( nullptr ) );

   diaVrtepluginRbdiagUdsservices.push_back( &diaVrtepluginRbdiagUdsservice );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_udsservices ).Times( 2U ).WillRepeatedly( Return( &diaVrtepluginRbdiagUdsservices ) );

   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, conversation ).Times( 1U ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1U ).WillOnce( [flatBufferPtr] (auto f_arg0, auto& f_arg1)
               {
                  EXPECT_EQ( f_arg0, "FlatBufferPointer" );
                  f_arg1 = flatBufferPtr;

                  return dia::DIA_SUCCESS;
               } );
   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );

   ASSERT_EQ( dia::DIA_SUCCESS, m_vrtePluginRbDiagUdsServices.factoryMethodInstall( 0U ) );
   // TODO: Chnage to 0U when multiple clients feature is enabled
   ASSERT_EQ( 1U, m_vrtePluginRbDiagUdsServices.m_conversationAdapters.size() );
}

/// TODO: Change the expectation to be DIA_FAILED when multiple clients feature is enabled
/// Verify that VrtePluginRbDiagUdsServices factoryMethodInstall method returns DIA_SUCCESS if there's no conversation
TEST_F( VrtePluginRbDiagUdsServices_UT, factoryMethodInstall_no_conversation )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   auto flatBufferPtr        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices                                          diaVrtepluginRbdiagUdsservice;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> diaVrtepluginRbdiagUdsservices;

   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, externalAuthentication() ).Times( 1 ).WillOnce( Return( nullptr ) );
   diaVrtepluginRbdiagUdsservices.push_back( &diaVrtepluginRbdiagUdsservice );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_udsservices ).Times( 2U ).WillRepeatedly( Return( &diaVrtepluginRbdiagUdsservices ) );

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Conversation*> diaVrtepluginConversations;

   diaVrtepluginConversations.push_back( nullptr );

   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, conversation ).Times( 2U ).WillRepeatedly( Return( &diaVrtepluginConversations ) );
   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1U ).WillOnce( [flatBufferPtr] (auto f_arg0, auto& f_arg1)
               {
                  EXPECT_EQ( f_arg0, "FlatBufferPointer" );
                  f_arg1 = flatBufferPtr;

                  return dia::DIA_SUCCESS;
               } );
   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );
   ASSERT_EQ( dia::DIA_SUCCESS, m_vrtePluginRbDiagUdsServices.factoryMethodInstall( 0U ) );
   // TODO: Chnage to 0U when multiple clients feature is enabled
   ASSERT_EQ( 1U, m_vrtePluginRbDiagUdsServices.m_conversationAdapters.size() );
}

/// Verify that VrtePluginRbDiagUdsServices factoryMethodInstall/factoryMethodDeinstall methods return DIA_SUCCESS if the configuration elements for ServiceCreator are available.
TEST_F( VrtePluginRbDiagUdsServices_UT, factoryMethodInstall_and_deInstall_success )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   auto flatBufferPtr        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices                                          diaVrtepluginRbdiagUdsservice;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> diaVrtepluginRbdiagUdsservices;
   ARADIAGDFlatBuffer::ExternalAuthentication                                                  externalAuthentication;
   ARADIAGDFlatBuffer::flatbuffer::String                                                      authenticationPortMappingShortName { "AuthenticationPortMapping" };

   EXPECT_CALL( externalAuthentication, authenticationPortMappingShortName() ).Times( 2 ).WillRepeatedly( Return( &authenticationPortMappingShortName ) );
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ExternalAuthentication*> externalAuthenticationVector;

   externalAuthenticationVector.push_back( &externalAuthentication );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, externalAuthentication() ).WillOnce( Return( &externalAuthenticationVector ) );

   diaVrtepluginRbdiagUdsservices.push_back( &diaVrtepluginRbdiagUdsservice );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_udsservices ).Times( 2U ).WillRepeatedly( Return( &diaVrtepluginRbdiagUdsservices ) );

   ARADIAGDFlatBuffer::Conversation diaVrtepluginConversation;

   EXPECT_CALL( diaVrtepluginConversation, maxConversations() ).Times( 2U ).WillRepeatedly( Return( 1U ) );

   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Conversation*> diaVrtepluginConversations;

   diaVrtepluginConversations.push_back( &diaVrtepluginConversation );

   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, conversation ).Times( 2U ).WillRepeatedly( Return( &diaVrtepluginConversations ) );

   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr] (auto f_arg0, auto& f_arg1)
               {
                  EXPECT_EQ( f_arg0, "FlatBufferPointer" );
                  f_arg1 = flatBufferPtr;

                  return dia::DIA_SUCCESS;
               } );
   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );
   EXPECT_CALL( m_vrtePluginRbDiagUdsServices.serviceCreator, createServices( _, _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );

   ASSERT_EQ( dia::DIA_SUCCESS, m_vrtePluginRbDiagUdsServices.factoryMethodInstall( 0U ) );
   ASSERT_EQ( 1U, m_vrtePluginRbDiagUdsServices.m_conversationAdapters.size() );
   ASSERT_EQ( dia::DIA_SUCCESS, m_vrtePluginRbDiagUdsServices.factoryMethodDeinstall( 0U ) );
   ASSERT_EQ( 0U, m_vrtePluginRbDiagUdsServices.m_conversationAdapters.size() );
}

/// Test VrtePluginRbDiagUdsServices factoryMethodActivate method.
TEST_F( VrtePluginRbDiagUdsServices_UT, factoryMethodActivate )
{
   EXPECT_CALL( m_vrtePluginRbDiagUdsServices.serviceCreator, activateServices() ).WillOnce( Return( dia::DIA_SUCCESS ) );
   ASSERT_EQ( dia::DIA_SUCCESS, m_vrtePluginRbDiagUdsServices.factoryMethodActivate( 0U ) );
}

/// Test VrtePluginRbDiagUdsServices factoryMethodDeactivate method.
TEST_F( VrtePluginRbDiagUdsServices_UT, factoryMethodDeactivate )
{
   EXPECT_CALL( m_vrtePluginRbDiagUdsServices.serviceCreator, deactivateServices() ).WillOnce( Return( dia::DIA_SUCCESS ) );
   ASSERT_EQ( dia::DIA_SUCCESS, m_vrtePluginRbDiagUdsServices.factoryMethodDeactivate( 0U ) );
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
