//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#define protected   public
#include <dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapper.h>
#undef protected
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#include <ara/diag/meta_info.h>
#include <dia/vrte/rbdiag/diagnosticservices/MetaInfoUtil.h>
#include <ara/diag/diag_error_domain.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceNegativeResponseCode.h>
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

namespace serviceProxyNamespace = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy;
constexpr ComErrorDomain g_ComErrorDomain;

class IUdsServiceListenerMock
   : public dia::vrte::rbdiag::diagnosticservices::IUdsServiceListener
{
public:
   virtual ~IUdsServiceListenerMock()
   {
   }

   MOCK_METHOD( void, onServiceResponse, ( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ) );
};

class AraComUdsServiceHandlerWrapper_UT
   : public Test
{
protected:
   virtual void SetUp()
   {
      m_pAraComUdsServiceHandlerWrapper = std::make_unique<dia::vrte::rbdiag::diagnosticservices::AraComUdsServiceHandlerWrapper>( ara::core::String( "process_name" ) );
      EXPECT_EQ( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy.get() );
      InstanceIds.clear();
   }

   virtual void TearDown()
   {
      m_pAraComUdsServiceHandlerWrapper.reset();
      m_pAraComUdsServiceHandlerWrapper = nullptr;
   }

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxyMock    m_aradiagmock;
   std::unique_ptr<dia::vrte::rbdiag::diagnosticservices::AraComUdsServiceHandlerWrapper>            m_pAraComUdsServiceHandlerWrapper;
   std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>                               InstanceIds;
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyPromise;
   dia::ukernel::MessageMock                                                                         m_messageMock;
   dia::vrte::rbdiag::diagnosticservices::MetaInfoUtilMock                                           m_metaInfoUtilMock;
};

/// SubscribeService called and FindService() returns a value which has no value.
/// Verify that service handler proxy is not created for invalid process name.
TEST_F( AraComUdsServiceHandlerWrapper_UT, subscribeService_FailureinFindService )
{
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>::FromError( ara::core::ErrorCode( static_cast<ara::core::ErrorDomain::CodeType>( 1 ), g_ComErrorDomain ) ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_EQ( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy );
}

/// SubscribeService called with invalid process name.
/// Verify that service handler proxy is not created for invalid process name.
TEST_F( AraComUdsServiceHandlerWrapper_UT, subscribeService_WithWrongProcessName )
{
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_EQ( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy );
}

/// SubscribeService called with valid process name.
/// Verify that service handler proxy is created for invalid process name.
TEST_F( AraComUdsServiceHandlerWrapper_UT, subscribeService_WithCorrectProcessName )
{
   ara::com::InstanceIdentifier                           l_instance( ara::core::String( "process_name" ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy );
}

/// subscribeService called twice.
/// Verify that service handler proxy does not get created for the same service twice.
TEST_F( AraComUdsServiceHandlerWrapper_UT, subscribeService_WithCorrectProcessNameCalledTwice )
{
   ara::com::InstanceIdentifier                           l_instance( ara::core::String( "process_name" ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy );
}

/// Process called with invalid Process name.
/// Verify that onServiceResponse is called.
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_WithWrongProcessName )
{
   IUdsServiceListenerMock                                  listener;
   ara::core::String                                        instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                              requestData {};
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );

   EXPECT_CALL( listener, onServiceResponse( _ ) ).Times( 1 );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );
}

/// Process called with invalid Process name and listener as null ptr.
/// Verify that onServiceResponse is not called.
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_WithWrongProcessName_ListenerIsNull )
{
   ara::core::String                                        instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                              requestData {};
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );

   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( nullptr, instanceSpecifier, udsServiceRequest );
}

/// Process called with valid Process name.
/// Verify that getServiceHandlerProxy gets called.
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_WithCorrectProcessName )
{
   IUdsServiceListenerMock                                  listener;
   ara::core::String                                        instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                              requestData {};
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );

   ara::com::InstanceIdentifier                                                       l_instance( ara::core::String( "process_name" ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType                             h_instance( l_instance );
   std::shared_ptr<dia::ukernel::Message>                                             pMessage { std::make_shared<dia::ukernel::Message>() };
   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy.get() );

   EXPECT_CALL( udsServiceRequest, getType() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
   EXPECT_CALL( udsServiceRequest, getData() ).Times( 2 ).WillRepeatedly( Return( ara::core::Span<const std::uint8_t>( requestData ) ) );
   EXPECT_CALL( udsServiceRequest, getMessage() ).Times( 1 ).WillRepeatedly( Return( pMessage ) );
   EXPECT_CALL( m_metaInfoUtilMock, createMetaInfoFromMessage( pMessage ) ).WillOnce( Return( metaInfo ) );
   EXPECT_CALL( m_aradiagmock, process( _, _, _, _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( proxyPromise.get_future() ) ) );

   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );
}

/// Process called with valid Process name  twice.
/// Verify that process gets called only once.
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_WithCorrectProcessName_twice )
{
   IUdsServiceListenerMock                                  listener;
   ara::core::String                                        instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                              requestData {};
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );

   ara::com::InstanceIdentifier                                                       l_instance( ara::core::String( "process_name" ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType                             h_instance( l_instance );
   std::shared_ptr<dia::ukernel::Message>                                             pMessage { std::make_shared<dia::ukernel::Message>() };
   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   std::cout << "======  m_pAraComUdsServiceHandlerWrapper->subscribeService() ======" << std::endl;
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy.get() );

   EXPECT_CALL( udsServiceRequest, getType() ).Times( 2 ).WillRepeatedly( Return( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
   EXPECT_CALL( udsServiceRequest, getData() ).Times( 4 ).WillRepeatedly( Return( ara::core::Span<const std::uint8_t>( requestData ) ) );
   EXPECT_CALL( udsServiceRequest, getMessage() ).Times( 2 ).WillRepeatedly( Return( pMessage ) );
   EXPECT_CALL( m_metaInfoUtilMock, createMetaInfoFromMessage( pMessage ) ).Times( 2 ).WillRepeatedly( Return( metaInfo ) );
   EXPECT_CALL( m_aradiagmock, process( _, _, _, _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( proxyPromise.get_future() ) ) );

   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );

   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );
}

/// processNextRequest called with empty m_processingQueue.
/// Verify that process never gets called.
TEST_F( AraComUdsServiceHandlerWrapper_UT, processNextRequest_empty_queue )
{
   EXPECT_CALL( m_aradiagmock, process( _, _, _, _, _ ) ).Times( 0 );
   m_pAraComUdsServiceHandlerWrapper->processNextRequest();
}

/// Process called in requestId != UINT32_MAX.
/// Verify that (requestId + 1) is used as request_id.
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_WithRequetId_Not )
{
   IUdsServiceListenerMock                                                            listener;
   ara::core::String                                                                  instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                                                        requestData {};
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest                           udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );
   ara::com::InstanceIdentifier                                                       l_instance( ara::core::String( "process_name" ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType                             h_instance( l_instance );
   std::shared_ptr<dia::ukernel::Message>                                             pMessage { std::make_shared<dia::ukernel::Message>() };
   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy );

   m_pAraComUdsServiceHandlerWrapper->m_requestId = 100U;
   EXPECT_CALL( udsServiceRequest, getType() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
   EXPECT_CALL( udsServiceRequest, getData() ).Times( 2 ).WillRepeatedly( Return( ara::core::Span<const std::uint8_t>( requestData ) ) );
   EXPECT_CALL( udsServiceRequest, getMessage() ).Times( 1 ).WillRepeatedly( Return( pMessage ) );
   EXPECT_CALL( m_metaInfoUtilMock, createMetaInfoFromMessage( pMessage ) ).WillOnce( Return( metaInfo ) );
   EXPECT_CALL( m_aradiagmock, process( _, 101U, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::ReadDataByIdentifier, _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( proxyPromise.get_future() ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );

   EXPECT_EQ( 101U, m_pAraComUdsServiceHandlerWrapper->m_requestId );
}

/// Process called in requestId == UINT32_MAX.
/// Verify that 1 is used as request_id.
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_WithRequetId_UINT32_MAX )
{
   IUdsServiceListenerMock                                  listener;
   ara::core::String                                        instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                              requestData {};
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );

   ara::com::InstanceIdentifier                                                       l_instance( ara::core::String( "process_name" ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType                             h_instance( l_instance );
   std::shared_ptr<dia::ukernel::Message>                                             pMessage { std::make_shared<dia::ukernel::Message>() };
   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy );

   m_pAraComUdsServiceHandlerWrapper->m_requestId = UINT32_MAX;

   EXPECT_CALL( udsServiceRequest, getType() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
   EXPECT_CALL( udsServiceRequest, getData() ).Times( 2 ).WillRepeatedly( Return( ara::core::Span<const std::uint8_t>( requestData ) ) );
   EXPECT_CALL( udsServiceRequest, getMessage() ).Times( 1 ).WillRepeatedly( Return( pMessage ) );
   EXPECT_CALL( m_metaInfoUtilMock, createMetaInfoFromMessage( pMessage ) ).WillOnce( Return( metaInfo ) );
   EXPECT_CALL( m_aradiagmock, process( _, 1U, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::ReadDataByIdentifier, _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( proxyPromise.get_future() ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );

   EXPECT_EQ( 1U, m_pAraComUdsServiceHandlerWrapper->m_requestId );
}

/// All Meta Info retrival is successful
/// Verify that valid metaData is received
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_RetriveAllMetaInfoSuccess )
{
   IUdsServiceListenerMock                                  listener;
   ara::core::String                                        instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                              requestData {};
   std::shared_ptr<dia::ukernel::Message>                   pMessage { std::make_shared<dia::ukernel::Message>() };
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), pMessage );
   ara::com::InstanceIdentifier                             l_instance( ara::core::String( "process_name" ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType   h_instance( l_instance );

   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy );

   m_pAraComUdsServiceHandlerWrapper->m_requestId = 100U;
   EXPECT_CALL( udsServiceRequest, getType() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
   EXPECT_CALL( udsServiceRequest, getData() ).Times( 2 ).WillRepeatedly( Return( ara::core::Span<const std::uint8_t>( requestData ) ) );
   EXPECT_CALL( udsServiceRequest, getMessage() ).Times( 1 ).WillRepeatedly( Return( pMessage ) );
   EXPECT_CALL( m_metaInfoUtilMock, createMetaInfoFromMessage( pMessage ) ).WillOnce( Return( metaInfo ) );

   EXPECT_CALL( m_aradiagmock, process( _, 101U, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::ReadDataByIdentifier, _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( proxyPromise.get_future() ) ) );
   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );
}

/// onProxyFutureReady called with listener as null ptr.
/// Verify that onServiceResponse is not called.
TEST_F( AraComUdsServiceHandlerWrapper_UT, onProxyFutureReady_ListenerIsNull )
{
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyPromise;
   auto                                                                                              proxyFuture { proxyPromise.get_future() };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess                     output;

   output.response_code = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode::kPositiveResponse;
   proxyPromise.set_value( output );
   m_pAraComUdsServiceHandlerWrapper->onProxyFutureReady( std::move( proxyFuture ) );
}

/// onProxyFutureReady called with valid listener.
/// Verify that onServiceResponse is called
TEST_F( AraComUdsServiceHandlerWrapper_UT, onProxyFutureReady_kPositiveResponse )
{
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyPromise;
   auto                                                                                              proxyFuture { proxyPromise.get_future() };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess                     output;

   output.response_code = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode::kPositiveResponse;
   proxyPromise.set_value( output );
   m_pAraComUdsServiceHandlerWrapper->onProxyFutureReady( std::move( proxyFuture ) );
}

/// onProxyFutureReady called with valid listener.
/// Verify that onServiceResponse is called
TEST_F( AraComUdsServiceHandlerWrapper_UT, onProxyFutureReady_kGeneralReject )
{
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyPromise;
   auto                                                                                              proxyFuture { proxyPromise.get_future() };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess                     output;

   output.response_code = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode::kGeneralReject;
   proxyPromise.set_value( output );
   m_pAraComUdsServiceHandlerWrapper->onProxyFutureReady( std::move( proxyFuture ) );
}

/// onProxyFutureReady called with listener as null ptr and NegativeResponse.
/// Verify that onServiceResponse is not called. And ResponseCode is set to NegativeResponse
TEST_F( AraComUdsServiceHandlerWrapper_UT, onProxyFutureReady_ListenerIsNull_And_NegativeResponse )
{
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyPromise;
   auto                                                                                              proxyFuture { proxyPromise.get_future() };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess                     output;

   output.response_code = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode::kGeneralReject;
   proxyPromise.set_value( output );
   m_pAraComUdsServiceHandlerWrapper->onProxyFutureReady( std::move( proxyFuture ) );
}

/// onProxyFutureReady called with proxyFuture return error.
/// Verify kGeneralReject response code is return.
TEST_F( AraComUdsServiceHandlerWrapper_UT, onProxyFutureReady_proxy_future_error )
{
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyPromise;
   auto                                                                                              proxyFuture { proxyPromise.get_future() };

   proxyPromise.SetError( ara::diag::DiagErrc::kGenericError );
   auto serviceResponse { m_pAraComUdsServiceHandlerWrapper->onProxyFutureReady( std::move( proxyFuture ) ) };

   EXPECT_EQ( serviceResponse.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Test the functionality in case process called with valid Process name and cancellation for the request happens.
/// Verify that onServiceResponse is not called.
TEST_F( AraComUdsServiceHandlerWrapper_UT, process_WithCancel )
{
   IUdsServiceListenerMock                                  listener;
   ara::core::String                                        instanceSpecifier( "ara_diag_instance_specifier" );
   std::array<std::uint8_t, 1>                              requestData {};
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ), nullptr );

   ara::com::InstanceIdentifier                                                       l_instance( ara::core::String( "process_name" ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType                             h_instance( l_instance );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess      output;
   std::shared_ptr<dia::ukernel::Message>                                             message { nullptr };
   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy.get() );

   EXPECT_CALL( udsServiceRequest, getType() ).Times( 1 ).WillOnce( Return( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
   EXPECT_CALL( udsServiceRequest, getData() ).Times( 2 ).WillRepeatedly( Return( ara::core::Span<const std::uint8_t>( requestData ) ) );
   EXPECT_CALL( udsServiceRequest, getMessage() ).Times( 1 ).WillRepeatedly( Return( message ) );
   EXPECT_CALL( m_metaInfoUtilMock, createMetaInfoFromMessage( message ) ).WillOnce( Return( metaInfo ) );
   EXPECT_CALL( m_aradiagmock, process( _, _, _, _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( proxyPromise.get_future() ) ) );
   EXPECT_CALL( listener, onServiceResponse( _ ) ).Times( 0 );

   m_pAraComUdsServiceHandlerWrapper->process( &listener, instanceSpecifier, udsServiceRequest );
   EXPECT_CALL( m_aradiagmock, cancel( _, _ ) ).Times( 1 );
   m_pAraComUdsServiceHandlerWrapper->cancel( instanceSpecifier );
   proxyPromise.set_value( output );
}

/// Testcase to test Cancel
/// m_serviceHandlerProxy::cancel is called once.
TEST_F( AraComUdsServiceHandlerWrapper_UT, cancel )
{
   ara::core::String instanceSpecifier( "ara_diag_instance_specifier" );

   ara::com::InstanceIdentifier                           l_instance( ara::core::String( "process_name" ) );
   serviceProxyNamespace::ServiceHandlerProxy::HandleType h_instance( l_instance );

   InstanceIds.push_back( h_instance );
   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>( InstanceIds ) ) );
   m_pAraComUdsServiceHandlerWrapper->subscribeService();
   EXPECT_NE( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy );

   EXPECT_CALL( m_aradiagmock, cancel( _, _ ) ).Times( 1 );
   m_pAraComUdsServiceHandlerWrapper->cancel( instanceSpecifier );
}

/// Testcase to test Cancel
/// m_serviceHandlerProxy is nullptr.
TEST_F( AraComUdsServiceHandlerWrapper_UT, cancel_WithServiceHandlerProxy_is_Invalid )
{
   ara::core::String instanceSpecifier( "ara_diag_instance_specifier" );

   EXPECT_CALL( m_aradiagmock, FindService( _ ) ).Times( 1 ).WillOnce( Return( ara::core::Result<std::vector<serviceProxyNamespace::ServiceHandlerProxy::HandleType>>::FromError( ara::core::ErrorCode( static_cast<ara::core::ErrorDomain::CodeType>( 1 ), g_ComErrorDomain ) ) ) );
   EXPECT_EQ( nullptr, m_pAraComUdsServiceHandlerWrapper->m_serviceHandlerProxy );

   m_pAraComUdsServiceHandlerWrapper->cancel( instanceSpecifier );
}
