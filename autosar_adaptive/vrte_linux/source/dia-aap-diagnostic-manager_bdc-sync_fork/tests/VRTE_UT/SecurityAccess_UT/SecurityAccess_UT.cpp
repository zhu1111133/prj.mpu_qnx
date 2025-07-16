//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include "ara/core/future.h"
#include "ara/core/array.h"
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#define private   public
#include <ara/diag/security_access.h>
#undef private
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <ara/core/vector.h>

#include <ara/diag/diag_uds_nrc_error_domain.h>

#include "ara/diag/diag_error_domain.h"

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

#include <ara/diag/cancellation_handler.h>
#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactory.h>
#include <ara/diag/internal/SecurityAccessImpl.h>
#include <AbstractUdsServiceSkeletonFactoryMock.h>

using IUdsServiceHandler  = bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler;
using IUdsServiceSkeleton = bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton;

class IUdsServiceSkeletonMock
   : public bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton
{
public:
   IUdsServiceSkeletonMock()
   {
   }

   virtual ~IUdsServiceSkeletonMock()
   {
   }

   MOCK_METHOD2( registerHandler, void ( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, std::shared_ptr<IUdsServiceHandler> handler ) );
   MOCK_METHOD0( offer, void() );
   MOCK_METHOD0( stopOffer, void() );
};

/* Mock for SecurityAccess*/
class SecurityAccessMock
   : public ara::diag::SecurityAccess
{
public:
   ara::diag::KeyCompareResultType m_KeyResult;
   SecurityAccessMock( const ara::core::InstanceSpecifier& f_specifier,
                       ara::diag::KeyCompareResultType     f_keyResult = ara::diag::KeyCompareResultType::kKeyValid )
      : SecurityAccess{ f_specifier },
        m_KeyResult{ f_keyResult }
   {
   }

   virtual ~SecurityAccessMock()
   {
   }

   ara::core::Future<ara::core::Span<std::uint8_t>> GetSeed( ara::core::Span<const std::uint8_t> f_security_access_data_record, const ara::diag::MetaInfo&,
                                                             ara::diag::CancellationHandler f_cancellation_handler ) override
   {
      (void) f_cancellation_handler;

      m_securityAccessDataRecordSwc.clear();
      m_securityAccessDataRecordSwc.insert( m_securityAccessDataRecordSwc.begin(), f_security_access_data_record.begin(),
                                            f_security_access_data_record.end() );
      ara::core::Promise<ara::core::Span<std::uint8_t>> promise_getSeed;

      m_seedSwc = { static_cast<std::uint8_t>( 0xFF ), static_cast<std::uint8_t>( 0x00 ) }; // seed from the server
      ara::core::Span<std::uint8_t> getSeed_output( m_seedSwc.data(), m_seedSwc.size() );

      promise_getSeed.set_value( getSeed_output );

      return( promise_getSeed.get_future() );
   }

   ara::core::Future<ara::diag::KeyCompareResultType> CompareKey( ara::core::Span<const std::uint8_t> f_key, const ara::diag::MetaInfo&,
                                                                  ara::diag::CancellationHandler f_cancellation_handler ) override
   {
      (void) f_cancellation_handler;
      m_keySwc.clear();
      m_keySwc.insert( m_keySwc.begin(), f_key.begin(), f_key.end() );
      ara::core::Promise<ara::diag::KeyCompareResultType> promise_compareKey;

      m_compareKey_output = m_KeyResult;
      promise_compareKey.set_value( m_compareKey_output );

      return( promise_compareKey.get_future() );
   }

   ara::diag::KeyCompareResultType m_compareKey_output;
   ara::core::Vector<uint8_t>      m_securityAccessDataRecordSwc;
   ara::core::Vector<uint8_t>      m_keySwc;
   ara::core::Array<uint8_t, 2>    m_seedSwc;
};

/* Mock for SecurityAccess that returns an error*/
class SecurityAccessMockForSWCError
   : public ara::diag::SecurityAccess
{
public:
   SecurityAccessMockForSWCError( const ara::core::InstanceSpecifier& f_specifier )
      : SecurityAccess( f_specifier )
   {
   }

   virtual ~SecurityAccessMockForSWCError()
   {
   }

   ara::core::Future<ara::core::Span<std::uint8_t>> GetSeed( ara::core::Span<const std::uint8_t> f_security_access_data_record, const ara::diag::MetaInfo&,
                                                             ara::diag::CancellationHandler f_cancellation_handler ) override
   {
      (void) f_security_access_data_record;
      (void) f_cancellation_handler;

      ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise_getSeed;

      promise_getSeed.SetError( m_operationError );

      return( promise_getSeed.get_future() );
   }

   ara::core::Future<ara::diag::KeyCompareResultType> CompareKey( ara::core::Span<const std::uint8_t> f_key, const ara::diag::MetaInfo&,
                                                                  ara::diag::CancellationHandler f_cancellation_handler ) override
   {
      (void) f_key;
      (void) f_cancellation_handler;
      ara::core::Promise<ara::diag::KeyCompareResultType, ara::core::ErrorCode> promise_compareKey;

      promise_compareKey.SetError( m_operationError );

      return( promise_compareKey.get_future() );
   }

   ara::core::ErrorCode m_operationError { ara::diag::DiagUdsNrcErrc::kGeneralReject };
};

class SecurityAccess_UT
   : public Test
{
public:
   virtual ~SecurityAccess_UT()
   {
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }

   ara::core::InstanceSpecifier             m_instSpec { ara::core::StringView( "unknown" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> m_udsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };
   AbstractUdsServiceSkeletonFactoryMock&   m_skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();;
};

/// SecurityAccess::Impl_And_SecurityAccess_constructor
/// Check that class method AraComUdsServiceSkeletonFactory::getSkeleton() is called 2 times for GetSeed and CompareKey
TEST_F( SecurityAccess_UT, SecurityAccess_Impl_And_SecurityAccess_constructor )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );

   SecurityAccessMock securityAccessMock { m_instSpec };
}

/// SecurityAccess::Impl_Offer_Start_Stop
/// Check that object of type SecurityAccess::Impl offer() and StopOffer() methods are called 2 times each
TEST_F( SecurityAccess_UT, SecurityAccess_Impl_Offer_Start_Stop )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );

   SecurityAccessMock securityAccessMock { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   EXPECT_CALL( *m_udsSkeletonMock, stopOffer() ).Times( 2 );
   securityAccessMock.Offer();
   securityAccessMock.StopOffer();
}

/// SecurityAccess::Impl_Offer_StopOffer_Start_Stop_multiple_times
/// Check that AraUdsServiceHandler::offer() is called multiple times
TEST_F( SecurityAccess_UT, SecurityAccess_Impl_Offer_StopOffer_Start_Stop_multiple_times )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );

   SecurityAccessMock securityAccessMock { m_instSpec };

   /* expect called 2 times because we return imediately from ara::core::Result<void> AraUdsServiceHandler::offer( ) in case called multiple times*/
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   /* expect called 4 times because void  AraUdsServiceHandler::stopOffer( ) dont return imediately in case of multiple calls*/
   EXPECT_CALL( *m_udsSkeletonMock, stopOffer() ).Times( 4 );

   ara::core::Result<void> r1 = securityAccessMock.Offer();  /*ok AraUdsServiceHandler.cpp offer() is callled*/
   ara::core::Result<void> r2 = securityAccessMock.Offer();  /*error , due to 2 offer for same serv.*/

   ASSERT_EQ( r1.HasValue(), true );                         /*cant check for an error code since there is none set*/
   ASSERT_EQ( static_cast<ara::diag::DiagErrc>( r2.Error().Value() ), ara::diag::DiagErrc::kAlreadyOffered );

   securityAccessMock.StopOffer();  /*no way to check if if ( isOffered == false ) is entered for the second call since isOffered is internal var */
   securityAccessMock.StopOffer();
}

/// SecurityAccess_noOffer
/// Check that if we don't offer the service for GetSeed, CompareKey, we get an error，when trying to call them
TEST_F( SecurityAccess_UT, SecurityAccess_noOffer )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   SecurityAccessMock securityAccessMock { m_instSpec };

   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed };
   ara::core::Vector<uint8_t>                                                   data { 0x27, 0x01, 0xFF, 0x00 };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( securityAccessMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey;
   data         = { 0x27, 0x02, 0xC9, 0xA9 };
   ASSERT_EQ( securityAccessMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// SecurityAccess_Implprocess_Offer_InvalidRequestType
/// Check that we get an error when SecurityAccess::Impl::process() is called without GetSeed, CompareKey service id
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_Offer_InvalidRequestType )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   SecurityAccessMock securityAccessMock { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   securityAccessMock.Offer();

   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = (bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType) 0xFF; // invalid
   ara::core::Vector<uint8_t>                                                   data { 0x27, 0x01, 0xFF, 0x00 };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   auto future = securityAccessMock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// SecurityAccess_Implprocess_Offer_GetSeed
/// Check that GetSeed is succesfully called when all correct parameters are given
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_Offer_GetSeed )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   SecurityAccessMock securityAccessMock { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   securityAccessMock.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed };
   ara::core::Vector<uint8_t>                                                   data { 0x27, 0x01, 0xFF, 0x00 };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<std::uint8_t> responseData  = { 0xFF, 0x00 };
   auto                            processOutput = securityAccessMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
   EXPECT_TRUE( std::equal( request_data.begin() + 2, request_data.end(), securityAccessMock.m_securityAccessDataRecordSwc.begin(),
                            securityAccessMock.m_securityAccessDataRecordSwc.end() ) );
}

/// SecurityAccess_Implprocess_Offer_CompareKey
/// Check that CompareKey is succesfully called when all correct parameters are given
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_Offer_CompareKey )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   SecurityAccessMock securityAccessMock { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   securityAccessMock.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey };
   ara::core::Vector<uint8_t>                                                   data { 0x27, 0x02, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   auto processOutput = securityAccessMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_TRUE( std::equal( request_data.begin(), request_data.end(), securityAccessMock.m_keySwc.begin(),
                            securityAccessMock.m_keySwc.end() ) );
}

/// SecurityAccess_Implprocess_Offer_GetSeed_Error
/// Check that service GetSeed returns an error when the application returns an error
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_Offer_GetSeed_Error )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );

   SecurityAccessMockForSWCError securityAccessMockForSWCError { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   securityAccessMockForSWCError.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed };
   ara::core::Vector<uint8_t>                                                   data { 0x27, 0x01, 0xFF, 0x00, 0x00 };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( securityAccessMockForSWCError.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// SecurityAccess_Implprocess_Offer_GetSeed_Error
/// Check that service GetSeed returns an error when the application returns a different domain error
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_Offer_GetSeed_WrongDomain_Error )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );

   SecurityAccessMockForSWCError securityAccessMockForSWCError { m_instSpec };

   securityAccessMockForSWCError.m_operationError = ara::core::FutureErrorDomain::Errc::future_already_retrieved;

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   securityAccessMockForSWCError.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed };
   ara::core::Vector<uint8_t>                                                   data { 0x27, 0x01, 0xFF, 0x00, 0x00 };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( securityAccessMockForSWCError.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// SecurityAccess_Implprocess_Offer_CompareKey_Error
/// Check that service CompareKey returns an error when the application returns an error
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_Offer_CompareKey_Error )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   SecurityAccessMockForSWCError securityAccessMockForSWCError { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   securityAccessMockForSWCError.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey };
   ara::core::Vector<uint8_t>                                                   data { 0x27, 0x02, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( securityAccessMockForSWCError.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// SecurityAccess_Implprocess_Offer_CompareKey_Error
/// Check that service CompareKey returns an error when the application returns a different domain error
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_Offer_CompareKey_WrongDomain_Error )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );

   SecurityAccessMockForSWCError securityAccessMockForSWCError { m_instSpec };

   securityAccessMockForSWCError.m_operationError = ara::core::FutureErrorDomain::Errc::future_already_retrieved;

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   securityAccessMockForSWCError.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey };
   ara::core::Vector<uint8_t>                                                   data { 0x27, 0x02, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( securityAccessMockForSWCError.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// SecurityAccess_Implprocess_Offer_CompareKey
/// Check that CompareKey  fails for invalid key.
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_Offer_CompareKey_InvalidKey )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );

   SecurityAccessMock securityAccessMock { m_instSpec, ara::diag::KeyCompareResultType::kKeyInvalid };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   securityAccessMock.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey };
   ara::core::Vector<uint8_t>                                                   data { 0x27, 0x02, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   auto processOutput = securityAccessMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kInvalidKey );
   EXPECT_TRUE( std::equal( request_data.begin(), request_data.end(), securityAccessMock.m_keySwc.begin(),
                            securityAccessMock.m_keySwc.end() ) );
}

/// SecurityAccess_Implprocess_Cancel_With_Offer
/// Should increase code coverage
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_Cancel_With_Offer )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   SecurityAccessMock securityAccessMock { m_instSpec };
   uint32_t           request_id { 1U };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   securityAccessMock.Offer();

   securityAccessMock.m_impl->cancel( request_id );
}

/// SecurityAccess_Implprocess_Cancel_With_NoOffer
/// Should increase code coverage
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_Cancel_With_NoOffer )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   SecurityAccessMock securityAccessMock { m_instSpec };
   uint32_t           request_id { 1U };

   securityAccessMock.m_impl->cancel( request_id );
}
