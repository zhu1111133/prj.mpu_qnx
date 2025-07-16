//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::Matcher;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Eq;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::An;
using ::testing::Test;
using testing::ReturnPointee;
#include "aradiagd_flatcfg_generated.h"
#define private   public
#include <dia/vrteplugin/rbdiag/eventmanagement/CEventConfigurationStorage.h>
#undef private
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <dia_ConfigurationItem.h>
#include <dia_ConfigurationManagerMock.cpp>

#include <gtest/gtest.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

class CEventConfigurationStorage_UT
   : public Test
{
public:
   virtual ~CEventConfigurationStorage_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;

      configurationManager = ukernel::getInstanceOfConfigurationManager();
      ASSERT_NE( configurationManager, nullptr );
   }

   virtual void TearDown()
   {
      dia::ukernel::ConfigurationManager::deleteInstance();
   }

   dia::ukernel::ConfigurationManager* configurationManager = nullptr;
};

///<dt>Description</dt><dd>CEventConfigurationStorage queryConfigurationItem returns null pointer</dd>
///<dt>Expected result</dt><dd>flatBufferPtr is null</dd>
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_queryConfigurationItem_ReturnNull )
{
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );
   ASSERT_NE( configurationManager, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

///<dt>Description</dt><dd>CEventConfigurationStorage constructor query config call fails and returns null pointer</dd>
///<dt>Expected result</dt><dd>flatBufferPtr is null</dd>
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_flatbuffer_ReturnNullPointer )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto arg1)->tDiaResult
               {
                  EXPECT_NE( flatBufferPtr, nullptr );
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );
   ASSERT_NE( configurationManager, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

///<dt>Description</dt><dd>CEventConfigurationStorage constructor query config  call success flatbuffer and dia_vrteplugin_rbdiag_eventmanagement returns nullptr </dd>
///<dt>Expected result</dt><dd>dia_vrteplugin_rbdiag_eventmanagement returns nullptr</dd>
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_EventManagement_ReturnNullPointer )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_NE( flatBufferPtr, nullptr );
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );
   ASSERT_NE( configurationManager, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

///<dt>Description</dt><dd>CEventConfigurationStorage constructor calls diagnosticEvents and returns nullptr</dd>
///<dt>Expected result</dt><dd>diagnosticEvents and returns nullptr</dd>
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_diagnosticEvent_ReturnNullpointer )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>                                       flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                                                            configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;

   diagnosticEventVec.push_back( &diagnosticEventObj );
   eventVec.push_back( &eventObj );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_NE( flatBufferPtr, nullptr );
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return dia::DIA_SUCCESS;
               } );
   EXPECT_NE( flatBufferPtr, nullptr );
   ASSERT_NE( configurationManager, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

///<dt>Description</dt><dd>CEventConfigurationStorage calls diagnosticEvents and returns valid pointer</dd>
///<dt>Expected result</dt><dd>diagnosticEvents and returns valid pointer</dd>
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_diagnosticEvent_Returnpointer )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>                                       flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                                                            configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;

   diagnosticEventVec.push_back( &diagnosticEventObj );
   eventVec.push_back( &eventObj );

   EXPECT_CALL( diagnosticEventObj, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( diagnosticEventObj, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( diagnosticEventObj, itc() ).Times( 1 ).WillOnce( Return( 0 ) );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).Times( 2 ).WillRepeatedly( Return( &diagnosticEventVec ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_NE( flatBufferPtr, nullptr );
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return dia::DIA_SUCCESS;
               } );
   EXPECT_CALL( diagnosticEventObj, eventName() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_NE( flatBufferPtr, nullptr );
   ASSERT_NE( configurationManager, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

///<dt>Description</dt><dd>CEventConfigurationStorage gets valid configuration using diagnosticEvents pointer</dd>
///<dt>Expected result</dt><dd>configuration is not null</dd>
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_diagnosticEvent_return_ProcessIdentifier_InstanceSpecifier_itc_null )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>                                       flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                                                            configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;
   ARADIAGDFlatBuffer::flatbuffer::String                                                          eventName( "eventName" );
   ARADIAGDFlatBuffer::flatbuffer::String                                                          InstanceSpecifier( "Instance" );
   ARADIAGDFlatBuffer::flatbuffer::String                                                          ProcessIdentifier( "identifier" );
   uint32_t                                                                                        itcNumber = 0;

   eventVec.push_back( &eventObj );
   diagnosticEventVec.push_back( &diagnosticEventObj );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).Times( 2 ).WillRepeatedly( Return( &diagnosticEventVec ) );
   EXPECT_CALL( diagnosticEventObj, eventName() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( diagnosticEventObj, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( diagnosticEventObj, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( diagnosticEventObj, itc() ).WillOnce( Return( itcNumber ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_NE( flatBufferPtr, nullptr );
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return dia::DIA_SUCCESS;
               } );
   EXPECT_NE( flatBufferPtr, nullptr );
   ASSERT_NE( configurationManager, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

///<dt>Description</dt><dd>CEventConfigurationStorage gets valid configuration using diagnosticEvents pointer</dd>
///<dt>Expected result</dt><dd>configuration is not null</dd>
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_diagnosticEvent_return_ProcessIdentifier_InstanceSpecifier_itc )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>                                       flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                                                            configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;
   ARADIAGDFlatBuffer::flatbuffer::String                                                          eventName( "eventName" );
   ARADIAGDFlatBuffer::flatbuffer::String                                                          InstanceSpecifier( "Instance" );
   ARADIAGDFlatBuffer::flatbuffer::String                                                          ProcessIdentifier( "identifier" );
   uint32_t                                                                                        itcNumber = 0;

   eventVec.push_back( &eventObj );
   diagnosticEventVec.push_back( &diagnosticEventObj );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).Times( 2 ).WillRepeatedly( Return( &diagnosticEventVec ) );
   EXPECT_CALL( diagnosticEventObj, eventName() ).Times( 1 ).WillOnce( Return( &eventName ) );
   EXPECT_CALL( diagnosticEventObj, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &ProcessIdentifier ) );
   EXPECT_CALL( diagnosticEventObj, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( &InstanceSpecifier ) );
   EXPECT_CALL( diagnosticEventObj, itc() ).WillOnce( Return( itcNumber ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_NE( flatBufferPtr, nullptr );
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return dia::DIA_SUCCESS;
               } );
   EXPECT_NE( flatBufferPtr, nullptr );
   ASSERT_NE( configurationManager, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

///<dt>Description</dt><dd>CEventConfigurationStorage getItcByMonitorIdentifier</dd>
///<dt>Expected result</dt><dd>getItcByMonitorIdentifier returns valid value</dd>
TEST_F( CEventConfigurationStorage_UT, getItcByMonitorIdentifier )
{
   CEventConfigurationStorage configStorage( *configurationManager );
   std::string                instance_specifier = "instance";

   configStorage.m_instanceItcMpg.push_back( std::pair<ara::com::InstanceIdentifier, dia::dem::ITC>( ara::com::InstanceIdentifier( bosch::vrte::dia::rb_diag_common::StringHasher::hash( instance_specifier ) ), 0x001 ) );

   auto itc = configStorage.getItcByMonitorIdentifier( ara::com::InstanceIdentifier( ( bosch::vrte::dia::rb_diag_common::StringHasher::hash( instance_specifier ) ) ) );

   ASSERT_EQ( itc.value_or( 0x002 ), 0x001 );
}

///<dt>Description</dt><dd>CEventConfigurationStorage getItcByMonitorIdentifier key not found</dd>
///<dt>Expected result</dt><dd>getItcByMonitorIdentifier returns empty</dd>
TEST_F( CEventConfigurationStorage_UT, getItcByMonitorIdentifier_key_not_found )
{
   CEventConfigurationStorage configStorage( *configurationManager );
   std::string                instance_specifier = "instance";

   configStorage.m_instanceItcMpg.push_back( std::pair<ara::com::InstanceIdentifier, dia::dem::ITC>( ara::com::InstanceIdentifier( bosch::vrte::dia::rb_diag_common::StringHasher::hash( instance_specifier ) ), 0x001 ) );

   std::string instance_specifier_1 = "instance1"; //search for a different specifier
   auto        itc                  = configStorage.getItcByMonitorIdentifier( ara::com::InstanceIdentifier( bosch::vrte::dia::rb_diag_common::StringHasher::hash( instance_specifier_1 ) ) );

   ASSERT_FALSE( itc.has_value() );
}

///<dt>Description</dt><dd>CEventConfigurationStorage getMonitorIdentifierByItc</dd>
///<dt>Expected result</dt><dd>getMonitorIdentifierByItc returns valid value</dd>
TEST_F( CEventConfigurationStorage_UT, getMonitorIdentifierByItc )
{
   CEventConfigurationStorage configStorage( *configurationManager );

   configStorage.m_itcInstanceMpg.insert( std::pair<dia::dem::ITC, std::string>( 0x001, "instance" ) );
   std::string instance_specifier = "instance";
   auto        id                 = configStorage.getMonitorIdentifierByItc( 0x001 );

   ASSERT_EQ( instance_specifier, *id );
}

///<dt>Description</dt><dd>CEventConfigurationStorage getMonitorIdentifierByItc key not found</dd>
///<dt>Expected result</dt><dd>getMonitorIdentifierByItc returns empty</dd>
TEST_F( CEventConfigurationStorage_UT, getMonitorIdentifierByItc_key_not_found )
{
   CEventConfigurationStorage configStorage( *configurationManager );

   configStorage.m_itcInstanceMpg.insert( std::pair<dia::dem::ITC, std::string>( 0x001, "instance" ) );
   std::string instance_specifier = "instance";
   auto        id                 = configStorage.getMonitorIdentifierByItc( 0x002 );

   ASSERT_EQ( false, id.has_value() );
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace diagetAttributeByIDint32
