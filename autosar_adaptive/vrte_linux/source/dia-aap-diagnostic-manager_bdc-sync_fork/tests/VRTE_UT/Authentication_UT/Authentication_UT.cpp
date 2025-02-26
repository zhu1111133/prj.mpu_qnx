//! @copyright 2023 ETAS GmbH. All rights reserved.

 #include "ara/core/future.h"
 #include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
 #define private   public
 #include <ara/diag/authentication.h>
 #undef private
 #include <ara/core/span.h>
 #include <ara/core/utility.h>
 #include <ara/diag/cancellation_handler.h>
 #include <ara/diag/diag_error_domain.h>
 #include <ara/diag/diag_uds_nrc_error_domain.h>
 #include <ara/diag/internal/AuthenticationImpl.h>
 #include <ara/diag/reentrancy.h>
 #include <AbstractUdsServiceSkeletonFactoryMock.h>
 #include <gmock/gmock.h>
 #include <gtest/gtest.h>
 #include <IUdsServiceSkeletonMock.h>

 #include <tuple>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

/// Mock implementation of Authentication interface
class AuthenticationMock
   : public ara::diag::Authentication
{
public:

   AuthenticationMock( const ara::core::InstanceSpecifier& specifier )
      : Authentication( specifier )
   {
   }

   virtual ~AuthenticationMock()
   {
   }

   MOCK_METHOD5( VerifyCertificateUnidirectionalMock, ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>>( ara::core::Byte, ara::core::Span<const ara::core::Byte>, ara::core::Span<const ara::core::Byte>, const ara::diag::MetaInfo&, ara::diag::CancellationHandler && ) );

   MOCK_METHOD5( VerifyCertificateBidirectionalMock, ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>>( ara::core::Byte, ara::core::Span<const ara::core::Byte>, ara::core::Span<const ara::core::Byte>, const ara::diag::MetaInfo&, ara::diag::CancellationHandler && ) );

   MOCK_METHOD4( VerifyOwnershipMock, ara::core::Result<ara::core::Span<ara::core::Byte>>( ara::core::Span<const ara::core::Byte>, ara::core::Span<const ara::core::Byte>, const ara::diag::MetaInfo&, ara::diag::CancellationHandler && ) );

   MOCK_METHOD3( TransmitCertificateMock, ara::core::Result<void>( ara::core::Span<const ara::core::Byte>,
                                                                   const ara::diag::MetaInfo&,
                                                                   ara::diag::CancellationHandler && ) );

   ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                ara::core::Span<ara::core::Byte>>> VerifyCertificateUnidirectional( ara::core::Byte                        CommunicationConfiguration,
                                                                                                    ara::core::Span<const ara::core::Byte> ClientCertificate,
                                                                                                    ara::core::Span<const ara::core::Byte> ClientChallenge,
                                                                                                    const ara::diag::MetaInfo&             metaInfo,
                                                                                                    ara::diag::CancellationHandler         cancellationHandler )
   {
      return VerifyCertificateUnidirectionalMock( CommunicationConfiguration, ClientCertificate, ClientChallenge, metaInfo, std::move( cancellationHandler ) );
   }

   ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                ara::core::Span<ara::core::Byte>,
                                ara::core::Span<ara::core::Byte>,
                                ara::core::Span<ara::core::Byte>>> VerifyCertificateBidirectional( ara::core::Byte                        CommunicationConfiguration,
                                                                                                   ara::core::Span<const ara::core::Byte> ClientCertificate,
                                                                                                   ara::core::Span<const ara::core::Byte> ClientChallenge,
                                                                                                   const ara::diag::MetaInfo&             metaInfo,
                                                                                                   ara::diag::CancellationHandler         cancellationHandler )
   {
      return VerifyCertificateBidirectionalMock( CommunicationConfiguration, ClientCertificate, ClientChallenge, metaInfo, std::move( cancellationHandler ) );
   }

   ara::core::Result<ara::core::Span<ara::core::Byte>> VerifyOwnership( ara::core::Span<const ara::core::Byte> ClientPOWN,
                                                                        ara::core::Span<const ara::core::Byte> ClientEphemeralPublicKey,
                                                                        const ara::diag::MetaInfo&             metaInfo,
                                                                        ara::diag::CancellationHandler         cancellationHandler )
   {
      return VerifyOwnershipMock( ClientPOWN, ClientEphemeralPublicKey, metaInfo, std::move( cancellationHandler ) );
   }

   ara::core::Result<void> TransmitCertificate( ara::core::Span<const ara::core::Byte> CertificateData,
                                                const ara::diag::MetaInfo&             metaInfo,
                                                ara::diag::CancellationHandler         cancellationHandler )
   {
      return TransmitCertificateMock( CertificateData, metaInfo, std::move( cancellationHandler ) );
   }
};

/// @brief: Test fixture for tests
class Authentication_UT
   : public ::testing::Test
{
public:
   virtual ~Authentication_UT()
   {
   }

   virtual void SetUp()
   {
      m_udsSkeletonMock = std::make_shared<IUdsServiceSkeletonMock>();
   }

   virtual void TearDown()
   {
   }

   AbstractUdsServiceSkeletonFactoryMock&   m_skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/Authentication" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> m_udsSkeletonMock { nullptr };
};

/// @brief Test fixture for testing VerifyCertificateUnidirectional subfunction with parameters
class Authentication_VerifyCertificateUnidirectional_UT
   : public Authentication_UT,
     public ::testing::WithParamInterface<std::vector<uint8_t>>
{
};

/// @brief Test fixture for testing VerifyCertificateBidirectional subfunction with parameters
class Authentication_VerifyCertificateBidirectional_UT
   : public Authentication_UT,
     public ::testing::WithParamInterface<std::vector<uint8_t>>
{
};

/// @brief Test fixture for testing VerifyOwnership subfunction with parameters
class Authentication_VerifyOwnership_UT
   : public Authentication_UT,
     public ::testing::WithParamInterface<std::vector<uint8_t>>
{
};

/// @brief Test fixture for testing TransmitCertificate subfunction with parameters
class Authentication_TransmitCertificate_UT
   : public Authentication_UT,
     public ::testing::WithParamInterface<std::vector<uint8_t>>
{
};

/// Verify that class method AraComUdsServiceSkeletonFactory::getSkeleton() is called
TEST_F( Authentication_UT, Authentication_And_Authentication_constructor )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) ).Times( 1 ).WillOnce( Return( m_udsSkeletonMock ) );

   AuthenticationMock authenticationMock( instSpec );
}

/// Verify that interface is offered and unoffered on calling the Offer and StopOffer methods
TEST_F( Authentication_UT, Authentication_Offer_Start_Stop )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );

   AuthenticationMock authenticationMock( instSpec );

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( *m_udsSkeletonMock, stopOffer() ).Times( 1 );
   authenticationMock.Offer();
   authenticationMock.StopOffer();
}

/// Verify that a generic error  is received if interface for Authentication not offered
TEST_F( Authentication_UT, Authentication_Implprocess_noOffe_Authentication )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x01 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that an NRC 0x10 is received if the UdsServiceRequestType is not Authentication
TEST_F( Authentication_UT, Authentication_implProcess_InvalidRequestType )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier;
   ara::core::Vector<uint8_t>                                                   data { 0x01 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that an NRC 0x10 is received if an unsupported subfunction is received
TEST_F( Authentication_UT, Authentication_implProcess_invalidSubfunction )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x05 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that NRC 0x13 is returned if the payload length is not correct for verifyCertificateUnidirectional subfunction
TEST_P( Authentication_VerifyCertificateUnidirectional_UT, VerifyCertificateUnidirectional_invalidPayloadLength )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                           authenticationMock( instSpec );
   uint32_t                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                   data         = GetParam();

   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

INSTANTIATE_TEST_CASE_P(
   VerifyCertificateUnidirectional_invalidPayloadLength_Set,
   Authentication_VerifyCertificateUnidirectional_UT,
   testing::Values( std::vector<uint8_t>{ 0x29, 0x01, 0xBB, 0x00, 0x25, 0x05, 0x00, 0x01, 0x0A },
                    std::vector<uint8_t>{ 0x29, 0x01 },
                    std::vector<uint8_t>{ 0x29, 0x01, 0xBB, 0x00, 0x01, 0x05, 0x00, 0x02 } ) );

/// Verify that a positive response is received with correct length encodings for VerifyCertificateUnidirectional request with no challengeClient
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_emptyChallenge_positiveResponse )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x01, 0xBB, 0x00, 0x01, 0x05, 0x00, 0x00 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<ara::core::Byte> challengeServer { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };

   ara::core::Vector<ara::core::Byte> ephemeralKeyServer { ara::core::Byte( 0x10 ), ara::core::Byte( 0x11 ), ara::core::Byte( 0x12 ), ara::core::Byte( 0x13 ), ara::core::Byte( 0x14 ) };
   auto                               ephemeralKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralKeyServer.data(), ephemeralKeyServer.size() ) };
   auto                               returnTuple { std::make_tuple( challengeServerSpan, ephemeralKeyServerSpan ) };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( [&returnTuple](ara::core::Byte arg0, ara::core::Span<const ara::core::Byte> arg1, ara::core::Span<const ara::core::Byte> arg2, const ara::diag::MetaInfo& arg3, ara::diag::CancellationHandler arg4)
   {
      EXPECT_EQ( arg0, ara::core::Byte( 0XBB ) );
      EXPECT_EQ( arg1.size(), 1 );
      EXPECT_EQ( arg1[0], ara::core::Byte( 0x05 ) );
      EXPECT_EQ( arg2.size(), 0 );
      static_cast<void>( arg3 );
      static_cast<void>( arg4 );

      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( result.Value().getResponseData().size(), 15 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x11, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x05, 0x10, 0x11, 0x12, 0x13, 0x14 };

   ASSERT_EQ( result.Value().getResponseData(), expectedPositiveResponse );
}

/// Verify that a positive response is received with correct length encodings for VerifyCertificateUnidirectional request
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_positiveResponse )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x01, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<ara::core::Byte> challengeServer { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };

   ara::core::Vector<ara::core::Byte> ephemeralKeyServer { ara::core::Byte( 0x10 ), ara::core::Byte( 0x11 ), ara::core::Byte( 0x12 ), ara::core::Byte( 0x13 ), ara::core::Byte( 0x14 ) };
   auto                               ephemeralKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralKeyServer.data(), ephemeralKeyServer.size() ) };
   auto                               returnTuple { std::make_tuple( challengeServerSpan, ephemeralKeyServerSpan ) };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( [&returnTuple](ara::core::Byte arg0, ara::core::Span<const ara::core::Byte> arg1, ara::core::Span<const ara::core::Byte> arg2, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
   {
      EXPECT_EQ( arg0, ara::core::Byte( 0xAB ) );
      EXPECT_EQ( arg1.size(), 0x04 );
      EXPECT_EQ( arg2.size(), 0x03 );

      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( result.Value().getResponseData().size(), 15 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x11, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x05, 0x10, 0x11, 0x12, 0x13, 0x14 };

   ASSERT_EQ( result.Value().getResponseData(), expectedPositiveResponse );
}

/// Verify that a positive response is received with correct length encodings for VerifyCertificateUnidirectional request if the application does not sends an ephemeralKeyServer
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_positiveResponse_noEphemeralPublicKeyServer )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x01, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Vector<ara::core::Byte>                                           challengeServer { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                                                                         challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };
   ara::core::Vector<ara::core::Byte>                                           ephemeralKeyServer {};
   auto                                                                         ephemeralKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralKeyServer.data(), ephemeralKeyServer.size() ) };
   auto                                                                         returnTuple { std::make_tuple( challengeServerSpan, ephemeralKeyServerSpan ) };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );
   authenticationMock.Offer();
   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( result.Value().getResponseData().size(), 10 );
   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x11, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x00 };

   ASSERT_EQ( result.Value().getResponseData(), expectedPositiveResponse );
}

/// Verify that a negative response is received for VerifyCertificateUnidirectional request if the application does not sends an empty challengeServer
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_positiveResponse_noChallengeServer )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x01, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Vector<ara::core::Byte>                                           challengeServer {};
   auto                                                                         challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };
   ara::core::Vector<ara::core::Byte>                                           ephemeralKeyServer {};
   auto                                                                         ephemeralKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralKeyServer.data(), ephemeralKeyServer.size() ) };
   auto                                                                         returnTuple { std::make_tuple( challengeServerSpan, ephemeralKeyServerSpan ) };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );
   authenticationMock.Offer();
   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that the NRC sent by application is received by tester if it is allowed for the method
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_applicationError )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x01, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( []()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.SetError( ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidCertificateRevoked );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );
   authenticationMock.Offer();
   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kCertificateVerificationFailedInvalidCertificateRevoked );
}

/// Verify that the NRC 0x10 is received by tester if application sends an error from an incorrect error domain
TEST_F( Authentication_UT, VerifyCertificateUnidirectional_applicationError_wrongErrorDomain )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x01, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyCertificateUnidirectionalMock ).WillOnce( []()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> verifyCertificateUnidirectionalResponsePromise;
      verifyCertificateUnidirectionalResponsePromise.SetError( ara::diag::DiagErrc::kRejected );

      return verifyCertificateUnidirectionalResponsePromise.get_future();
   } );
   authenticationMock.Offer();
   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that a positive response is received with correct length encodings for VerifyCertificateBidirectional request
TEST_F( Authentication_UT, VerifyCertificateBidirectional_positiveResponse )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x02, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<ara::core::Byte> challengeServer { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };

   ara::core::Vector<ara::core::Byte> certificateServer { ara::core::Byte( 0x10 ), ara::core::Byte( 0x11 ), ara::core::Byte( 0x12 ), ara::core::Byte( 0x13 ), ara::core::Byte( 0x14 ) };
   auto                               certificateServerSpan { ara::core::Span<ara::core::Byte>( certificateServer.data(), certificateServer.size() ) };

   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer { ara::core::Byte( 0x18 ), ara::core::Byte( 0x19 ), ara::core::Byte( 0x20 ), ara::core::Byte( 0x21 ), ara::core::Byte( 0x22 ) };
   auto                               proofOfOwnershipServerSpan { ara::core::Span<ara::core::Byte>( proofOfOwnershipServer.data(), proofOfOwnershipServer.size() ) };


   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer { ara::core::Byte( 0x26 ), ara::core::Byte( 0x27 ), ara::core::Byte( 0x28 ), ara::core::Byte( 0x29 ), ara::core::Byte( 0x30 ) };
   auto                               ephemeralPublicKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() ) };


   auto returnTuple { std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan ) };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>>> verifyCertificateBidirectionalResponsePromise;

      verifyCertificateBidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateBidirectionalResponsePromise.get_future();
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( result.Value().getResponseData().size(), 29 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x11, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x05, 0x10, 0x11, 0x12, 0x13, 0x14, 0x00, 0x05, 0x18, 0x19, 0x20, 0x21, 0x22, 0x00, 0x05, 0x26, 0x27, 0x28, 0x29, 0x30 };

   ASSERT_EQ( result.Value().getResponseData(), expectedPositiveResponse );
}

/// Verify that a positive response is received with correct length encodings for VerifyCertificateBidirectional request with no ephemeralPublicKeyServer
TEST_F( Authentication_UT, VerifyCertificateBidirectional_positiveResponseNoEphemeralPublicKeyServer )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x02, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<ara::core::Byte> challengeServer { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };

   ara::core::Vector<ara::core::Byte> certificateServer { ara::core::Byte( 0x10 ), ara::core::Byte( 0x11 ), ara::core::Byte( 0x12 ), ara::core::Byte( 0x13 ), ara::core::Byte( 0x14 ) };
   auto                               certificateServerSpan { ara::core::Span<ara::core::Byte>( certificateServer.data(), certificateServer.size() ) };

   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer { ara::core::Byte( 0x18 ), ara::core::Byte( 0x19 ), ara::core::Byte( 0x20 ), ara::core::Byte( 0x21 ), ara::core::Byte( 0x22 ) };
   auto                               proofOfOwnershipServerSpan { ara::core::Span<ara::core::Byte>( proofOfOwnershipServer.data(), proofOfOwnershipServer.size() ) };


   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer {};
   auto                               ephemeralPublicKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() ) };


   auto returnTuple { std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan ) };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>>> verifyCertificateBidirectionalResponsePromise;

      verifyCertificateBidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateBidirectionalResponsePromise.get_future();
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( result.Value().getResponseData().size(), 24 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x11, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x05, 0x10, 0x11, 0x12, 0x13, 0x14, 0x00, 0x05, 0x18, 0x19, 0x20, 0x21, 0x22, 0x00, 0x00 };

   ASSERT_EQ( result.Value().getResponseData(), expectedPositiveResponse );
}

/// Verify that the NRC sent by application is received by tester if it is allowed for the method
TEST_F( Authentication_UT, VerifyCertificateBidirectional_applicationError )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x02, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( []()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>>> verifyCertificateBidirectionalResponsePromise;

      verifyCertificateBidirectionalResponsePromise.SetError( ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidChainOfTrust );

      return verifyCertificateBidirectionalResponsePromise.get_future();
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kCertificateVerificationFailedInvalidChainOfTrust );
}

/// Verify that the NRC 0x10 is received by tester if application sends an error from an incorrect error domain
TEST_F( Authentication_UT, VerifyCertificateBidirectional_applicationError_wrongErrorDomain )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x02, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( []()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>>> verifyCertificateBidirectionalResponsePromise;

      verifyCertificateBidirectionalResponsePromise.SetError( ara::diag::DiagErrc::kRejected );

      return verifyCertificateBidirectionalResponsePromise.get_future();
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that the NRC 0x10 is received by tester if application sends an empty response for mandatory parameters
TEST_F( Authentication_UT, VerifyCertificateBidirectional_emptyReturnValue )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x02, 0xAB, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<ara::core::Byte> challengeServer {};
   auto                               challengeServerSpan { ara::core::Span<ara::core::Byte>( challengeServer.data(), challengeServer.size() ) };

   ara::core::Vector<ara::core::Byte> certificateServer {};
   auto                               certificateServerSpan { ara::core::Span<ara::core::Byte>( certificateServer.data(), certificateServer.size() ) };

   ara::core::Vector<ara::core::Byte> proofOfOwnershipServer {};
   auto                               proofOfOwnershipServerSpan { ara::core::Span<ara::core::Byte>( proofOfOwnershipServer.data(), proofOfOwnershipServer.size() ) };


   ara::core::Vector<ara::core::Byte> ephemeralPublicKeyServer {};
   auto                               ephemeralPublicKeyServerSpan { ara::core::Span<ara::core::Byte>( ephemeralPublicKeyServer.data(), ephemeralPublicKeyServer.size() ) };


   auto returnTuple { std::make_tuple( challengeServerSpan, certificateServerSpan, proofOfOwnershipServerSpan, ephemeralPublicKeyServerSpan ) };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyCertificateBidirectionalMock ).WillOnce( [&returnTuple]()
   {
      ara::core::Promise<std::tuple<ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>,
                                    ara::core::Span<ara::core::Byte>>> verifyCertificateBidirectionalResponsePromise;

      verifyCertificateBidirectionalResponsePromise.set_value( returnTuple );

      return verifyCertificateBidirectionalResponsePromise.get_future();
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Test that incorrect payload length for VerifyCertificateBidirectional gives an NRC 0x13.
TEST_P( Authentication_VerifyCertificateBidirectional_UT, VerifyCertificateBidirectional_IncorrectPayloadLength )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data         = GetParam();
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

INSTANTIATE_TEST_CASE_P(
   VerifyCertificateBidirectional_IncorrectPayloadLength_Set,
   Authentication_VerifyCertificateBidirectional_UT,
   testing::Values( std::vector<uint8_t>{ 0x29, 0x02, 0xBB, 0x00, 0x01, 0xFF, 0x00, 0x01 },
                    std::vector<uint8_t>{ 0x29, 0x02, 0xBB, 0x00, 0x03, 0xFF, 0x00, 0x01, 0xDD },
                    std::vector<uint8_t>{ 0x29, 0x02, 0xBB, 0x00, 0x01, 0x05, 0x00, 0x02, 0x00, 0x55, 0x23 } ) );

/// Verify that a positive response is received for ProofOfOwnership subfunction if the payload length is correct
TEST_F( Authentication_UT, VerifyOwnership_positiveResponse )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x03, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<ara::core::Byte> sessionKeyInfo { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               sessionKeyInfoSpan { ara::core::Span<ara::core::Byte>( sessionKeyInfo.data(), sessionKeyInfo.size() ) };


   auto returnValue { ara::core::Result<ara::core::Span<ara::core::Byte>>( sessionKeyInfoSpan ) };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyOwnershipMock ).WillOnce( [&returnValue]()
   {
      return returnValue;
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( result.Value().getResponseData().size(), 8 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x12, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05 };

   ASSERT_EQ( result.Value().getResponseData(), expectedPositiveResponse );
}

/// Verify that a positive response is received for ProofOfOwnership subfunction if the payload length is correct
TEST_F( Authentication_UT, VerifyOwnership_positiveResponse_noEphemeralPublicKeyClient )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x03, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<ara::core::Byte> sessionKeyInfo { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               sessionKeyInfoSpan { ara::core::Span<ara::core::Byte>( sessionKeyInfo.data(), sessionKeyInfo.size() ) };


   auto returnValue { ara::core::Result<ara::core::Span<ara::core::Byte>>( sessionKeyInfoSpan ) };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyOwnershipMock ).WillOnce( [&returnValue]()
   {
      return returnValue;
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( result.Value().getResponseData().size(), 8 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x12, 0x00, 0x05, 0x01, 0x02, 0x03, 0x04, 0x05 };

   ASSERT_EQ( result.Value().getResponseData(), expectedPositiveResponse );
}

/// Verify that a negative response (0x13) is received for ProofOfOwnership subfunction if the payload length is incorrect
TEST_P( Authentication_VerifyOwnership_UT, VerifyOwnership_IncorrectPayloadLength )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data         = GetParam();
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<ara::core::Byte> sessionKeyInfo { ara::core::Byte( 0x01 ), ara::core::Byte( 0x02 ), ara::core::Byte( 0x03 ), ara::core::Byte( 0x04 ), ara::core::Byte( 0x05 ) };
   auto                               sessionKeyInfoSpan { ara::core::Span<ara::core::Byte>( sessionKeyInfo.data(), sessionKeyInfo.size() ) };


   auto returnValue { ara::core::Result<ara::core::Span<ara::core::Byte>>( sessionKeyInfoSpan ) };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

INSTANTIATE_TEST_CASE_P(
   VerifyOwnership_IncorrectPayloadLength_Set,
   Authentication_VerifyOwnership_UT,
   testing::Values( std::vector<uint8_t>{ 0x29, 0x03, 0x00, 0x01, 0xFF, 0x00 },
                    std::vector<uint8_t>{ 0x29, 0x03, 0x00, 0x03, 0xFF, 0x00, 0x01, 0xDD },
                    std::vector<uint8_t>{ 0x29, 0x03, 0x00, 0x03, 0x05, 0x00, 0x02, 0x00, 0x05, 0x23 } ) );

/// Verify that a negative response is received for ProofOfOwnership subfunction if application raises an error
TEST_F( Authentication_UT, VerifyOwnership_applicationError )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x03, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyOwnershipMock ).WillOnce( [] ( ) -> ara::core::Result<ara::core::Span<ara::core::Byte>>
   {
      return ara::core::Result<ara::core::Span<ara::core::Byte>>::FromError( ara::diag::DiagUdsNrcErrc::kCertificateVerificationFailedInvalidContent );
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kCertificateVerificationFailedInvalidContent );
}

/// Verify that a negative response NRC 0x10 is received for ProofOfOwnership subfunction if application raises an error from wrong error domain
TEST_F( Authentication_UT, VerifyOwnership_applicationError_wrongErrorDomain )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x03, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04, 0x00, 0x03, 0x11, 0x22, 0x33 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, VerifyOwnershipMock ).WillOnce( [] ( ) -> ara::core::Result<ara::core::Span<ara::core::Byte>>
   {
      return ara::core::Result<ara::core::Span<ara::core::Byte>>::FromError( ara::diag::DiagErrc::kRejected );
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Verify that a positive response is received with correct length encodings for TransmitCertificate request
TEST_F( Authentication_UT, transmitCertificate_positiveResponse )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x04, 0xAB, 0xCD, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   auto returnValue = ara::core::Result<void>();

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, TransmitCertificateMock ).WillOnce( [&returnValue]()
   {
      return returnValue;
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( result.Value().getResponseData().size(), 1 );

   ara::core::Vector<uint8_t> expectedPositiveResponse { 0x13 };

   ASSERT_EQ( result.Value().getResponseData(), expectedPositiveResponse );
}

/// Verify that a negative response 0x13 is received for TransmitCertificate request if the length of the payload is incorrect
TEST_P( Authentication_TransmitCertificate_UT, transmitCertificate_incorrectPayloadLength )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data         = GetParam();
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   auto returnValue = ara::core::Result<void>();

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

INSTANTIATE_TEST_CASE_P(
   transmitCertificate_incorrectPayloadLength_Set,
   Authentication_TransmitCertificate_UT,
   testing::Values( std::vector<uint8_t>{ 0x29, 0x04, 0x0a, 0x0b, 0x01, 0xFF },
                    std::vector<uint8_t>{ 0x29, 0x04, 0x0a, 0x0b, 0x00, 0x03, 0xFF, 0x00 } ) );

/// Verify that a negative response is received for TransmitCertificate subfunction if application raises an error
TEST_F( Authentication_UT, transmitCertificate_applicationError )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   AuthenticationMock                                                           authenticationMock( instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication;
   ara::core::Vector<uint8_t>                                                   data { 0x29, 0x04, 0xAB, 0xCD, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   auto returnValue = ara::core::Result<void>();

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( authenticationMock, TransmitCertificateMock ).WillOnce( [&returnValue]()
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagUdsNrcErrc::kOwnershipVerificationFailed );
   } );

   authenticationMock.Offer();

   auto future = authenticationMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kOwnershipVerificationFailed );
}
