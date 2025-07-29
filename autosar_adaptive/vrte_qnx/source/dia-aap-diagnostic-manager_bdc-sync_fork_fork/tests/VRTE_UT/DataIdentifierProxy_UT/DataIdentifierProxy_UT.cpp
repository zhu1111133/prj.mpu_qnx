//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceHandlerWrapperMock.h>
#include <dia/vrte/rbdiag/diagnosticservices/DataIdentifierProxy.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <ara/core/promise.h>
#include <memory>
#include <dia_Message.h>

using ::testing::Return;
using ::testing::Test;
using ::testing::_;
using ::testing::ByMove;

class DataIdentifierProxy_UT
   : public ::testing::Test
{
public:
   virtual void SetUp()
   {
      m_mockServiceHandlerWrapper_sp = std::make_shared<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock>();
      m_minimumRespLength            = 0;
      m_maximumRespLength            = 10;
   }

   virtual void TearDown()
   {
   }

   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> m_mockServiceHandlerWrapper_sp;
   ara::core::String                                                                   m_instSpecifier { "isp" };
   std::uint32_t                                                                       m_minimumRespLength;
   std::uint32_t                                                                       m_maximumRespLength;
};

/// Create DataIdentifierProxy instance and invoke read method with proxy being nullptr.
/// Verify that general reject is returned.
TEST_F( DataIdentifierProxy_UT, DataIdentifierProxy_read_proxy_null )
{
   const auto                                                 message { std::make_shared<dia::ukernel::Message>() };
   dia::vrte::rbdiag::diagnosticservices::DidConfig           dataHandler { 0xf190, m_minimumRespLength, m_maximumRespLength };
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierProxy dataIdProxy { dataHandler, std::move( nullptr ), std::move( m_instSpecifier ) };
   auto                                                       responseFuture = dataIdProxy.read( message );

   ASSERT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject, responseFuture.get().getResponseCode() );
}

/// Create DataIdentifierProxy instance and invoke read method for successful case.
/// Verify that general reject is returned.
TEST_F( DataIdentifierProxy_UT, DataIdentifierProxy_read_success )
{
   const auto                                                                 message { std::make_shared<dia::ukernel::Message>() };
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> servicePromise {};
   dia::vrte::rbdiag::diagnosticservices::DidConfig                           dataHandler { 0xf190, m_minimumRespLength, m_maximumRespLength };
   auto                                                                       mockWarapper = m_mockServiceHandlerWrapper_sp;
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierProxy                 dataIdProxy { dataHandler, std::move( mockWarapper ), std::move( m_instSpecifier ) };

   EXPECT_CALL( *m_mockServiceHandlerWrapper_sp.get(), process( _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( servicePromise.get_future() ) ) );

   auto responseFuture = dataIdProxy.read( message );

   servicePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse{ bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject } );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject, responseFuture.get().getResponseCode() );
}

/// Test onResponseFutureReady when the m_maxRespLength is zero.
/// Verify that general reject is returned.
TEST_F( DataIdentifierProxy_UT, DataIdentifierProxy_onResponseFutureReady_m_maxRespLength_zero )
{
   m_maximumRespLength = 0;
   const auto                                                                 message { std::make_shared<dia::ukernel::Message>() };
   ara::core::Vector<uint8_t>                                                 data { 0x11, 0x00 };
   auto                                                                       mockWarapper = m_mockServiceHandlerWrapper_sp;
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> servicePromise {};
   dia::vrte::rbdiag::diagnosticservices::DidConfig                           dataHandler { 0xf190, m_minimumRespLength, m_maximumRespLength };
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierProxy                 dataIdProxy { dataHandler, std::move( mockWarapper ), std::move( m_instSpecifier ) };

   EXPECT_CALL( *m_mockServiceHandlerWrapper_sp.get(), process( _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( servicePromise.get_future() ) ) );
   auto responseFuture = dataIdProxy.read( message );

   servicePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse{ std::move( data ) } );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject, responseFuture.get().getResponseCode() );
}

/// Test onResponseFutureReady when the payload length is less than m_minRespLength.
/// Verify general reject is returned.
TEST_F( DataIdentifierProxy_UT, DataIdentifierProxy_onResponseFutureReady_payload_less_than_m_minRespLength )
{
   m_minimumRespLength = 3;
   m_maximumRespLength = 10;
   const auto                                                                 message { std::make_shared<dia::ukernel::Message>() };
   ara::core::Vector<uint8_t>                                                 data { 0x11, 0x00 };
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> servicePromise {};
   dia::vrte::rbdiag::diagnosticservices::DidConfig                           dataHandler { 0xf190, m_minimumRespLength, m_maximumRespLength };
   auto                                                                       mockWarapper = m_mockServiceHandlerWrapper_sp;
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierProxy                 dataIdProxy { dataHandler, std::move( mockWarapper ), std::move( m_instSpecifier ) };

   EXPECT_CALL( *m_mockServiceHandlerWrapper_sp.get(), process( _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( servicePromise.get_future() ) ) );
   auto responseFuture = dataIdProxy.read( message );

   servicePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse{ std::move( data ) } );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject, responseFuture.get().getResponseCode() );
}

/// Test onResponseFutureReady when the payload length is greater than m_maxRespLength.
/// Verify that response too long is returned.
TEST_F( DataIdentifierProxy_UT, DataIdentifierProxy_onResponseFutureReady_payload_greater_than_m_maxRespLength )
{
   m_minimumRespLength = 0;
   m_maximumRespLength = 3;
   const auto                                                                 message { std::make_shared<dia::ukernel::Message>() };
   auto                                                                       mockWarapper = m_mockServiceHandlerWrapper_sp;
   ara::core::Vector<uint8_t>                                                 data { 0x11, 0x00, 0x12, 0x11 };
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> servicePromise {};
   dia::vrte::rbdiag::diagnosticservices::DidConfig                           dataHandler { 0xf190, m_minimumRespLength, m_maximumRespLength };
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierProxy                 dataIdProxy { dataHandler, std::move( mockWarapper ), std::move( m_instSpecifier ) };

   EXPECT_CALL( *m_mockServiceHandlerWrapper_sp.get(), process( _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( servicePromise.get_future() ) ) );
   auto responseFuture = dataIdProxy.read( message );

   servicePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse{ std::move( data ) } );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong, responseFuture.get().getResponseCode() );
}
/// Test onResponseFutureReady when the payload length is not equal to m_maxRespLength is case of FIXED size data element.
/// Verify that general reject is returned.
TEST_F( DataIdentifierProxy_UT, DataIdentifierProxy_onResponseFutureReady_payload_length_mismatch_fixed_size_data )
{
   m_minimumRespLength = 3;
   m_maximumRespLength = 3;
   const auto                                                                 message { std::make_shared<dia::ukernel::Message>() };
   ara::core::Vector<uint8_t>                                                 data { 0x11, 0x00, 0x11, 0x00 };
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> servicePromise {};
   auto                                                                       mockWarapper = m_mockServiceHandlerWrapper_sp;
   dia::vrte::rbdiag::diagnosticservices::DidConfig                           dataHandler { 0xf190, m_minimumRespLength, m_maximumRespLength };
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierProxy                 dataIdProxy { dataHandler, std::move( mockWarapper ), std::move( m_instSpecifier ) };

   EXPECT_CALL( *m_mockServiceHandlerWrapper_sp.get(), process( _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( servicePromise.get_future() ) ) );
   auto responseFuture = dataIdProxy.read( message );

   servicePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse{ std::move( data ) } );
   ASSERT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject, responseFuture.get().getResponseCode() );
}

/// Test onResponseFutureReady when all the checks on data elements pass.
/// Verify that data is returned.
TEST_F( DataIdentifierProxy_UT, DataIdentifierProxy_onResponseFutureReady_response_check_success )
{
   const auto                                                                 message { std::make_shared<dia::ukernel::Message>() };
   ara::core::Vector<uint8_t>                                                 data { 0x11, 0x00, 0x11, 0x00 };
   auto                                                                       dataCopy = data;
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> servicePromise {};
   auto                                                                       mockWarapper = m_mockServiceHandlerWrapper_sp;

   dia::vrte::rbdiag::diagnosticservices::DidConfig           dataHandler { 0xf190, m_minimumRespLength, m_maximumRespLength };
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierProxy dataIdProxy { dataHandler, std::move( mockWarapper ), std::move( m_instSpecifier ) };

   EXPECT_CALL( *m_mockServiceHandlerWrapper_sp.get(), process( _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( servicePromise.get_future() ) ) );
   auto responseFuture = dataIdProxy.read( message );

   servicePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse{ std::move( data ) } );
   auto result = responseFuture.get();

   ASSERT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, result.getResponseCode() );
   EXPECT_THAT( dataCopy, ::testing::ContainerEq( result.getResponseData() ) );
}

/// Test cancel method of DataIdentifierProxy.
/// Verify that cancel call is delegated to ara::com.
TEST_F( DataIdentifierProxy_UT, DataIdentifierProxy_cancel )
{
   dia::vrte::rbdiag::diagnosticservices::DidConfig           dataHandler { 0xf190, m_minimumRespLength, m_maximumRespLength };
   auto                                                       mockWarapper = m_mockServiceHandlerWrapper_sp;
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierProxy dataIdProxy { dataHandler, std::move( mockWarapper ), std::move( m_instSpecifier ) };

   EXPECT_CALL( *m_mockServiceHandlerWrapper_sp.get(), cancel( _ ) ).Times( 1 );
   dataIdProxy.cancel();
}

/// Test readWithPadding method when read returns negative response.
/// Verify that the response is filled with padding value.
TEST_F( DataIdentifierProxy_UT, DataIdentifierProxy_readWithPadding_negative_response_fill_padding )
{
   m_maximumRespLength = 3;
   ara::core::Vector<uint8_t>                                                 dataPad { 0xFF, 0xFF, 0xFF };
   const auto                                                                 message { std::make_shared<dia::ukernel::Message>() };
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> servicePromise {};
   dia::vrte::rbdiag::diagnosticservices::DidConfig                           dataHandler { 0xf190, m_minimumRespLength, m_maximumRespLength };
   auto                                                                       mockWarapper = m_mockServiceHandlerWrapper_sp;
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierProxy                 dataIdProxy { dataHandler, std::move( mockWarapper ), std::move( m_instSpecifier ) };

   EXPECT_CALL( *m_mockServiceHandlerWrapper_sp.get(), process( _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( servicePromise.get_future() ) ) );

   auto responseFuture = dataIdProxy.readWithPadding( message, 0xFF );

   servicePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse{ bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject } );

   EXPECT_THAT( dataPad, ::testing::ContainerEq( responseFuture.get().getResponseData() ) );
}

/// Test readWithPadding method when read returns positive response for varibale length data.
/// Verify that for the response shorter than maxRespLength, the remaining bytes are filled with padding.
TEST_F( DataIdentifierProxy_UT, DataIdentifierProxy_readWithPadding_variable_length_fill_padding )
{
   m_maximumRespLength = 5;
   ara::core::Vector<uint8_t>                                                 dataPad { 0x11, 0x12, 0x13, 0xFF, 0xFF };
   ara::core::Vector<uint8_t>                                                 data { 0x11, 0x12, 0x13 };
   const auto                                                                 message { std::make_shared<dia::ukernel::Message>() };
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> servicePromise {};
   dia::vrte::rbdiag::diagnosticservices::DidConfig                           dataHandler { 0xf190, m_minimumRespLength, m_maximumRespLength };
   auto                                                                       mockWarapper = m_mockServiceHandlerWrapper_sp;
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierProxy                 dataIdProxy { dataHandler, std::move( mockWarapper ), std::move( m_instSpecifier ) };

   EXPECT_CALL( *m_mockServiceHandlerWrapper_sp.get(), process( _, _ ) ).Times( 1 ).WillOnce( Return( ByMove( servicePromise.get_future() ) ) );

   auto responseFuture = dataIdProxy.readWithPadding( message, 0xFF );

   servicePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse{ std::move( data ) } );

   EXPECT_THAT( dataPad, ::testing::ContainerEq( responseFuture.get().getResponseData() ) );
}
