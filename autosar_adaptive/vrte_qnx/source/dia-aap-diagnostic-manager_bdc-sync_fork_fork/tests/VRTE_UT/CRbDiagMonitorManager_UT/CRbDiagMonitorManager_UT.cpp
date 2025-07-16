//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::_;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::Test;
#define private   public
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagMonitorManager.h>
#undef private
#include <memory>
#include <com/Types.hpp>
#include <dia_IDemEventMemoryListener.h>
#include <ara/core/optional.h>
#include <ara/core/instance_specifier.h>
#include <Ukernel/dia_InterfaceManager.h>
#include <aradiagd_flatcfg_generated.h>

using namespace dia::vrteplugin::rbdiag::eventmanagement;
using namespace dia;
using namespace dia::ukernel;
using CRbDiagMonitorProxy = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxy;
class CRbDiagMonitorManager_UT
   : public Test
{
public:
   virtual ~CRbDiagMonitorManager_UT()
   {
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }

   std::unique_ptr<CEventConfigurationStorage> m_config_storage_up { std::make_unique<CEventConfigurationStorage>() };
   std::unique_ptr<CRbDiagMonitorManager>      m_managerObj_up { std::make_unique<CRbDiagMonitorManager>( *m_config_storage_up ) };
};

/// Test CRbDiagMonitorManager activate success.
/// Expected result: activate returns DIA_SUCCESS.
TEST_F( CRbDiagMonitorManager_UT, activate_success )
{
   InterfaceManagerMock<dia::dem::IDemEventMemoryListener>    interfaceMock;
   std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> event_sp = std::make_shared<const ARADIAGDFlatBuffer::DiagnosticEvent>();
   ::com::ServiceHandle                                       handle { ara::com::InstanceIdentifier( std::string( "instance" ) ) };
   std::vector<::com::ServiceHandle>                          serviceHandles { handle };

   EXPECT_CALL( *event_sp, itc() ).Times( 2 ).WillRepeatedly( Return( 0x001 ) );
   EXPECT_CALL( *m_config_storage_up, getConfig( _ ) ).WillOnce( Return( event_sp ) );
   EXPECT_CALL( *m_config_storage_up, getMonitorHandles() ).WillOnce( ReturnRef( serviceHandles ) );
   EXPECT_CALL( interfaceMock, setInterfaceListener( _ ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( m_managerObj_up->activate(), dia::DIA_SUCCESS );
}

/// Test activate when getConfig() returns nullptr.
/// Expected Result : activate failure.
TEST_F( CRbDiagMonitorManager_UT, activate_failure_getConfig_nullptr )
{
   InterfaceManagerMock<dia::dem::IDemEventMemoryListener>    interfaceMock;
   std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> event_sp = std::make_shared<const ARADIAGDFlatBuffer::DiagnosticEvent>();
   ::com::ServiceHandle                                       handle { ara::com::InstanceIdentifier( std::string( "instance" ) ) };
   std::vector<::com::ServiceHandle>                          serviceHandles { handle };

   EXPECT_CALL( *m_config_storage_up, getConfig( _ ) ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *m_config_storage_up, getMonitorHandles() ).WillOnce( ReturnRef( serviceHandles ) );
   EXPECT_CALL( interfaceMock, setInterfaceListener( _ ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( m_managerObj_up->activate(), dia::DIA_SUCCESS );
   EXPECT_EQ( 0U, m_managerObj_up->m_monitors.size() );
}

/// Test activate when setInterfaceListener return failure.
/// Expected Result : activate failure.
TEST_F( CRbDiagMonitorManager_UT, activate_failure_setInterfaceListener_failed )
{
   InterfaceManagerMock<dia::dem::IDemEventMemoryListener> interfaceMock;

   EXPECT_CALL( *m_config_storage_up, getMonitorHandles() ).Times( 0U );
   EXPECT_CALL( interfaceMock, setInterfaceListener( _ ) ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_EQ( m_managerObj_up->activate(), dia::DIA_FAILED );
   EXPECT_EQ( 0U, m_managerObj_up->m_monitors.size() );
}

/// Test activate when monitor map has the instance id already present.
/// Expected Result : activate success.
TEST_F( CRbDiagMonitorManager_UT, activate_instance_id_already_available )
{
   InterfaceManagerMock<dia::dem::IDemEventMemoryListener>    interfaceMock;
   std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> event_sp = std::make_shared<const ARADIAGDFlatBuffer::DiagnosticEvent>();
   ::com::ServiceHandle                                       handle { ara::com::InstanceIdentifier( std::string( "instance" ) ) };
   std::vector<::com::ServiceHandle>                          serviceHandles { handle };
   auto                                                       monitor = std::make_unique<CRbDiagMonitorWrapper>( handle, 0x001U );

   m_managerObj_up->m_monitors.emplace( std::string( "instance" ), std::move( monitor ) );

   EXPECT_CALL( *m_config_storage_up, getConfig( _ ) ).Times( 0 );
   EXPECT_CALL( *m_config_storage_up, getMonitorHandles() ).WillOnce( ReturnRef( serviceHandles ) );
   EXPECT_CALL( interfaceMock, setInterfaceListener( _ ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( m_managerObj_up->activate(), dia::DIA_SUCCESS );
   EXPECT_EQ( 1U, m_managerObj_up->m_monitors.size() );
}

/// Test CRbDiagMonitorManager dectivate success.
/// Expected result: deactivate returns DIA_SUCCESS.
TEST_F( CRbDiagMonitorManager_UT, deactivate_success )
{
   InterfaceManagerMock<dia::dem::IDemEventMemoryListener> interfaceMock;

   EXPECT_CALL( interfaceMock, unsetInterfaceListener( _ ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( m_managerObj_up->deactivate(), dia::DIA_SUCCESS );
   EXPECT_TRUE( m_managerObj_up->m_monitors.empty() );
}

/// Test CRbDiagMonitorManager onEventMemoryClear method .
/// Expected Result : onEventMemoryClear call success.
TEST_F( CRbDiagMonitorManager_UT, check_onEventMemoryClear )
{
   ara::com::InstanceIdentifier                               l_handle( std::string( "id" ) );
   CRbDiagMonitorProxy::HandleType                            h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper>                     monitor;
   std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> event_sp = std::make_shared<const ARADIAGDFlatBuffer::DiagnosticEvent>();

   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor ) );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getConfig( _ ) ).WillOnce( Return( event_sp ) );
   EXPECT_CALL( *event_sp, memoryId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_managerObj_up->m_monitors.at( "id" ), initMonitor( _ ) ).Times( 1 );
   m_managerObj_up->onEventMemoryClear( 1 );
}

/// Test CRbDiagMonitorManager onEventMemoryClear with nullptr in map .
/// Expected Result : onEventMemoryClear with nullptr in map checked.
TEST_F( CRbDiagMonitorManager_UT, check_onEventMemoryClear_nullptr_map_value )
{
   ara::com::InstanceIdentifier           l_handle( std::string( "id" ) );
   CRbDiagMonitorProxy::HandleType        h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper> monitor { nullptr };

   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor ) );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getConfig( _ ) ).Times( 0 );
   m_managerObj_up->onEventMemoryClear( 1 );
}

/// Test Method:
/// test_interface, test_equi_class
/// Test onEventMemoryClear when getConfig returns nullptr
TEST_F( CRbDiagMonitorManager_UT, check_onEventMemoryClear_event_ptr_nullptr )
{
   ara::com::InstanceIdentifier                               l_handle( std::string( "id" ) );
   CRbDiagMonitorProxy::HandleType                            h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper>                     monitor;
   std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> event_sp { nullptr };

   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor ) );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getConfig( _ ) ).WillOnce( Return( event_sp ) );


   EXPECT_CALL( *m_managerObj_up->m_monitors.at( "id" ), initMonitor( _ ) ).Times( 0 );
   m_managerObj_up->onEventMemoryClear( 1 );
}

/// Test Method:
/// test_interface, test_equi_class
/// Test onEventMemoryClear when getConfig returns valid pointer but memoryId does not match.
TEST_F( CRbDiagMonitorManager_UT, check_onEventMemoryClear_memoryId_no_match )
{
   ara::com::InstanceIdentifier                               l_handle( std::string( "id" ) );
   CRbDiagMonitorProxy::HandleType                            h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper>                     monitor;
   std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> event_sp = std::make_shared<const ARADIAGDFlatBuffer::DiagnosticEvent>();

   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor ) );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getConfig( _ ) ).WillOnce( Return( event_sp ) );
   EXPECT_CALL( *event_sp, memoryId() ).WillOnce( Return( 2 ) );

   EXPECT_CALL( *m_managerObj_up->m_monitors.at( "id" ), initMonitor( _ ) ).Times( 0 );
   m_managerObj_up->onEventMemoryClear( 1 );
}
/// Test CRbDiagMonitorManager onEventMemoryClear with empty map.
/// Expected Result : onEventMemoryClear with empty map checked.
TEST_F( CRbDiagMonitorManager_UT, check_onEventMemoryClear_with_empty_m_monitors_map )
{
   std::shared_ptr<const dem::EventRecord>              record = std::make_shared<const dem::EventRecord>();
   std::vector<std::shared_ptr<const dem::EventRecord>> event_record;
   ara::core::Optional<std::string>                     id( "id" );

   event_record.push_back( record );
   EXPECT_CALL( *event_record[0], getITC() ).Times( 1 );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getMonitorIdentifierByItc( _ ) ).WillOnce( Return( id ) );
   m_managerObj_up->onEventMemoryClear( 1, event_record );
}

/// Test CRbDiagMonitorManager onEventMemoryClear with eventRecord method call.
/// Expected Result : onEventMemoryClear eventRecord call success.
TEST_F( CRbDiagMonitorManager_UT, check_onEventMemoryClear_with_event_record )
{
   std::shared_ptr<const dem::EventRecord>              record = std::make_shared<const dem::EventRecord>();
   std::vector<std::shared_ptr<const dem::EventRecord>> event_record;
   ara::core::Optional<std::string>                     id( "id" );

   event_record.push_back( record );
   ara::com::InstanceIdentifier           l_handle( std::string( "id" ) );
   CRbDiagMonitorProxy::HandleType        h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor ) );

   EXPECT_CALL( *event_record[0], getITC() ).Times( 1 );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getMonitorIdentifierByItc( _ ) ).WillOnce( Return( id ) );
   EXPECT_CALL( *m_managerObj_up->m_monitors.at( "id" ), initMonitor( _ ) ).Times( 1 );
   m_managerObj_up->onEventMemoryClear( 1, event_record );
}

/// Test CRbDiagMonitorManager getMonitorFromEventRecord with empty map.
/// Expected Result : getMonitorFromEventRecord returns nullptr.
TEST_F( CRbDiagMonitorManager_UT, check_getMonitorFromEventRecord_with_empty_m_monitors_map )
{
   std::shared_ptr<const dem::EventRecord> record_sp { std::make_shared<const dem::EventRecord>() };
   ara::core::Optional<std::string>        id { "id" };

   EXPECT_CALL( *record_sp, getITC() ).Times( 1 );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getMonitorIdentifierByItc( _ ) ).WillOnce( Return( id ) );
   EXPECT_EQ( nullptr, m_managerObj_up->getMonitorFromEventRecord( record_sp.get() ) );
}

/// Test CRbDiagMonitorManager getMonitorFromEventRecord with no monitorIdentifier.
/// Expected Result : getMonitorFromEventRecord returns nullptr.
TEST_F( CRbDiagMonitorManager_UT, check_getMonitorFromEventRecord_with_event_record_no_monitorId )
{
   std::shared_ptr<const dem::EventRecord> record_sp { std::make_shared<const dem::EventRecord>() };
   ara::core::Optional<std::string>        id;

   EXPECT_CALL( *record_sp, getITC ).Times( 1 );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getMonitorIdentifierByItc( _ ) ).WillOnce( Return( id ) );
   EXPECT_EQ( nullptr, m_managerObj_up->getMonitorFromEventRecord( record_sp.get() ) );
}

/// Test CRbDiagMonitorManager getMonitorFromEventRecord with map containing nullptr.
/// Expected Result : getMonitorFromEventRecord returns nullptr.
TEST_F( CRbDiagMonitorManager_UT, check_getMonitorFromEventRecord_with_event_record_nullptr_in_map )
{
   std::shared_ptr<const dem::EventRecord> record_sp { std::make_shared<const dem::EventRecord>() };
   ara::core::Optional<std::string>        id { "id" };

   std::unique_ptr<CRbDiagMonitorWrapper> monitor_up;

   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor_up ) );

   EXPECT_CALL( *record_sp, getITC() ).Times( 1 );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getMonitorIdentifierByItc( _ ) ).WillOnce( Return( id ) );
   EXPECT_EQ( nullptr, m_managerObj_up->getMonitorFromEventRecord( record_sp.get() ) );
}

/// Test CRbDiagMonitorManager getMonitorFromEventRecord with success.
/// Expected Result : getMonitorFromEventRecord returns the correct monitor.
TEST_F( CRbDiagMonitorManager_UT, check_getMonitorFromEventRecord )
{
   std::shared_ptr<const dem::EventRecord> record_sp { std::make_shared<const dem::EventRecord>() };
   ara::core::Optional<std::string>        id { "id" };

   ara::com::InstanceIdentifier           l_handle { std::string( "id" ) };
   CRbDiagMonitorProxy::HandleType        h_handle { l_handle };
   std::unique_ptr<CRbDiagMonitorWrapper> monitor_up { std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 ) };

   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor_up ) );

   EXPECT_CALL( *record_sp, getITC() ).Times( 1 );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getMonitorIdentifierByItc( _ ) ).WillOnce( Return( id ) );
   EXPECT_EQ( m_managerObj_up->m_monitors["id"].get(), m_managerObj_up->getMonitorFromEventRecord( record_sp.get() ) );
}

/// Test CRbDiagMonitorManager getMonitorFromEventRecord with eventRecord nullptr.
/// Expected Result : getMonitorFromEventRecord returns nullptr.
TEST_F( CRbDiagMonitorManager_UT, check_getMonitorFromEventRecord_with_event_record_nullptr )
{
   EXPECT_EQ( nullptr, m_managerObj_up->getMonitorFromEventRecord( nullptr ) );
}

/// Test CRbDiagMonitorManager onGetFaultDetectionCounter success.
/// Expected Result : onGetFaultDetectionCounter is correctly retrieved.
TEST_F( CRbDiagMonitorManager_UT, test_onGetFaultDetectionCounter )
{
   std::shared_ptr<const dem::EventRecord> record_sp { std::make_shared<const dem::EventRecord>() };
   ara::core::Optional<std::string>        id { "id" };
   int8_t                                  fdc = 0;

   ara::com::InstanceIdentifier           l_handle { std::string( "id" ) };
   CRbDiagMonitorProxy::HandleType        h_handle { l_handle };
   std::unique_ptr<CRbDiagMonitorWrapper> monitor_up { std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 ) };

   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor_up ) );

   EXPECT_CALL( *record_sp, getITC() ).Times( 1 );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getMonitorIdentifierByItc( _ ) ).WillOnce( Return( id ) );
   EXPECT_CALL( *m_managerObj_up->m_monitors.at( "id" ), getFaultDetectionCounter() ).WillOnce( Return( 127 ) );
   m_managerObj_up->onGetFaultDetectionCounter( record_sp.get(), fdc );

   EXPECT_EQ( 127, fdc );
}

/// Test CRbDiagMonitorManager onGetFaultDetectionCounter no monitors.
/// Expected Result : onGetFaultDetectionCounter fdc is not retrieved.
TEST_F( CRbDiagMonitorManager_UT, test_onGetFaultDetectionCounter_no_monitor )
{
   std::shared_ptr<const dem::EventRecord> record_sp { std::make_shared<const dem::EventRecord>() };
   ara::core::Optional<std::string>        id;
   int8_t                                  fdc { 0 };

   EXPECT_CALL( *record_sp, getITC ).Times( 1 );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getMonitorIdentifierByItc( _ ) ).WillOnce( Return( id ) );
   m_managerObj_up->onGetFaultDetectionCounter( record_sp.get(), fdc );

   EXPECT_EQ( 0, fdc );
}

/// Test CRbDiagMonitorManager onSetControlDTC success.
/// Expected Result : onSetControlDTC call checked.
TEST_F( CRbDiagMonitorManager_UT, check_onSetControlDTC )
{
   ara::com::InstanceIdentifier                               l_handle( std::string( "id" ) );
   CRbDiagMonitorProxy::HandleType                            h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper>                     monitor;
   std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> event_sp = std::make_shared<const ARADIAGDFlatBuffer::DiagnosticEvent>();


   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor ) );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getConfig( _ ) ).WillOnce( Return( event_sp ) );
   EXPECT_CALL( *event_sp, memoryId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_managerObj_up->m_monitors.at( "id" ), handleControlDtcStatusChanged( _ ) ).Times( 1 );

   m_managerObj_up->onSetControlDTC( 1, 0x01, 0x02 );
}

/// Test Method:
/// test_interface, test_equi_class
/// Test onSetControlDTC when getConfig returns nullptr.
TEST_F( CRbDiagMonitorManager_UT, check_onSetControlDTC_getConfig_nullptr )
{
   ara::com::InstanceIdentifier                               l_handle( std::string( "id" ) );
   CRbDiagMonitorProxy::HandleType                            h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper>                     monitor;
   std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> event_sp { nullptr };


   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor ) );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getConfig( _ ) ).WillOnce( Return( event_sp ) );
   EXPECT_CALL( *m_managerObj_up->m_monitors.at( "id" ), handleControlDtcStatusChanged( _ ) ).Times( 0 );
   m_managerObj_up->onSetControlDTC( 1, 0x01, 0x02 );
}

/// Test Method:
/// test_interface, test_equi_class
/// Test onSetControlDTC when memoryID does not match.
TEST_F( CRbDiagMonitorManager_UT, check_onSetControlDTC_memoryId_no_match )
{
   ara::com::InstanceIdentifier                               l_handle( std::string( "id" ) );
   CRbDiagMonitorProxy::HandleType                            h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper>                     monitor;
   std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> event_sp = std::make_shared<const ARADIAGDFlatBuffer::DiagnosticEvent>();


   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor ) );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getConfig( _ ) ).WillOnce( Return( event_sp ) );
   EXPECT_CALL( *event_sp, memoryId() ).WillOnce( Return( 2 ) );
   EXPECT_CALL( *m_managerObj_up->m_monitors.at( "id" ), handleControlDtcStatusChanged( _ ) ).Times( 0 );
   m_managerObj_up->onSetControlDTC( 1, 0x01, 0x02 );
}

/// Test CRbDiagMonitorManager onSetControlDTC with map having nullptr.
/// Expected Result : onSetControlDTC call with nullptr in map checked.
TEST_F( CRbDiagMonitorManager_UT, check_onSetControlDTC_map_has_nullptr )
{
   ara::com::InstanceIdentifier           l_handle( std::string( "id" ) );
   CRbDiagMonitorProxy::HandleType        h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor ) );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getConfig( _ ) ).Times( 0 );
   m_managerObj_up->onSetControlDTC( 1, 0x01, 0x02 );
}

/// Test CRbDiagMonitorManager onSetControlDTC with previous control type ON success.
/// Expected Result : onSetControlDTC call checked.
TEST_F( CRbDiagMonitorManager_UT, check_onSetControlDTC_f_prevControlType_ON )
{
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getConfig( _ ) ).Times( 0 );
   m_managerObj_up->onSetControlDTC( 1, 0x01, 0x01 );
}


/// Test CRbDiagMonitorManager onSetControlDTC success when switching from ON to OFF.
/// Expected Result : onSetControlDTC is called
TEST_F( CRbDiagMonitorManager_UT, check_onSetControlDTC_on_off )
{
   ara::com::InstanceIdentifier                               l_handle( std::string( "id" ) );
   CRbDiagMonitorProxy::HandleType                            h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper>                     monitor;
   std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> event_sp = std::make_shared<const ARADIAGDFlatBuffer::DiagnosticEvent>();

   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor ) );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getConfig( _ ) ).WillOnce( Return( event_sp ) );
   EXPECT_CALL( *event_sp, memoryId() ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_managerObj_up->m_monitors.at( "id" ), handleControlDtcStatusChanged( _ ) ).Times( 1 );

   m_managerObj_up->onSetControlDTC( 1, 0x02, 0x01 );
}


/// Test CRbDiagMonitorManager onSetControlDTC when switching from ON to OFF with map having nullptr
/// Expected Result : onSetControlDTC is called
TEST_F( CRbDiagMonitorManager_UT, check_onSetControlDTC_on_off_map_has_nullptr )
{
   ara::com::InstanceIdentifier           l_handle( std::string( "id" ) );
   CRbDiagMonitorProxy::HandleType        h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   m_managerObj_up->m_monitors.emplace( "id", std::move( monitor ) );
   EXPECT_CALL( m_managerObj_up->m_eventConfiguration, getConfig( _ ) ).Times( 0 );
   m_managerObj_up->onSetControlDTC( 1, 0x02, 0x01 );
}
