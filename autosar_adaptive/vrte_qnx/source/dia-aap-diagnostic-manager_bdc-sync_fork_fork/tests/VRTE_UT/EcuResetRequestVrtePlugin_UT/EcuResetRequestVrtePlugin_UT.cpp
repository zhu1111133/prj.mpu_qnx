//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>


using ::testing::_;
using ::testing::Return;
using ::testing::Test;

#define private   public
#include <dia/vrteplugin/rbdiag/udsservices/EcuResetRequest.h>
#undef private

#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
#include <dia/vrte/rbdiag/diagnosticservices/UdsServiceRequest.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/ecuresethandler_proxy.h>
#include <dia/vrte/rbdiag/diagnosticservices/MetaInfoUtilMock.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>

#include <dia_EcuResetManager.h>
#include <memory>
#include <ara/core/promise.h>
#include <ara/core/span.h>

using namespace bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler;
using namespace bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy;
using OutputprocessReset = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset;


MATCHER_P( SpanEqual, other, "" )
{
   return std::equal( other.begin(), other.end(), arg.begin(), arg.end() );
}


namespace dia {

namespace ecureset {

EcuResetManager* EcuResetManager::m_ecuResetManager { nullptr };
EcuResetManager* getInstanceOfEcuResetManager()
{
   return EcuResetManager::getInstance();
}

} // namespace ecureset

} // namespace dia

class EcuResetRequestVrtePlugin_UT
   : public Test
{
public:
   virtual ~EcuResetRequestVrtePlugin_UT()
   {
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
      m_ecuResetRequest.reset();
   }

   EcuResetHandlerProxyMock                                               m_ecuResetHandlerProxyMock;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock     m_araComProxyFactoryMock;
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest> m_ecuResetRequest;
   const std::string                                                      m_resetName { "Hard" };
   uint8_t                                                                m_resetType = 0x01;
   ::com::ServiceHandle                                                   m_serviceHandle { ara::com::InstanceIdentifier( "1" ) };


   ara::core::InstanceSpecifier proxy_instance { "rb_dm/rb_dm_RootSwComponent/dia_vrteplugin_rbdiag_udsservices/rEcuResetHandler__" + m_resetName };
};

/// Test EcuResetRequest Constructor
/// constructor success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_constructor )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( proxy_instance ) ).WillOnce( Return( m_serviceHandle ) );
   EXPECT_CALL( m_ecuResetHandlerProxyMock, constructor( m_serviceHandle ) ).Times( 1 );
   m_ecuResetRequest = std::make_shared<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>( m_resetName, m_resetType );
   ASSERT_NE( m_ecuResetRequest, nullptr );
}

/// Test EcuResetRequest activate()
/// activate() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_activate )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( proxy_instance ) ).WillOnce( Return( m_serviceHandle ) );
   EXPECT_CALL( m_ecuResetHandlerProxyMock, constructor( m_serviceHandle ) ).Times( 1 );
   m_ecuResetRequest = std::make_shared<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>( m_resetName, m_resetType );
   ASSERT_EQ( m_ecuResetRequest->activate(), dia::DIA_SUCCESS );
}
/// Test EcuResetRequest deactivate()
/// deactivate() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_deactivate )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( proxy_instance ) ).WillOnce( Return( m_serviceHandle ) );
   EXPECT_CALL( m_ecuResetHandlerProxyMock, constructor( m_serviceHandle ) ).Times( 1 );
   m_ecuResetRequest = std::make_shared<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>( m_resetName, m_resetType );
   ASSERT_EQ( m_ecuResetRequest->deactivate(), dia::DIA_SUCCESS );
}

/// Test EcuResetRequest vFsmPreProcessReset()
/// vFsmPreProcessReset() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_vFsmPreProcessReset )
{
   void*                                                        prg { nullptr };
   const auto                                                   pMessage { std::make_shared<dia::ukernel::Message>() };
   dia::vrte::rbdiag::diagnosticservices::MetaInfoUtilMock      metaInfoUtilMock;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock  udsServiceRequestMock;
   OutputprocessReset                                           outputProcessReset { ::UDSNegativeResponseCode::kPositiveResponse };
   ara::core::Promise<OutputprocessReset, ara::core::ErrorCode> promise;

   promise.set_value( outputProcessReset );
   ara::core::Future<OutputprocessReset, ara::core::ErrorCode> proxyFuture = promise.get_future();

   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( proxy_instance ) ).WillOnce( Return( m_serviceHandle ) );
   EXPECT_CALL( m_ecuResetHandlerProxyMock, constructor( m_serviceHandle ) ).Times( 1 );
   m_ecuResetRequest = std::make_shared<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>( m_resetName, m_resetType );
   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

   EXPECT_CALL( m_ecuResetHandlerProxyMock, processReset( 0x00, UdsServiceRequestType::EcuResetRequest, m_resetType, _ ) ).Times( 1 ).WillOnce( Return( testing::ByMove( ( std::move( proxyFuture ) ) ) ) );
   std::array<std::uint8_t, 1>   requestData { m_resetType };
   ara::core::Span<std::uint8_t> spanResetType { requestData };

   EXPECT_CALL( udsServiceRequestMock, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest, SpanEqual( spanResetType ), ::testing::IsNull() ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequestMock, getMessage() ).WillOnce( Return( pMessage ) );
   EXPECT_CALL( metaInfoUtilMock, createMetaInfoFromMessage( ::testing::NotNull() ) ).WillOnce( Return( metaInfo ) );
   EXPECT_CALL( *m_ecuResetRequest, acceptEvent( dia::ecureset::dia_EcuResetImmediateFSM::evPreProcessingDone, ::testing::IsNull(), dia::DIA_E_NO_ERROR ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   m_ecuResetRequest->vFsmPreProcessReset( prg );
}

/// Test EcuResetRequest vFsmPreProcessReset()
/// vFsmPreProcessReset() success with negative response
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_vFsmPreProcessReset_NegativeResponse )
{
   void*                                                                              prg { nullptr };
   const auto                                                                         pMessage { std::make_shared<dia::ukernel::Message>() };
   dia::vrte::rbdiag::diagnosticservices::MetaInfoUtilMock                            metaInfoUtilMock;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock                        udsServiceRequestMock;
   OutputprocessReset                                                                 outputProcessReset { ::UDSNegativeResponseCode::kConditionsNotCorrect };
   ara::core::Promise<OutputprocessReset, ara::core::ErrorCode>                       promise;
   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

   promise.set_value( outputProcessReset );
   ara::core::Future<OutputprocessReset, ara::core::ErrorCode> proxyFuture = promise.get_future();


   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( proxy_instance ) ).WillOnce( Return( m_serviceHandle ) );
   EXPECT_CALL( m_ecuResetHandlerProxyMock, constructor( m_serviceHandle ) ).Times( 1 );
   m_ecuResetRequest = std::make_shared<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>( m_resetName, m_resetType );

   EXPECT_CALL( m_ecuResetHandlerProxyMock, processReset( 0x00, UdsServiceRequestType::EcuResetRequest, m_resetType, _ ) ).Times( 1 ).WillOnce( Return( testing::ByMove( ( std::move( proxyFuture ) ) ) ) );
   std::array<std::uint8_t, 1>   requestData { m_resetType };
   ara::core::Span<std::uint8_t> spanResetType { requestData };

   EXPECT_CALL( udsServiceRequestMock, getMessage() ).WillOnce( Return( pMessage ) );
   EXPECT_CALL( *m_ecuResetRequest, acceptEvent( dia::ecureset::dia_EcuResetImmediateFSM::evPreProcessingFailed, ::testing::IsNull(), dia::DIA_E_CONDITIONS_NOT_CORRECT ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( udsServiceRequestMock, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest, SpanEqual( spanResetType ), ::testing::IsNull() ) ).Times( 1 );
   EXPECT_CALL( metaInfoUtilMock, createMetaInfoFromMessage( ::testing::NotNull() ) ).WillOnce( Return( metaInfo ) );
   m_ecuResetRequest->vFsmPreProcessReset( prg );
}

/// Test EcuResetRequest vFsmProcessReset()
/// vFsmProcessReset() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_vFsmProcessReset )
{
   void*                                                        prg { nullptr };
   const auto                                                   pMessage { std::make_shared<dia::ukernel::Message>() };
   dia::vrte::rbdiag::diagnosticservices::MetaInfoUtilMock      metaInfoUtilMock;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock  udsServiceRequestMock;
   OutputprocessReset                                           outputProcessReset { ::UDSNegativeResponseCode::kPositiveResponse };
   ara::core::Promise<OutputprocessReset, ara::core::ErrorCode> promise;

   promise.set_value( outputProcessReset );
   ara::core::Future<OutputprocessReset, ara::core::ErrorCode> proxyFuture = promise.get_future();

   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( proxy_instance ) ).WillOnce( Return( m_serviceHandle ) );
   EXPECT_CALL( m_ecuResetHandlerProxyMock, constructor( m_serviceHandle ) ).Times( 1 );
   m_ecuResetRequest = std::make_shared<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>( m_resetName, m_resetType );


   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

   EXPECT_CALL( m_ecuResetHandlerProxyMock, processReset( 0x00, UdsServiceRequestType::ExecuteReset, m_resetType, _ ) ).Times( 1 ).WillOnce( Return( testing::ByMove( ( std::move( proxyFuture ) ) ) ) );
   std::array<std::uint8_t, 1>   requestData { m_resetType };
   ara::core::Span<std::uint8_t> spanResetType { requestData };

   EXPECT_CALL( udsServiceRequestMock, getMessage() ).WillOnce( Return( pMessage ) );
   EXPECT_CALL( *m_ecuResetRequest, acceptEvent( dia::ecureset::dia_EcuResetImmediateFSM::evProcessingDone, ::testing::IsNull(), dia::DIA_E_NO_ERROR ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( udsServiceRequestMock, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset, SpanEqual( spanResetType ), ::testing::IsNull() ) ).Times( 1 );
   EXPECT_CALL( metaInfoUtilMock, createMetaInfoFromMessage( ::testing::NotNull() ) ).WillOnce( Return( metaInfo ) );
   m_ecuResetRequest->vFsmProcessReset( prg );
}

/// Test EcuResetRequest vFsmProcessReset()
/// vFsmProcessReset() success with negative response
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_vFsmProcessReset_NegativeResponse )
{
   void*                                                        prg { nullptr };
   const auto                                                   pMessage { std::make_shared<dia::ukernel::Message>() };
   dia::vrte::rbdiag::diagnosticservices::MetaInfoUtilMock      metaInfoUtilMock;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock  udsServiceRequestMock;
   OutputprocessReset                                           outputProcessReset { bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode::kConditionsNotCorrect };
   ara::core::Promise<OutputprocessReset, ara::core::ErrorCode> promise;

   promise.set_value( outputProcessReset );
   ara::core::Future<OutputprocessReset, ara::core::ErrorCode> proxyFuture = promise.get_future();

   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( proxy_instance ) ).WillOnce( Return( m_serviceHandle ) );
   EXPECT_CALL( m_ecuResetHandlerProxyMock, constructor( m_serviceHandle ) ).Times( 1 );
   m_ecuResetRequest = std::make_shared<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>( m_resetName, m_resetType );

   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

   EXPECT_CALL( m_ecuResetHandlerProxyMock, processReset( 0x00, UdsServiceRequestType::ExecuteReset, m_resetType, _ ) ).Times( 1 ).WillOnce( Return( testing::ByMove( ( std::move( proxyFuture ) ) ) ) );
   std::array<std::uint8_t, 1>   requestData { m_resetType };
   ara::core::Span<std::uint8_t> spanResetType { requestData };

   EXPECT_CALL( udsServiceRequestMock, getMessage() ).WillOnce( Return( pMessage ) );
   EXPECT_CALL( *m_ecuResetRequest, acceptEvent( dia::ecureset::dia_EcuResetImmediateFSM::evProcessingFailed, testing::IsNull(), dia::DIA_E_CONDITIONS_NOT_CORRECT ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( udsServiceRequestMock, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset, SpanEqual( spanResetType ), ::testing::IsNull() ) ).Times( 1 );
   EXPECT_CALL( metaInfoUtilMock, createMetaInfoFromMessage( ::testing::NotNull() ) ).WillOnce( Return( metaInfo ) );
   m_ecuResetRequest->vFsmProcessReset( prg );
}

/// Test EcuResetRequest vFsmProcessReset()
/// vFsmProcessReset() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_vFsmProcessReset_InvalidOutputProcessReset )
{
   void*                                                        prg { nullptr };
   const auto                                                   pMessage { std::make_shared<dia::ukernel::Message>() };
   dia::vrte::rbdiag::diagnosticservices::MetaInfoUtilMock      metaInfoUtilMock;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock  udsServiceRequestMock;
   ara::core::Promise<OutputprocessReset, ara::core::ErrorCode> promise;

   promise.SetError( ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported );

   ara::core::Future<OutputprocessReset, ara::core::ErrorCode> proxyFuture = promise.get_future();

   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( proxy_instance ) ).WillOnce( Return( m_serviceHandle ) );
   EXPECT_CALL( m_ecuResetHandlerProxyMock, constructor( m_serviceHandle ) ).Times( 1 );
   m_ecuResetRequest = std::make_shared<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>( m_resetName, m_resetType );


   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

   EXPECT_CALL( m_ecuResetHandlerProxyMock, processReset( 0x00, UdsServiceRequestType::ExecuteReset, m_resetType, _ ) ).Times( 1 ).WillOnce( Return( testing::ByMove( ( std::move( proxyFuture ) ) ) ) );
   std::array<std::uint8_t, 1>   requestData { m_resetType };
   ara::core::Span<std::uint8_t> spanResetType { requestData };

   EXPECT_CALL( udsServiceRequestMock, getMessage() ).WillOnce( Return( pMessage ) );
   EXPECT_CALL( *m_ecuResetRequest, acceptEvent( dia::ecureset::dia_EcuResetImmediateFSM::evProcessingFailed, ::testing::IsNull(), dia::DIA_E_GENERAL_REJECT ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( udsServiceRequestMock, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset, SpanEqual( spanResetType ), ::testing::IsNull() ) ).Times( 1 );
   EXPECT_CALL( metaInfoUtilMock, createMetaInfoFromMessage( ::testing::NotNull() ) ).WillOnce( Return( metaInfo ) );
   m_ecuResetRequest->vFsmProcessReset( prg );
}

/// Test EcuResetRequest::getRequestId() behavior when incremented past UINT32_MAX.
/// While C++ mandates wrap-around to 0 on overflow, this test ensures we restart from 0x01.
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_getRequestId_UINT32_MAX )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( proxy_instance ) ).WillOnce( Return( m_serviceHandle ) );
   EXPECT_CALL( m_ecuResetHandlerProxyMock, constructor( m_serviceHandle ) ).Times( 1 );
   m_ecuResetRequest = std::make_shared<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>( m_resetName, m_resetType );

   m_ecuResetRequest->m_requestId = UINT32_MAX - 1;

   auto res = m_ecuResetRequest->getRequestId(); // atomic increment +1 to UINT32_MAX

   ASSERT_EQ( res, UINT32_MAX );

   res = m_ecuResetRequest->getRequestId(); // on overflow, reset to 0 normally but we start from 0x01
   ASSERT_EQ( res, 1 );
}

/// Test EcuResetRequest::getRequestId() behavior starting from the first call.
/// The first two calls should return 0 and 2, respectively, followed by strictly increasing values.
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_getRequestId_atomic_increment )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( proxy_instance ) ).WillOnce( Return( m_serviceHandle ) );
   EXPECT_CALL( m_ecuResetHandlerProxyMock, constructor( m_serviceHandle ) ).Times( 1 );
   m_ecuResetRequest = std::make_shared<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>( m_resetName, m_resetType );

   auto res = m_ecuResetRequest->getRequestId();

   ASSERT_EQ( res, 0 );
   res = m_ecuResetRequest->getRequestId();
   ASSERT_EQ( res, 2 );                     // untill here Increasing Monotonic Function

   res = m_ecuResetRequest->getRequestId(); // from this point Strictly Increasing Monotonic Function untill UINT32_MAX
   ASSERT_EQ( res, 3 );
}

/// Test EcuResetRequest vFsmCancelProcessing()
/// vFsmCancelProcessing() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_vFsmCancelProcessing )
{
   void* prg { nullptr };

   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( proxy_instance ) ).WillOnce( Return( m_serviceHandle ) );
   EXPECT_CALL( m_ecuResetHandlerProxyMock, constructor( m_serviceHandle ) ).Times( 1 );
   m_ecuResetRequest = std::make_shared<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>( m_resetName, m_resetType );

   EXPECT_CALL( m_ecuResetHandlerProxyMock, cancelReset( _ ) ).Times( 1 );
   EXPECT_CALL( *m_ecuResetRequest, acceptEvent( _, _, _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   m_ecuResetRequest->vFsmCancelProcessing( prg );
}
