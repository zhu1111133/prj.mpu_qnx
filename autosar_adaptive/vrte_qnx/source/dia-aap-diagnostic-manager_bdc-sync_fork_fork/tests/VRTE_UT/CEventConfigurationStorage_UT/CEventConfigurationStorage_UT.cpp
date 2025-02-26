//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

#include "aradiagd_flatcfg_generated.h"
#define private   public
#include <dia/vrteplugin/rbdiag/eventmanagement/CEventConfigurationStorage.h>
#undef private
#include <dia_ConfigurationItem.h>
#include <dia_ConfigurationManagerMock.cpp>
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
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
      configurationManager = ukernel::getInstanceOfConfigurationManager();
      ASSERT_NE( configurationManager, nullptr );
      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();
      flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
      ON_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) )
      .WillByDefault( [&](auto arg0, auto& arg1) -> tDiaResult
                  {
                     EXPECT_EQ( arg0, "FlatBufferPointer" );
                     arg1 = flatBufferPtr;

                     return DIA_SUCCESS;
                  } );
   }

   virtual void TearDown()
   {
      dia::ukernel::ConfigurationManager::deleteInstance();
   }

   dia::ukernel::ConfigurationManager*                       configurationManager = nullptr;
   std::shared_ptr<dia::ukernel::ConfigurationItem>          configItemsMock {};
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr {};
};

/// Test CEventConfigurationStorage queryConfigurationItem returns null pointer.
/// Expected Result : flatBufferPtr is null.
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_queryConfigurationItem_ReturnNull )
{
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( nullptr ) );
   CEventConfigurationStorage configStorage( *configurationManager );
}

/// Test CEventConfigurationStorage constructor query config call fails and returns null pointer.
/// Expected Result : flatBufferPtr is null.
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_flatbuffer_ReturnNullPointer )
{
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( configItemsMock ) );
   CEventConfigurationStorage configStorage( *configurationManager );
}

/// Test CEventConfigurationStorage constructor query config  call success flatbuffer and dia_vrteplugin_rbdiag_eventmanagement returns nullptr .
/// Expected Result : dia_vrteplugin_rbdiag_eventmanagement returns nullptr.
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_EventManagement_ReturnNullPointer )
{
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( configItemsMock ) );
   CEventConfigurationStorage configStorage( *configurationManager );
}

/// Test Method:
/// test_equi_class
/// Test CEventConfigurationStorage initialization when dia_vrteplugin_rbdiag_eventmanagement does not contain diagnosticEvents node
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_EventManagement_contains_no_events )
{
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;

   eventVec.push_back( nullptr );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( configItemsMock ) );
   CEventConfigurationStorage configStorage( *configurationManager );
}

/// Test CEventConfigurationStorage constructor calls diagnosticEvents and returns nullptr.
/// Expected Result : diagnosticEvents and returns nullptr.
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_diagnosticEvent_ReturnNullpointer )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;

   diagnosticEventVec.push_back( &diagnosticEventObj );
   eventVec.push_back( &eventObj );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( configItemsMock ) );
   EXPECT_NE( flatBufferPtr, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

/// Test CEventConfigurationStorage calls diagnosticEvents and returns valid pointer.
/// Expected Result : diagnosticEvents and returns valid pointer.
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_diagnosticEvent_Returnpointer )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;

   diagnosticEventVec.push_back( &diagnosticEventObj );
   eventVec.push_back( &eventObj );

   EXPECT_CALL( diagnosticEventObj, itc() ).WillOnce( Return( 0 ) );
   EXPECT_CALL( diagnosticEventObj, memoryId() ).WillOnce( Return( 0 ) );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).Times( 2 ).WillRepeatedly( Return( &diagnosticEventVec ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( diagnosticEventObj, eventName() ).WillOnce( Return( nullptr ) );
   EXPECT_NE( flatBufferPtr, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

/// Test CEventConfigurationStorage gets valid configuration using diagnosticEvents pointer.
/// Expected Result : configuration is not null.
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_diagnosticEvent_return_ProcessIdentifier_InstanceSpecifier_itc_null )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;
   ARADIAGDFlatBuffer::flatbuffer::String                                                          eventName( "eventName" );
   uint32_t                                                                                        itcNumber = 0;
   uint16_t                                                                                        memoryId  = 0;

   eventVec.push_back( &eventObj );
   diagnosticEventVec.push_back( &diagnosticEventObj );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).Times( 2 ).WillRepeatedly( Return( &diagnosticEventVec ) );
   EXPECT_CALL( diagnosticEventObj, eventName() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( diagnosticEventObj, itc() ).WillOnce( Return( itcNumber ) );
   EXPECT_CALL( diagnosticEventObj, memoryId() ).WillOnce( Return( memoryId ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( configItemsMock ) );
   EXPECT_NE( flatBufferPtr, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

/// Test CEventConfigurationStorage gets valid configuration using diagnosticEvents pointer.
/// Expected Result : configuration is not null.
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_diagnosticEvent_return_ProcessIdentifier_InstanceSpecifier_itc_memoryId )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;
   ARADIAGDFlatBuffer::flatbuffer::String                                                          eventName( "eventName" );
   uint32_t                                                                                        itcNumber = 0;
   uint16_t                                                                                        memoryId  = 0;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock                              proxyFactoryMock;
   ::com::ServiceHandle                                                                            handle { ara::com::InstanceIdentifier( std::string( "instance" ) ) };

   eventVec.push_back( &eventObj );
   diagnosticEventVec.push_back( &diagnosticEventObj );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).Times( 2 ).WillRepeatedly( Return( &diagnosticEventVec ) );
   EXPECT_CALL( diagnosticEventObj, eventName() ).WillOnce( Return( &eventName ) );
   EXPECT_CALL( diagnosticEventObj, itc() ).WillOnce( Return( itcNumber ) );
   EXPECT_CALL( diagnosticEventObj, memoryId() ).WillOnce( Return( memoryId ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( proxyFactoryMock, getSingleProxyHandle( _ ) ).WillOnce( Return( handle ) );
   EXPECT_NE( flatBufferPtr, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

/// Test Method:
/// test_equi_class
/// Test CEventConfigurationStorage initialization when map is filled with duplicate instance id
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_duplicate_instance )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;
   ARADIAGDFlatBuffer::flatbuffer::String                                                          eventName( "eventName" );
   uint32_t                                                                                        itcNumber = 0;
   uint16_t                                                                                        memoryId  = 0;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock                              proxyFactoryMock;
   ::com::ServiceHandle                                                                            handle { ara::com::InstanceIdentifier( std::string( "instance" ) ) };

   eventVec.push_back( &eventObj );
   diagnosticEventVec.push_back( &diagnosticEventObj );
   diagnosticEventVec.push_back( &diagnosticEventObj );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).Times( 2 ).WillRepeatedly( Return( &diagnosticEventVec ) );
   EXPECT_CALL( diagnosticEventObj, eventName() ).Times( 2 ).WillRepeatedly( Return( &eventName ) );
   EXPECT_CALL( diagnosticEventObj, itc() ).Times( 2 ).WillRepeatedly( Return( itcNumber ) );
   EXPECT_CALL( diagnosticEventObj, memoryId() ).Times( 2 ).WillRepeatedly( Return( memoryId ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( proxyFactoryMock, getSingleProxyHandle( _ ) ).Times( 2 ).WillRepeatedly( Return( handle ) );
   EXPECT_NE( flatBufferPtr, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

/// Test Method:
/// test_equi_class
/// Test CEventConfigurationStorage initialization when map is filled with duplicate itc
TEST_F( CEventConfigurationStorage_UT, CEventConfigurationStorage_constructor_duplicate_itc )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;
   ARADIAGDFlatBuffer::flatbuffer::String                                                          eventName( "eventName" );
   uint32_t                                                                                        itcNumber = 1;
   uint16_t                                                                                        memoryId  = 0;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock                              proxyFactoryMock;
   ::com::ServiceHandle                                                                            handle { ara::com::InstanceIdentifier( std::string( "instance" ) ) };
   ::com::ServiceHandle                                                                            handleSecond { ara::com::InstanceIdentifier( std::string( "instanceId" ) ) };

   eventVec.push_back( &eventObj );
   diagnosticEventVec.push_back( &diagnosticEventObj );
   diagnosticEventVec.push_back( &diagnosticEventObj );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).Times( 2 ).WillRepeatedly( Return( &diagnosticEventVec ) );
   EXPECT_CALL( diagnosticEventObj, eventName() ).Times( 2 ).WillRepeatedly( Return( &eventName ) );
   EXPECT_CALL( diagnosticEventObj, itc() ).Times( 2 ).WillRepeatedly( Return( itcNumber ) );
   EXPECT_CALL( diagnosticEventObj, memoryId() ).Times( 2 ).WillRepeatedly( Return( memoryId ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( proxyFactoryMock, getSingleProxyHandle( _ ) ).Times( 2 ).WillOnce( Return( handle ) ).WillOnce( Return( handleSecond ) );
   EXPECT_NE( flatBufferPtr, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );
}

/// Test CEventConfigurationStorage class method getMonitorIdentifierByItc.
/// Expected Result : getMonitorIdentifierByItc returns valid value.
TEST_F( CEventConfigurationStorage_UT, getMonitorIdentifierByItc )
{
   CEventConfigurationStorage configStorage( *configurationManager );

   configStorage.m_itcInstanceMapping.insert( std::pair<dia::dem::ITC, std::string>( 0x001, "instance" ) );
   std::string instance_specifier = "instance";
   auto        id                 = configStorage.getMonitorIdentifierByItc( 0x001 );

   ASSERT_EQ( instance_specifier, *id );
}

/// Test CEventConfigurationStorage class method getMonitorIdentifierByItc key not found.
/// Expected Result : getMonitorIdentifierByItc returns empty.
TEST_F( CEventConfigurationStorage_UT, getMonitorIdentifierByItc_key_not_found )
{
   CEventConfigurationStorage configStorage( *configurationManager );

   configStorage.m_itcInstanceMapping.insert( std::pair<dia::dem::ITC, std::string>( 0x001, "instance" ) );
   std::string instance_specifier = "instance";
   auto        id                 = configStorage.getMonitorIdentifierByItc( 0x002 );

   ASSERT_EQ( false, id.has_value() );
}

/// Test Method:
/// test_equi_class
/// Test getConfig method when passed key is found
TEST_F( CEventConfigurationStorage_UT, getConfig_key_found )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;
   ARADIAGDFlatBuffer::flatbuffer::String                                                          eventName( "eventName" );
   uint32_t                                                                                        itcNumber = 0;
   uint16_t                                                                                        memoryId  = 0;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock                              proxyFactoryMock;
   ::com::ServiceHandle                                                                            handle { ara::com::InstanceIdentifier( std::string( "instance" ) ) };

   eventVec.push_back( &eventObj );
   diagnosticEventVec.push_back( &diagnosticEventObj );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).Times( 2 ).WillRepeatedly( Return( &diagnosticEventVec ) );
   EXPECT_CALL( diagnosticEventObj, eventName() ).WillOnce( Return( &eventName ) );
   EXPECT_CALL( diagnosticEventObj, itc() ).WillOnce( Return( itcNumber ) );
   EXPECT_CALL( diagnosticEventObj, memoryId() ).WillOnce( Return( memoryId ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( proxyFactoryMock, getSingleProxyHandle( _ ) ).WillOnce( Return( handle ) );
   EXPECT_NE( flatBufferPtr, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );

   ASSERT_NE( nullptr, configStorage.getConfig( std::string( "instance" ) ) );
}

/// Test Method:
/// test_equi_class
/// Test getConfig method when passed kay is not found
TEST_F( CEventConfigurationStorage_UT, getConfig_key_not_found )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;
   ARADIAGDFlatBuffer::flatbuffer::String                                                          eventName( "eventName" );
   uint32_t                                                                                        itcNumber = 0;
   uint16_t                                                                                        memoryId  = 0;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock                              proxyFactoryMock;
   ::com::ServiceHandle                                                                            handle { ara::com::InstanceIdentifier( std::string( "instance" ) ) };

   eventVec.push_back( &eventObj );
   diagnosticEventVec.push_back( &diagnosticEventObj );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).Times( 2 ).WillRepeatedly( Return( &diagnosticEventVec ) );
   EXPECT_CALL( diagnosticEventObj, eventName() ).WillOnce( Return( &eventName ) );
   EXPECT_CALL( diagnosticEventObj, itc() ).WillOnce( Return( itcNumber ) );
   EXPECT_CALL( diagnosticEventObj, memoryId() ).WillOnce( Return( memoryId ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( proxyFactoryMock, getSingleProxyHandle( _ ) ).WillOnce( Return( handle ) );
   EXPECT_NE( flatBufferPtr, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );

   ASSERT_EQ( nullptr, configStorage.getConfig( std::string( "instanceId" ) ) );
}

/// Test that getMonitorHandles method returns service handles.
TEST_F( CEventConfigurationStorage_UT, getMonitorHandles )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          eventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> eventVec;
   ARADIAGDFlatBuffer::DiagnosticEvent                                                             diagnosticEventObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiagnosticEvent*>                    diagnosticEventVec;
   ARADIAGDFlatBuffer::flatbuffer::String                                                          eventName( "eventName" );
   uint32_t                                                                                        itcNumber = 0;
   uint16_t                                                                                        memoryId  = 0;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock                              proxyFactoryMock;
   ::com::ServiceHandle                                                                            handle { ara::com::InstanceIdentifier( std::string( "instance" ) ) };

   eventVec.push_back( &eventObj );
   diagnosticEventVec.push_back( &diagnosticEventObj );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).WillOnce( Return( &eventVec ) );
   EXPECT_CALL( eventObj, diagnosticEvents() ).Times( 2 ).WillRepeatedly( Return( &diagnosticEventVec ) );
   EXPECT_CALL( diagnosticEventObj, eventName() ).WillOnce( Return( &eventName ) );
   EXPECT_CALL( diagnosticEventObj, itc() ).WillOnce( Return( itcNumber ) );
   EXPECT_CALL( diagnosticEventObj, memoryId() ).WillOnce( Return( memoryId ) );
   EXPECT_CALL( *configurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( proxyFactoryMock, getSingleProxyHandle( _ ) ).WillOnce( Return( handle ) );
   EXPECT_NE( flatBufferPtr, nullptr );
   CEventConfigurationStorage configStorage( *configurationManager );

   EXPECT_FALSE( configStorage.getMonitorHandles().empty() );
   EXPECT_EQ( configStorage.getMonitorHandles().front(), handle );
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
