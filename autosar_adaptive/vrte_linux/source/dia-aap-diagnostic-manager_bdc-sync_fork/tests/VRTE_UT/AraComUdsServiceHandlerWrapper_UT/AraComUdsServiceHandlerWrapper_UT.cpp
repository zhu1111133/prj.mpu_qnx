//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#include "bosch/vrte/dia/rb_diag_common/StringHasher.h"
#define protected   public
#include <dia/vrteplugin/rbdiag/udsservices/AraComUdsServiceHandlerWrapper.h>
#undef protected
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::Matcher;
using ::testing::ByMove;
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
using namespace bosch::vrte::dia::rb_diag_common;
namespace serviceProxyNamespace = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy;
constexpr ComErrorDomain g_ComErrorDomain;

class IUdsServiceListenerMock
   : public dia::vrteplugin::rbdiag::udsservices::IUdsServiceListener
{
public:
   virtual ~IUdsServiceListenerMock()
   {
   }

   MOCK_METHOD1( onServiceResponse, void (bosch::vrte::dia::rb_diag_udsservices::ServiceResponse) );
};

class AraComUdsServiceHandlerWrapper_UT
   : public Test
{
protected:
   virtual void SetUp()
   {
      m_pAraComUdsServiceHandlerWrapper = std::make_unique<dia::vrteplugin::rbdiag::udsservices::AraComUdsServiceHandlerWrapper>( StringHasher::hash( ara::core::String( "process_name" ) ) );
      EXPECT_EQ( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy.get() );
      InstanceIds.clear();
   }

   virtual void TearDown()
   {
      m_pAraComUdsServiceHandlerWrapper.reset();
      m_pAraComUdsServiceHandlerWrapper = nullptr;
   }

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxyMock    m_aradiagmock;
   std::unique_ptr<dia::vrteplugin::rbdiag::udsservices::AraComUdsServiceHandlerWrapper>             m_pAraComUdsServiceHandlerWrapper;
   std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>                               InstanceIds;
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyPromise;
};

/// SubscribeService called and FindService() returns a value which has no value.
/// Verify that service handler proxy is not created for invalid process name.
TEST_F( AraComUdsServiceHandlerWrapper_UT, subscribeService_FailureinFindService )
{
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>::FromError( ara::core::ErrorCode( static_cast<ara::core::ErrorDomain::CodeType>( 1 ), g_ComErrorDomain ) ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_EQ( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy );
}

/// SubscribeService called with invalid process name.
/// Verify that service handler proxy is not created for invalid process name.
TEST_F( AraComUdsServiceHandlerWrapper_UT, subscribeService_WithWrongProcessName )
{
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_EQ( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy );
}

/// SubscribeService called with valid process name.
/// Verify that service handler proxy is created for invalid process name.
TEST_F( AraComUdsServiceHandlerWrapper_UT, subscribeService_WithCorrectProcessName )
{
   ara::com::InstanceIdentifier                           l_instance( StringHasher::hash( ara::core::String( "process_name" ) ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy );
}

/// subscribeService called twice.
/// Verify that service handler proxy does not get created for the same service twice.
TEST_F( AraComUdsServiceHandlerWrapper_UT, subscribeService_WithCorrectProcessNameCalledTwice )
{
   ara::com::InstanceIdentifier                           l_instance( StringHasher::hash( ara::core::String( "process_name" ) ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy );
}

/// Process called with invalid Process name.
/// Verify that onServiceResponse is called.
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_WithWrongProcessName )
{
   IUdsServiceListenerMock                                 listener;
   ara::core::String                                       instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                             requestData {};
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );

   EXPECT_CALL( listener, onServiceResponse( _ ) ).Times( 1 );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );
}

/// Process called with invalid Process name and listener as null ptr.
/// Verify that onServiceResponse is not called.
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_WithWrongProcessName_ListenerIsNull )
{
   ara::core::String                                       instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                             requestData {};
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );

   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( nullptr, instanceSpecifier, udsServiceRequest );
}

/// Process called with valid Process name.
/// Verify that getServiceHandlerProxy gets called.
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_WithCorrectProcessName )
{
   IUdsServiceListenerMock                                 listener;
   ara::core::String                                       instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                             requestData {};
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );

   ara::com::InstanceIdentifier                           l_instance( StringHasher::hash( ara::core::String( "process_name" ) ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy.get() );

   EXPECT_CALL( udsServiceRequest, getType() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
   EXPECT_CALL( udsServiceRequest, getData() ).Times( 2 ).WillRepeatedly( Return( ara::core::Span<const std::uint8_t>( requestData ) ) );
   EXPECT_CALL( m_aradiagmock, process( _, _, _, _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( proxyPromise.get_future() ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );
}

/// Process called in requestId != UINT32_MAX.
/// Verify that (requestId + 1) is used as request_id.
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_WithRequetId_Not )
{
   IUdsServiceListenerMock                                 listener;
   ara::core::String                                       instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                             requestData {};
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );
   ara::com::InstanceIdentifier                            l_instance( StringHasher::hash( ara::core::String( "process_name" ) ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType  h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy );

   m_pAraComUdsServiceHandlerWrapper->m_requestId = 100U;
   EXPECT_CALL( udsServiceRequest, getType() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
   EXPECT_CALL( udsServiceRequest, getData() ).Times( 2 ).WillRepeatedly( Return( ara::core::Span<const std::uint8_t>( requestData ) ) );
   EXPECT_CALL( m_aradiagmock, process( _, 101U, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::ReadDataByIdentifier, _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( proxyPromise.get_future() ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );

   EXPECT_EQ( 101U, m_pAraComUdsServiceHandlerWrapper->m_requestId );
}

/// Process called in requestId == UINT32_MAX.
/// Verify that 1 is used as request_id.
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_WithRequetId_UINT32_MAX )
{
   IUdsServiceListenerMock                                 listener;
   ara::core::String                                       instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                             requestData {};
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );

   ara::com::InstanceIdentifier                           l_instance( StringHasher::hash( ara::core::String( "process_name" ) ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy );

   m_pAraComUdsServiceHandlerWrapper->m_requestId = UINT32_MAX;

   EXPECT_CALL( udsServiceRequest, getType() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
   EXPECT_CALL( udsServiceRequest, getData() ).Times( 2 ).WillRepeatedly( Return( ara::core::Span<const std::uint8_t>( requestData ) ) );
   EXPECT_CALL( m_aradiagmock, process( _, 1U, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::ReadDataByIdentifier, _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( proxyPromise.get_future() ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );

   EXPECT_EQ( 1U, m_pAraComUdsServiceHandlerWrapper->m_requestId );
}

/// process called with f_message being nullptr
/// Verify that "0000" is returned as source address
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_MessagePtrNull )
{
   IUdsServiceListenerMock                                 listener;
   ara::core::String                                       instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                             requestData {};
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );
   ara::com::InstanceIdentifier                            l_instance( StringHasher::hash( ara::core::String( "process_name" ) ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType  h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy );

   m_pAraComUdsServiceHandlerWrapper->m_requestId = 100U;
   EXPECT_CALL( udsServiceRequest, getType() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
   EXPECT_CALL( udsServiceRequest, getData() ).Times( 2 ).WillRepeatedly( Return( ara::core::Span<const std::uint8_t>( requestData ) ) );
   EXPECT_CALL( udsServiceRequest, getMessage() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( m_aradiagmock, process( _, 101U, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::ReadDataByIdentifier, _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( proxyPromise.get_future() ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );
   EXPECT_EQ( std::string( m_aradiagmock.m_metaInfo.m_SA.begin(), m_aradiagmock.m_metaInfo.m_SA.end() ), "0000" );
}

/// The Tester Address retrival fails
/// Verify that "0000" is returned as source address
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_FailedToRetriveTesterAddress )
{
   IUdsServiceListenerMock                                 listener;
   ara::core::String                                       instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                             requestData {};
   std::shared_ptr<dia::ukernel::Message>                  pMessage { std::make_shared<dia::ukernel::Message>() };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), pMessage );
   ara::com::InstanceIdentifier                            l_instance( StringHasher::hash( ara::core::String( "process_name" ) ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType  h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy );

   m_pAraComUdsServiceHandlerWrapper->m_requestId = 100U;
   EXPECT_CALL( udsServiceRequest, getType() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
   EXPECT_CALL( udsServiceRequest, getData() ).Times( 2 ).WillRepeatedly( Return( ara::core::Span<const std::uint8_t>( requestData ) ) );
   EXPECT_CALL( udsServiceRequest, getMessage() ).Times( 1 ).WillRepeatedly( Return( pMessage ) );
   EXPECT_CALL( *pMessage, getPropertyUInt64( "TesterAddress", _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );
   EXPECT_CALL( m_aradiagmock, process( _, 101U, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::ReadDataByIdentifier, _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( proxyPromise.get_future() ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );
   EXPECT_EQ( std::string( m_aradiagmock.m_metaInfo.m_SA.begin(), m_aradiagmock.m_metaInfo.m_SA.end() ), "0000" );
}

/// The Tester Address retrival successful
/// Verify that the returned as source address is equal to set value
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_RetriveTesterAddressSuccess )
{
   IUdsServiceListenerMock                                 listener;
   ara::core::String                                       instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                             requestData {};
   std::shared_ptr<dia::ukernel::Message>                  pMessage { std::make_shared<dia::ukernel::Message>() };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), pMessage );
   ara::com::InstanceIdentifier                            l_instance( StringHasher::hash( ara::core::String( "process_name" ) ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType  h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy );

   m_pAraComUdsServiceHandlerWrapper->m_requestId = 100U;
   EXPECT_CALL( udsServiceRequest, getType() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
   EXPECT_CALL( udsServiceRequest, getData() ).Times( 2 ).WillRepeatedly( Return( ara::core::Span<const std::uint8_t>( requestData ) ) );
   EXPECT_CALL( udsServiceRequest, getMessage() ).Times( 1 ).WillRepeatedly( Return( pMessage ) );
   EXPECT_CALL( *pMessage, getPropertyUInt64( "TesterAddress", _ ) ).Times( 1 ).WillOnce( DoAll( SetArgReferee<1>( 0x07A7 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_aradiagmock, process( _, 101U, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::ReadDataByIdentifier, _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( proxyPromise.get_future() ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );
   EXPECT_EQ( std::string( m_aradiagmock.m_metaInfo.m_SA.begin(), m_aradiagmock.m_metaInfo.m_SA.end() ), "07A7" );
}

/// onProxyFutureReady called with listener as null ptr.
/// Verify that onServiceResponse is not called.
TEST_F( AraComUdsServiceHandlerWrapper_UT, onProxyFutureReady_ListenerIsNull )
{
   ara::core::Promise<void>                                                                          cancelPromise;
   auto                                                                                              cancelFuture { cancelPromise.get_future() };
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyPromise;
   auto                                                                                              proxyFuture { proxyPromise.get_future() };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess                     output;

   output.response_code = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode::kPositiveResponse;
   proxyPromise.set_value( output );
   m_pAraComUdsServiceHandlerWrapper->onProxyFutureReady( nullptr, cancelFuture, std::move( proxyFuture ) );
}

/// onProxyFutureReady called with valid listener.
/// Verify that onServiceResponse is called
TEST_F( AraComUdsServiceHandlerWrapper_UT, onProxyFutureReady )
{
   IUdsServiceListenerMock listener;

   EXPECT_CALL( listener, onServiceResponse( _ ) ).Times( 1 );
   ara::core::Promise<void>                                                                          cancelPromise;
   auto                                                                                              cancelFuture { cancelPromise.get_future() };
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyPromise;
   auto                                                                                              proxyFuture { proxyPromise.get_future() };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess                     output;

   output.response_code = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode::kPositiveResponse;
   proxyPromise.set_value( output );
   m_pAraComUdsServiceHandlerWrapper->onProxyFutureReady( &listener, cancelFuture, std::move( proxyFuture ) );
}

/// onProxyFutureReady called with listener as null ptr and NegativeResponse.
/// Verify that onServiceResponse is not called. And ResponseCode is set to NegativeResponse
TEST_F( AraComUdsServiceHandlerWrapper_UT, onProxyFutureReady_ListenerIsNull_And_NegativeResponse )
{
   ara::core::Promise<void>                                                                          cancelPromise;
   auto                                                                                              cancelFuture { cancelPromise.get_future() };
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyPromise;
   auto                                                                                              proxyFuture { proxyPromise.get_future() };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess                     output;

   output.response_code = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode::kGeneralReject;
   proxyPromise.set_value( output );
   m_pAraComUdsServiceHandlerWrapper->onProxyFutureReady( nullptr, cancelFuture, std::move( proxyFuture ) );
}

/// onProxyFutureReady called with valid listener after cancel. (cancelFuture has a value)
/// Verify that onServiceResponse is not called
TEST_F( AraComUdsServiceHandlerWrapper_UT, onProxyFutureReady_cancelFuture_is_ready )
{
   IUdsServiceListenerMock listener;

   EXPECT_CALL( listener, onServiceResponse( _ ) ).Times( 0 );
   ara::core::Promise<void>                                                                          cancelPromise;
   auto                                                                                              cancelFuture { cancelPromise.get_future() };
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyPromise;
   auto                                                                                              proxyFuture { proxyPromise.get_future() };

   cancelPromise.set_value();
   m_pAraComUdsServiceHandlerWrapper->onProxyFutureReady( &listener, cancelFuture, std::move( proxyFuture ) );
}

/// Testcase to test Cancel
/// serviceHandlerProxy::cancel is called once.
TEST_F( AraComUdsServiceHandlerWrapper_UT, cancel )
{
   ara::core::String instanceSpecifier( "ara_diag_instance_specifier" );

   ara::com::InstanceIdentifier                           l_instance( StringHasher::hash( ara::core::String( "process_name" ) ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy );

   EXPECT_CALL( m_aradiagmock, cancel( _, _ ) ).Times( 1 );
   m_pAraComUdsServiceHandlerWrapper->cancel( instanceSpecifier );
}

/// Testcase to test Cancel
/// serviceHandlerProxy is nullptr.
TEST_F( AraComUdsServiceHandlerWrapper_UT, cancel_WithServiceHandlerProxy_is_Invalid )
{
   ara::core::String instanceSpecifier( "ara_diag_instance_specifier" );

   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>::FromError( ara::core::ErrorCode( static_cast<ara::core::ErrorDomain::CodeType>( 1 ), g_ComErrorDomain ) ) ) );
   EXPECT_EQ( nullptr, m_pAraComUdsServiceHandlerWrapper->serviceHandlerProxy );

   m_pAraComUdsServiceHandlerWrapper->cancel( instanceSpecifier );
}
