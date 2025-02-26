//! @copyright 2021-2023 Robert Bosch GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::_;
using ::testing::An;
using ::testing::DoAll;
using ::testing::Eq;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::Test;
#define private   public
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagMonitorManager.h>
#undef private
#include <memory>
#include <mutex>
#include <dia_IDemInterfaceMock.h>
#include <ara/core/optional.h>
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>

bool glb_SetInterfaceResultFail = false;

using namespace bosch::vrte::dia::rb_diag_common;

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace monitor {

namespace proxy {

ara::core::Result<ara::com::FindServiceHandle> CRbDiagMonitorProxy::StartFindService(
   ara::com::FindServiceHandler<CRbDiagMonitorProxy::HandleType> handle )
{
   return CRbDiagMonitorProxyMock::GetDelegatee().StartFindService( handle );
}

} // namespace proxy

} // namespace monitor

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
using namespace dia::ukernel;
constexpr ComErrorDomain g_ComErrorDomain;
namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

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

   std::unique_ptr<CEventConfigurationStorage>                                                 config_storage = std::make_unique<CEventConfigurationStorage>();
   std::unique_ptr<CRbDiagMonitorManager>                                                      managerObj = std::make_unique<CRbDiagMonitorManager>( *config_storage );
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxyMock m_aradiagmock;
};

///<dt>Description</dt><dd>CRbDiagMonitorManager activate success</dd>
///<dt>Expected result</dt><dd>activate returns DIA_SUCCESS</dd>
TEST_F( CRbDiagMonitorManager_UT, activate_success )
{
   ara::com::FindServiceHandle handle = 1;

   EXPECT_CALL( m_aradiagmock, StartFindService( _ ) ).Times( 1 ).WillOnce( Return( handle ) );

   EXPECT_EQ( managerObj->activate(), dia::DIA_SUCCESS );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager activate failure</dd>
///<dt>Expected result</dt><dd>activate returns DIA_FAILED</dd>
TEST_F( CRbDiagMonitorManager_UT, activate_failed )
{
   EXPECT_CALL( m_aradiagmock, StartFindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<ara::com::FindServiceHandle>::FromError( ara::core::ErrorCode( static_cast<ara::core::ErrorDomain::CodeType>( 1 ), g_ComErrorDomain ) ) ) );

   EXPECT_EQ( managerObj->activate(), dia::DIA_FAILED );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager dectivate success</dd>
///<dt>Expected result</dt><dd>deactivate returns DIA_SUCCESS</dd>
TEST_F( CRbDiagMonitorManager_UT, deactivate_success )
{
   ara::com::FindServiceHandle handle = 1;

   EXPECT_CALL( m_aradiagmock, StartFindService( _ ) ).Times( 1 ).WillOnce( Return( handle ) );
   managerObj->activate();
   EXPECT_EQ( managerObj->deactivate(), dia::DIA_SUCCESS );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onServiceFound m_monitor Not empty success</dd>
///<dt>Expected result</dt><dd>onServiceFound for non empty monitor checked</dd>
TEST_F( CRbDiagMonitorManager_UT, onServiceFound_non_empty_m_monitors_success )
{
   managerObj->m_eventConfiguration.m_instanceItcMpg.insert( std::pair<std::string, dia::dem::ITC>( "id", 0x001 ) );
   ara::com::ServiceHandleContainer<CRbDiagMonitorProxy::HandleType> service_container;
   ara::com::InstanceIdentifier                                      l_handle( StringHasher::hash( ara::core::String( "id" ) ) );
   CRbDiagMonitorProxy::HandleType                                   h_handle( l_handle );

   service_container.push_back( h_handle );
   ara::com::FindServiceHandle            service_handle = 1;
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   managerObj->m_monitors.emplace( "id", std::move( monitor ) );

   managerObj->onServiceFound( service_container, service_handle );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onServiceFound: m_monitors already contains the proxy object</dd>
///<dt>Expected result</dt><dd>onServiceFound does not insert a proxy in m_monitors if it already exists</dd>
TEST_F( CRbDiagMonitorManager_UT, onServiceFound_monitorProxy_already_in_m_monitors )
{
   ara::com::ServiceHandleContainer<CRbDiagMonitorProxy::HandleType> service_container;
   ara::com::InstanceIdentifier                                      l_handle { StringHasher::hash( ara::core::String( "id" ) ) };
   CRbDiagMonitorProxy::HandleType                                   h_handle { l_handle };

   service_container.push_back( h_handle );
   ara::com::FindServiceHandle            service_handle { 1U };
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001U );
   managerObj->m_monitors.clear();
   managerObj->m_monitors.emplace( StringHasher::hash( std::string( "id" ) ), std::move( monitor ) );

   managerObj->onServiceFound( service_container, service_handle );

   EXPECT_EQ( 1U, managerObj->m_monitors.size() );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onServiceFound getItcByMonitorIdentifier returns no value</dd>
///<dt>Expected result</dt><dd>onServiceFound with getItcByMonitorIdentifier returns no value checked</dd>
TEST_F( CRbDiagMonitorManager_UT, onServiceFound_getItcByMonitorIdentifier_return_empty )
{
   ara::com::ServiceHandleContainer<CRbDiagMonitorProxy::HandleType> service_container;
   ara::com::InstanceIdentifier                                      l_handle( StringHasher::hash( ara::core::String( "id" ) ) );
   CRbDiagMonitorProxy::HandleType                                   h_handle( l_handle );

   service_container.push_back( h_handle );
   ara::core::Optional<dia::dem::ITC> itc;
   ara::com::FindServiceHandle        service_handle = 1;

   EXPECT_CALL( managerObj->m_eventConfiguration, getItcByMonitorIdentifier( _ ) ).Times( 1 ).WillOnce( Return( itc ) );
   managerObj->onServiceFound( service_container, service_handle );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onServiceFound success</dd>
///<dt>Expected result</dt><dd>onServiceFound checked</dd>
TEST_F( CRbDiagMonitorManager_UT, onServiceFound_success )
{
   managerObj->m_eventConfiguration.m_instanceItcMpg.insert( std::pair<std::string, dia::dem::ITC>( "id", 0x001 ) );
   ara::com::ServiceHandleContainer<CRbDiagMonitorProxy::HandleType> service_container;
   ara::com::InstanceIdentifier                                      l_handle( StringHasher::hash( ara::core::String( "id" ) ) );
   CRbDiagMonitorProxy::HandleType                                   h_handle( l_handle );

   service_container.push_back( h_handle );
   ara::com::FindServiceHandle        service_handle = 1;
   ara::core::Optional<dia::dem::ITC> itc( 0x001 );

   EXPECT_CALL( managerObj->m_eventConfiguration, getItcByMonitorIdentifier( _ ) ).Times( 1 ).WillOnce( Return( itc ) );
   managerObj->onServiceFound( service_container, service_handle );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onEventMemoryClear method </dd>
///<dt>Expected result</dt><dd>onEventMemoryClear call success</dd>
TEST_F( CRbDiagMonitorManager_UT, check_onEventMemoryClear )
{
   ara::com::InstanceIdentifier           l_handle( StringHasher::hash( ara::core::String( "id" ) ) );
   CRbDiagMonitorProxy::HandleType        h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   managerObj->m_monitors.emplace( "id", std::move( monitor ) );

   EXPECT_CALL( *managerObj->m_monitors.at( "id" ), initMonitor( _ ) ).Times( 1 );
   managerObj->onEventMemoryClear( 1 );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onEventMemoryClear with nullptr in map </dd>
///<dt>Expected result</dt><dd>onEventMemoryClear with nullptr in map checked</dd>
TEST_F( CRbDiagMonitorManager_UT, check_onEventMemoryClear_nullptr_map_value )
{
   ara::com::InstanceIdentifier           l_handle( StringHasher::hash( ara::core::String( "id" ) ) );
   CRbDiagMonitorProxy::HandleType        h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   managerObj->m_monitors.emplace( "id", std::move( monitor ) );
   managerObj->onEventMemoryClear( 1 );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onEventMemoryClear with empty map</dd>
///<dt>Expected result</dt><dd>onEventMemoryClear with empty map checked</dd>
TEST_F( CRbDiagMonitorManager_UT, check_onEventMemoryClear_with_empty_m_monitors_map )
{
   std::shared_ptr<const dem::EventRecord>              record = std::make_shared<const dem::EventRecord>();
   std::vector<std::shared_ptr<const dem::EventRecord>> event_record;
   ara::core::Optional<std::string>                     id( "id" );

   event_record.push_back( record );
   EXPECT_CALL( *event_record[0], getITC() ).Times( 1 );
   EXPECT_CALL( managerObj->m_eventConfiguration, getMonitorIdentifierByItc( _ ) ).Times( 1 ).WillOnce( Return( id ) );
   managerObj->onEventMemoryClear( 1, event_record );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onEventMemoryClear with no monitorIdentifier</dd>
///<dt>Expected result</dt><dd>onEventMemoryClear with no monitorIdentifier checked</dd>
TEST_F( CRbDiagMonitorManager_UT, check_onEventMemoryClear_with_event_record_no_monitorId )
{
   std::shared_ptr<const dem::EventRecord>              record = std::make_shared<const dem::EventRecord>();
   std::vector<std::shared_ptr<const dem::EventRecord>> event_record;
   ara::core::Optional<std::string>                     id;

   event_record.push_back( record );
   EXPECT_CALL( *event_record[0], getITC ).Times( 1 );
   EXPECT_CALL( managerObj->m_eventConfiguration, getMonitorIdentifierByItc( _ ) ).Times( 1 ).WillOnce( Return( id ) );
   managerObj->onEventMemoryClear( 1, event_record );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onEventMemoryClear with eventRecord method call with map containing nullptr</dd>
///<dt>Expected result</dt><dd>onEventMemoryClear eventRecord call with nullptr in map checked</dd>
TEST_F( CRbDiagMonitorManager_UT, check_onEventMemoryClear_with_event_record_nullptr_in_map )
{
   std::shared_ptr<const dem::EventRecord>              record = std::make_shared<const dem::EventRecord>();
   std::vector<std::shared_ptr<const dem::EventRecord>> event_record;
   ara::core::Optional<std::string>                     id( "id" );

   event_record.push_back( record );
   ara::com::InstanceIdentifier           l_handle( StringHasher::hash( ara::core::String( "id" ) ) );
   CRbDiagMonitorProxy::HandleType        h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   managerObj->m_monitors.emplace( "id", std::move( monitor ) );

   EXPECT_CALL( *event_record[0], getITC() ).Times( 1 );
   EXPECT_CALL( managerObj->m_eventConfiguration, getMonitorIdentifierByItc( _ ) ).Times( 1 ).WillOnce( Return( id ) );
   managerObj->onEventMemoryClear( 1, event_record );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onEventMemoryClear with eventRecord method call</dd>
///<dt>Expected result</dt><dd>onEventMemoryClear eventRecord call success</dd>
TEST_F( CRbDiagMonitorManager_UT, check_onEventMemoryClear_with_event_record )
{
   std::shared_ptr<const dem::EventRecord>              record = std::make_shared<const dem::EventRecord>();
   std::vector<std::shared_ptr<const dem::EventRecord>> event_record;
   ara::core::Optional<std::string>                     id( "id" );

   event_record.push_back( record );
   ara::com::InstanceIdentifier           l_handle( StringHasher::hash( ara::core::String( "id" ) ) );
   CRbDiagMonitorProxy::HandleType        h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   managerObj->m_monitors.emplace( "id", std::move( monitor ) );

   EXPECT_CALL( *event_record[0], getITC() ).Times( 1 );
   EXPECT_CALL( managerObj->m_eventConfiguration, getMonitorIdentifierByItc( _ ) ).Times( 1 ).WillOnce( Return( id ) );
   EXPECT_CALL( *managerObj->m_monitors.at( "id" ), initMonitor( _ ) ).Times( 1 );
   managerObj->onEventMemoryClear( 1, event_record );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onSetControlDTC success</dd>
///<dt>Expected result</dt><dd>onSetControlDTC call checked</dd>
TEST_F( CRbDiagMonitorManager_UT, check_onSetControlDTC )
{
   ara::com::InstanceIdentifier           l_handle( StringHasher::hash( ara::core::String( "id" ) ) );
   CRbDiagMonitorProxy::HandleType        h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   managerObj->m_monitors.emplace( "id", std::move( monitor ) );

   EXPECT_CALL( *managerObj->m_monitors.at( "id" ), handleControlDtcStatusChanged( _ ) ).Times( 1 );

   managerObj->onSetControlDTC( 0x01, 0x02 );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onSetControlDTC with map having nullptr</dd>
///<dt>Expected result</dt><dd>onSetControlDTC call with nullptr in map checked</dd>
TEST_F( CRbDiagMonitorManager_UT, check_onSetControlDTC_map_has_nullptr )
{
   ara::com::InstanceIdentifier           l_handle( StringHasher::hash( ara::core::String( "id" ) ) );
   CRbDiagMonitorProxy::HandleType        h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   managerObj->m_monitors.emplace( "id", std::move( monitor ) );
   managerObj->onSetControlDTC( 0x01, 0x02 );
}

///<dt>Description</dt><dd>CRbDiagMonitorManager onSetControlDTC with previous control type ON success</dd>
///<dt>Expected result</dt><dd>onSetControlDTC call checked</dd>
TEST_F( CRbDiagMonitorManager_UT, check_onSetControlDTC_f_prevControlType_ON )
{
   managerObj->onSetControlDTC( 0x01, 0x01 );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CRbDiagMonitorManager_UT::check_onSetControlDTC_on_off
///     :id: TS_UT_CRbDiagMonitorManager_UT_check_onSetControlDTC_on_off
///     :status: accepted
///     :tests: SWS_DM_00540
///
///         CRbDiagMonitorManager onSetControlDTC success when switching from ON to OFF.
///
///     Test Steps
///     ----------
///
///     1. onSetControlDTC call checked
///
///         **Expected Result:**
///         onSetControlDTC is called
/// @endverbatim
TEST_F( CRbDiagMonitorManager_UT, check_onSetControlDTC_on_off )
{
   ara::com::InstanceIdentifier           l_handle( StringHasher::hash( ara::core::String( "id" ) ) );
   CRbDiagMonitorProxy::HandleType        h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   monitor = std::make_unique<CRbDiagMonitorWrapper>( h_handle, 0x001 );
   managerObj->m_monitors.emplace( "id", std::move( monitor ) );

   EXPECT_CALL( *managerObj->m_monitors.at( "id" ), handleControlDtcStatusChanged( _ ) ).Times( 1 );

   managerObj->onSetControlDTC( 0x02, 0x01 );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CRbDiagMonitorManager_UT::check_onSetControlDTC_on_off_map_has_nullptr
///     :id: TS_UT_CRbDiagMonitorManager_UT_check_onSetControlDTC_on_off_map_has_nullptr
///     :status: accepted
///     :tests: SWS_DM_00540
///
///         CRbDiagMonitorManager onSetControlDTC when switching from ON to OFF with map having nullptr
///
///     Test Steps
///     ----------
///
///     1. onSetControlDTC call with nullptr in map checked
///
///         **Expected Result:**
///         onSetControlDTC is called
/// @endverbatim
TEST_F( CRbDiagMonitorManager_UT, check_onSetControlDTC_on_off_map_has_nullptr )
{
   ara::com::InstanceIdentifier           l_handle( StringHasher::hash( ara::core::String( "id" ) ) );
   CRbDiagMonitorProxy::HandleType        h_handle( l_handle );
   std::unique_ptr<CRbDiagMonitorWrapper> monitor;

   managerObj->m_monitors.emplace( "id", std::move( monitor ) );
   managerObj->onSetControlDTC( 0x02, 0x01 );
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
