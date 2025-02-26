//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include "ara/core/future.h"
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#define private   public
#include <ara/diag/generic_routine.h>
#undef private
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <AbstractUdsServiceSkeletonFactoryMock.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

#include <ara/diag/cancellation_handler.h>
#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactory.h>
#include <ara/diag/internal/GenericRoutineImpl.h>

using IUdsServiceHandler                = bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler;
using AbstractUdsServiceSkeletonFactory = bosch::vrte::dia::rb_diag_udsservices::AbstractUdsServiceSkeletonFactory;
using IUdsServiceSkeleton               = bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton;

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

// Mock for GenericRoutineMockForSWCError
class GenericRoutineMockForSWCError
   : public ara::diag::GenericRoutine
{
public:
   GenericRoutineMockForSWCError( const ara::core::InstanceSpecifier& f_specifier )
      : GenericRoutine( f_specifier )
   {
      m_output.responseData = { 0xFF, 0x00 };
   }

   virtual ~GenericRoutineMockForSWCError()
   {
   }

   ara::core::Future<OperationOutput> Start( std::uint16_t,
                                             ara::core::Span<const std::uint8_t>,
                                             const ara::diag::MetaInfo&,
                                             ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise_read;

      promise_read.SetError( m_operationError );

      return( promise_read.get_future() );
   }

   ara::core::Future<OperationOutput> Stop( std::uint16_t,
                                            ara::core::Span<const std::uint8_t>,
                                            const ara::diag::MetaInfo&,
                                            ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise_read;

      promise_read.SetError( m_operationError );

      return( promise_read.get_future() );
   }

   ara::core::Future<OperationOutput> RequestResults( std::uint16_t,
                                                      ara::core::Span<const std::uint8_t>,
                                                      const ara::diag::MetaInfo&,
                                                      ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise_read;

      promise_read.SetError( m_operationError );

      return( promise_read.get_future() );
   }

   ara::diag::GenericRoutine::OperationOutput m_output;
   ara::core::ErrorCode                       m_operationError { ara::diag::DiagUdsNrcErrc::kGeneralReject };
};

class GenericRoutineMock
   : public ara::diag::GenericRoutine
{
public:
   GenericRoutineMock( const ara::core::InstanceSpecifier& f_specifier )
      : GenericRoutine( f_specifier )
   {
      m_output.responseData = { 0xF0, 0x00 };
   }

   virtual ~GenericRoutineMock()
   {
   }

   ara::core::Future<OperationOutput> Start( std::uint16_t,
                                             ara::core::Span<const std::uint8_t>,
                                             const ara::diag::MetaInfo&,
                                             ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise_read { ara::core::Promise<ara::diag::GenericRoutine::OperationOutput>() };

      promise_read.set_value( m_output );

      return( promise_read.get_future() );
   }

   ara::core::Future<OperationOutput> Stop( std::uint16_t,
                                            ara::core::Span<const std::uint8_t>,
                                            const ara::diag::MetaInfo&,
                                            ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise_read { ara::core::Promise<ara::diag::GenericRoutine::OperationOutput>() };

      promise_read.set_value( m_output );

      return( promise_read.get_future() );
   }

   ara::core::Future<OperationOutput> RequestResults( std::uint16_t,
                                                      ara::core::Span<const std::uint8_t>,
                                                      const ara::diag::MetaInfo&,
                                                      ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise_read { ara::core::Promise<ara::diag::GenericRoutine::OperationOutput>() };

      promise_read.set_value( m_output );

      return( promise_read.get_future() );
   }

   ara::diag::GenericRoutine::OperationOutput m_output;
};

class GenericRoutine_UT
   : public Test
{
public:
   virtual ~GenericRoutine_UT()
   {
   }

   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }

   AbstractUdsServiceSkeletonFactoryMock& m_skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();;
};


/// GenericRoutine::Impl_And_GenericRoutine_constructor
/// Check that class method AraComUdsServiceSkeletonFactory::getSkeleton() is called 3 times for RoutineControl Start, Stop and RequestResult
TEST_F( GenericRoutine_UT, GenericRoutine_Impl_And_GenericRoutine_constructor )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMock genericRoutineMock { instSpec };
}

/// GenericRoutine_Offer_Start_Stop
/// Check that object of type GenericRoutine::Impl offer() and StopOffer() methods are called 3 times  for RoutineControl Start, Stop and RequestResult
TEST_F( GenericRoutine_UT, GenericRoutine_Offer_Start_Stop )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMock genericRoutineMock { instSpec };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   EXPECT_CALL( *iUdsSkeletonMock, stopOffer() ).Times( 3 );
   genericRoutineMock.Offer();
   genericRoutineMock.StopOffer();
}

/// GenericRoutine_Implprocess_noOffer
/// Check that if we dont offer the service for RoutineControl we get an error when trying to call them
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_noOffer )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMock                                                           genericRoutineMock { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart };
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0x01, 0x02, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( genericRoutineMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericRoutine_Implprocess_Offer_InvalidRequestType
/// Check that we get an error when GenericRoutine::Impl::process() is called without routine id
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Offer_InvalidRequestType )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMock                                                           genericRoutineMock { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { (bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType) 0xFF }; // invalid
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0x01, 0x02, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMock.Offer();
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> future { genericRoutineMock.m_impl->process( request_id, request_type, request_data, meta_info ) };

   ASSERT_EQ( future.is_ready(), true );
   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericRoutine_Implprocess_Offer_StartRoutine
/// Check that RoutineControl with subfunction as RoutineControlStart is succesfully called when all correct parameters are given
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Offer_StartRoutine )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMock                                                           genericRoutineMock { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart };
   ara::core::Vector<uint8_t>                                                   data { 0xF0, 0x00, 0xFF, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<std::uint8_t> responseData { 0xF0, 0x00 };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMock.Offer();
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse processOutput { genericRoutineMock.m_impl->process( request_id, request_type, request_data, meta_info ).get() };

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// GenericRoutine_Implprocess_Offer_StopRoutine
/// Check that RoutineControl with subfunction as RoutineControlStop is succesfully called when all correct parameters are given
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Offer_StopRoutine )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMock                                                           genericRoutineMock { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop };
   ara::core::Vector<uint8_t>                                                   data { 0xF0, 0x00, 0xFF, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<std::uint8_t> responseData { 0xF0, 0x00 };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMock.Offer();
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse processOutput { genericRoutineMock.m_impl->process( request_id, request_type, request_data, meta_info ).get() };

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// GenericRoutine_Implprocess_Offer_RoutineControlRequestResult
/// Check that RoutineControl with subfunction as RoutineControlRequestResult is succesfully called when all correct parameters are given
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Offer_RoutineControlRequestResult )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMock                                                           genericRoutineMock { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult };
   ara::core::Vector<uint8_t>                                                   data { 0xF0, 0x00, 0xFF, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<std::uint8_t> responseData { 0xF0, 0x00 };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMock.Offer();
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse processOutput { genericRoutineMock.m_impl->process( request_id, request_type, request_data, meta_info ).get() };

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// GenericRoutine_Implprocess_Offer_RoutineControlStartSWC_Error
/// Check that service RoutineControl with subfunction as RoutineControlStart returns an error when the application returns an error
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Offer_RoutineControlStartSWC_Error )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMockForSWCError                                                genericRoutineMockForSWC { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart };
   ara::core::Vector<uint8_t>                                                   data { 0xF0, 0x00, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMockForSWC.Offer();
   ASSERT_EQ( genericRoutineMockForSWC.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericRoutine_Implprocess_Offer_RoutineControlStartSWC_WrongDomainError
/// Check that service RoutineControl with subfunction as RoutineControlStart returns an error when the application returns a different domain error
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Offer_RoutineControlStartSWC_WrongDomainError )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   GenericRoutineMockForSWCError genericRoutineMockForSWC { instSpec };

   genericRoutineMockForSWC.m_operationError = ara::core::FutureErrorDomain::Errc::future_already_retrieved;

   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart };
   ara::core::Vector<uint8_t>                                                   data { 0xF0, 0x00, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMockForSWC.Offer();
   ASSERT_EQ( genericRoutineMockForSWC.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericRoutine_Implprocess_Offer_RoutineControlStopSWC_Error
/// Check that service RoutineControl with subfunction as RoutineControlStop returns an error when the application returns an error
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Offer_RoutineControlStopSWC_Error )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMockForSWCError                                                genericRoutineMockForSWC { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop };
   ara::core::Vector<uint8_t>                                                   data { 0xF0, 0x00, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMockForSWC.Offer();
   ASSERT_EQ( genericRoutineMockForSWC.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericRoutine_Implprocess_Offer_RoutineControlStopSWC_WrongDomainError
/// Check that service RoutineControl with subfunction as RoutineControlStop returns an error when the application returns a different domain error
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Offer_RoutineControlStopSWC_WrongDomainError )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   GenericRoutineMockForSWCError genericRoutineMockForSWC { instSpec };

   genericRoutineMockForSWC.m_operationError = ara::core::FutureErrorDomain::Errc::future_already_retrieved;

   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop };
   ara::core::Vector<uint8_t>                                                   data { 0xF0, 0x00, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMockForSWC.Offer();
   ASSERT_EQ( genericRoutineMockForSWC.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericRoutine_Implprocess_Offer_RoutineControlRequestResultSWC_Error
/// Check that service RoutineControl with subfunction as RoutineControlRequestResult returns an error when the application returns an error
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Offer_RoutineControlRequestResultSWC_Error )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMockForSWCError                                                genericRoutineMockForSWC { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult };
   ara::core::Vector<uint8_t>                                                   data { 0xF0, 0x00, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMockForSWC.Offer();
   ASSERT_EQ( genericRoutineMockForSWC.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericRoutine_Implprocess_Offer_RoutineControlRequestResultSWC_WrongDomainError
/// Check that service RoutineControl with subfunction as RoutineControlRequestResult returns an error when the application returns a different domain error
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Offer_RoutineControlRequestResultSWC_WrongDomainError )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   GenericRoutineMockForSWCError genericRoutineMockForSWC { instSpec };

   genericRoutineMockForSWC.m_operationError = ara::core::FutureErrorDomain::Errc::future_already_retrieved;

   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult };
   ara::core::Vector<uint8_t>                                                   data { 0xF0, 0x00, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMockForSWC.Offer();
   ASSERT_EQ( genericRoutineMockForSWC.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericRoutine_Implprocess_Offer_Cancel_RoutineControlStart
/// Check that RoutineControl with subfunction as RoutineControlStart is succesfully called when all correct parameters are given
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Offer_Cancel_RoutineControlStart )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMock genericRoutineMock { instSpec };
   uint32_t           request_id { 1U };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMock.Offer();

   ASSERT_NE( nullptr, genericRoutineMock.m_impl );
   genericRoutineMock.m_impl->cancel( request_id );
}

/// GenericRoutine_Implprocess_Offer_Cancel_RoutineControlStart_With_NoOffer
/// Check that RoutineControl with subfunction as RoutineControlStart is succesfully called when all correct parameters are given
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Offer_Cancel_RoutineControlStart_With_NoOffer )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMock genericRoutineMock { instSpec };
   uint32_t           request_id { 1U };

   ASSERT_NE( nullptr, genericRoutineMock.m_impl );
   genericRoutineMock.m_impl->cancel( request_id );
}

/// These tests cover the default implementations of GenericRoutine::Stop and GenericRoutine::RequestResults fo generic_routine.cpp
class GenericRoutineMockApp
   : public ara::diag::GenericRoutine
{
public:
   GenericRoutineMockApp( const ara::core::InstanceSpecifier& f_specifier )
      : GenericRoutine( f_specifier )
   {
      m_output.responseData = { 0xF0, 0x00 };
   }

   virtual ~GenericRoutineMockApp()
   {
   }

   ara::core::Future<OperationOutput> Start( std::uint16_t,
                                             ara::core::Span<const std::uint8_t>,
                                             const ara::diag::MetaInfo&,
                                             ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise_read { ara::core::Promise<ara::diag::GenericRoutine::OperationOutput>() };

      promise_read.set_value( m_output );

      return( promise_read.get_future() );
   }

   ara::diag::GenericRoutine::OperationOutput m_output;
};

/// Test and cover the default implementation of Stop routine in generic_routine.cpp
TEST_F( GenericRoutine_UT, GenericRoutine_StopRoutine_Deafult_Implementation )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMockApp                                                        genericRoutineMockApp { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop };
   ara::core::Vector<uint8_t>                                                   data { 0xF0, 0x00, 0xFF, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<std::uint8_t> responseData { 0xF0, 0x00 };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMockApp.Offer();
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse processOutput { genericRoutineMockApp.m_impl->process( request_id, request_type, request_data, meta_info ).get() };

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Test and cover the default implementation of RequestResult in generic_routine.cpp
TEST_F( GenericRoutine_UT, GenericRoutine_RoutineRequestResult_Deafult_Implementation )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_Rid" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 3 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericRoutineMockApp                                                        genericRoutineMockApp { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult };
   ara::core::Vector<uint8_t>                                                   data { 0xF0, 0x00, 0xFF, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<std::uint8_t> responseData { 0xF0, 0x00 };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 3 );
   genericRoutineMockApp.Offer();
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse processOutput { genericRoutineMockApp.m_impl->process( request_id, request_type, request_data, meta_info ).get() };

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}
