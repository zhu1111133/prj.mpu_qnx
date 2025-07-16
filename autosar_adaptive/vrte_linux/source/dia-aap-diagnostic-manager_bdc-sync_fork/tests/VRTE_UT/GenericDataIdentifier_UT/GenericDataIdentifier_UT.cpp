//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include "ara/core/future.h"
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#define private   public
#include <ara/diag/generic_data_identifier.h>
#undef private
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <ara/diag/reentrancy.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;


#include <ara/diag/cancellation_handler.h>
#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactory.h>
#include <ara/diag/internal/GenericDataIdentifierImpl.h>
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

/* Mock for GenericDataIdentifier*/
class GenericDataIdentifierMock
   : public ara::diag::GenericDataIdentifier
{
public:
   GenericDataIdentifierMock( const ara::core::InstanceSpecifier& f_specifier )
      : GenericDataIdentifier( f_specifier )
   {
      m_output.responseData = { 0x5A, 0x5B };
   }

   virtual ~GenericDataIdentifierMock()
   {
   }

   ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput> Read( std::uint16_t, const ara::diag::MetaInfo&,
                                                                              ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> promise_read { ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput>() };

      promise_read.set_value( m_output );

      return( promise_read.get_future() );
   }

   ara::diag::GenericDataIdentifier::OperationOutput m_output;
};

/* Mock for GenericDataIdentifier SWC override Write() */
class GenericDataIdentifierMockForSWC
   : public ara::diag::GenericDataIdentifier
{
public:
   GenericDataIdentifierMockForSWC( const ara::core::InstanceSpecifier& f_specifier )
      : GenericDataIdentifier( f_specifier )
   {
      m_output.responseData      = { 0xA5, 0xB5 };
      m_dataIdentifierOfWriteSwc = 0x5A5A;
   }

   virtual ~GenericDataIdentifierMockForSWC()
   {
   }

   ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput> Read( std::uint16_t, const ara::diag::MetaInfo&,
                                                                              ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput> promise_read;

      promise_read.set_value( m_output );

      return( promise_read.get_future() );
   }

   ara::core::Future<void> Write( std::uint16_t f_dataIdentifier, ara::core::Span<const std::uint8_t> f_data, const ara::diag::MetaInfo&,
                                  ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<void, ara::core::ErrorCode> promise_write { ara::core::Promise<void>() };

      m_dataIdentifierOfWriteSwc = f_dataIdentifier;
      m_writeDataSwc.clear();
      m_writeDataSwc.insert( m_writeDataSwc.begin(), f_data.begin(), f_data.end() );
      promise_write.set_value();

      return promise_write.get_future();
   }

   ara::diag::GenericDataIdentifier::OperationOutput m_output;
   std::uint16_t                                     m_dataIdentifierOfWriteSwc;
   ara::core::Vector<uint8_t>                        m_writeDataSwc;
};


/**
 * \brief Mock for GenericDataIdentifier SWC override Read to return an error
 */
class GenericDataIdentifierMockForSWCError
   : public ara::diag::GenericDataIdentifier
{
public:
   GenericDataIdentifierMockForSWCError( const ara::core::InstanceSpecifier& f_specifier )
      : GenericDataIdentifier( f_specifier )
   {
      m_output.responseData      = { 0xA5, 0xB5 };
      m_dataIdentifierOfWriteSwc = 0x5A5A;
   }

   virtual ~GenericDataIdentifierMockForSWCError()
   {
   }

   /**
    * \brief
    * \param data_identifier -not used
    * \param meta_info -not used
    * \return
    */
   ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput> Read( std::uint16_t, const ara::diag::MetaInfo&,
                                                                              ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> promise_read;

      promise_read.SetError( m_operationError );

      return( promise_read.get_future() );
   }

   ara::core::Future<void> Write( std::uint16_t f_dataIdentifier, ara::core::Span<const std::uint8_t> f_data, const ara::diag::MetaInfo&,
                                  ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<void, ara::core::ErrorCode> promise_write { ara::core::Promise<void>() };

      m_dataIdentifierOfWriteSwc = f_dataIdentifier;
      m_writeDataSwc.clear();
      m_writeDataSwc.insert( m_writeDataSwc.begin(), f_data.begin(), f_data.end() );
      promise_write.SetError( m_operationError );

      return promise_write.get_future();
   }

   ara::diag::GenericDataIdentifier::OperationOutput m_output;
   ara::core::ErrorCode                              m_operationError { ara::diag::DiagUdsNrcErrc::kGeneralReject };
   std::uint16_t                                     m_dataIdentifierOfWriteSwc;
   ara::core::Vector<std::uint8_t>                   m_writeDataSwc;
};

class GenericDataIdentifier_UT
   : public Test
{
public:
   virtual ~GenericDataIdentifier_UT()
   {
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }

   AbstractUdsServiceSkeletonFactoryMock& m_skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();;
};


/// GenericDataIdentifierImpl_And_GenericDataIdentifier_constructor
/// Chech that class method AraComUdsServiceSkeletonFactory::getSkeleton() is called 2 times for RDBI and WDBI
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifierImpl_And_GenericDataIdentifier_constructor )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMock genericDataIdentifierMock { instSpec };
}

/// GenericDataIdentifier_Offer_Start_Stop
/// Check that object of type GenericDataIdentifierImpl offer() and StopOffer() methods are called 2 times each
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Offer_Start_Stop )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMock genericDataIdentifierMock { instSpec };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 2 );
   EXPECT_CALL( *iUdsSkeletonMock, stopOffer() ).Times( 2 );
   genericDataIdentifierMock.Offer();
   genericDataIdentifierMock.StopOffer();
}

/// GenericDataIdentifier_Implprocess_noOffer
/// Check that if we dont offer the service for RDBI and WDBI we get an error when trying to call them
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_noOffer )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMock                                                    genericDataIdentifierMock { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier };
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0x01, 0x02, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( genericDataIdentifierMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericDataIdentifier_Implprocess_Offer_InvalidRequestType
/// Check that we get an error when GenericDataIdentifierImpl::process() is called without RBDI or WDBI service id
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Offer_InvalidRequestType )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMock                                                    genericDataIdentifierMock { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { (bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType) 0xFF }; // invalid
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0x01, 0x02, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 2 );
   genericDataIdentifierMock.Offer();
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> future { genericDataIdentifierMock.m_impl->process( request_id, request_type, request_data, meta_info ) };

   ASSERT_EQ( future.is_ready(), true );
   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericDataIdentifier_Implprocess_Offer_Read
/// Check that RDBI is succesfully called when all correct parameters are given
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Offer_Read )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMock                                                    genericDataIdentifierMock { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier };
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0x01, 0x02, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<std::uint8_t> responseData { 0x5A, 0x5B };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 2 );
   genericDataIdentifierMock.Offer();
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse processOutput { genericDataIdentifierMock.m_impl->process( request_id, request_type, request_data, meta_info ).get() };

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// GenericDataIdentifier_process_with_Positive_requestId
/// Coverage the case that request_id have positive value(>0).
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_process_with_Positive_requestId )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMock                                                    genericDataIdentifierMock { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier };
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0x01, 0x02, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<std::uint8_t> responseData { 0x5A, 0x5B };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 2 );
   genericDataIdentifierMock.Offer();
   // 1st process
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse processOutput { genericDataIdentifierMock.m_impl->process( request_id, request_type, request_data, meta_info ).get() };

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );

   request_id++;
   // 2nd process
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse processOutput2 { genericDataIdentifierMock.m_impl->process( request_id, request_type, request_data, meta_info ).get() };

   EXPECT_EQ( processOutput2.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput2.getResponseData(), responseData );

   genericDataIdentifierMock.m_impl->cancel( request_id + 1U );

   genericDataIdentifierMock.m_impl->cancel( request_id );
}

/// GenericDataIdentifier_process_with_ReOrdering_requestId
/// Coverage the case of detection re-ordering process call.
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_process_with_ReOrdering_requestId )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMock                                                    genericDataIdentifierMock { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier };
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0x01, 0x02, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<std::uint8_t> responseData { 0x5A, 0x5B };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 2 );
   genericDataIdentifierMock.Offer();
   // 1st process
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse processOutput { genericDataIdentifierMock.m_impl->process( request_id, request_type, request_data, meta_info ).get() };

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );

   request_id = UINT32_MAX;
   // 2nd process
   ASSERT_EQ( genericDataIdentifierMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericDataIdentifier_Implprocess_Offer_WriteFromReadOnly
/// Check that if the RDBI service is not implemented we get an error even when we offer it
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Offer_WriteFromReadOnly )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMock                                                    genericDataIdentifierMock { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier };
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0x01, 0x02, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 2 );
   genericDataIdentifierMock.Offer();
   ASSERT_EQ( genericDataIdentifierMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericDataIdentifier_Implprocess_Offer_WriteFromSWC_RequestDataCheck
/// Check that WDBI is succesfully called when all correct parameters are given
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Offer_WriteFromSWC_RequestDataCheck )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMockForSWC                                              genericDataIdentifierMockForSWC { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier };
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0xF1, 0x85, 0x0F, 0xF0, 0x55, 0xAA };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 2 );
   genericDataIdentifierMockForSWC.Offer();
   ASSERT_EQ( genericDataIdentifierMockForSWC.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( genericDataIdentifierMockForSWC.m_dataIdentifierOfWriteSwc, 0xF185 );
   EXPECT_TRUE( std::equal( request_data.begin() + 3, request_data.end(), genericDataIdentifierMockForSWC.m_writeDataSwc.begin(),
                            genericDataIdentifierMockForSWC.m_writeDataSwc.end() ) );
}

/// GenericDataIdentifier_Implprocess_Offer_WriteFromSWC_Error
/// Check that service WDBI returns an error when the application returns an error
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Offer_WriteFromSWC_Error )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMockForSWCError                                         genericDataIdentifierMockForSWC { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier };
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0xF1, 0x85, 0x0F, 0xF0, 0x55, 0xAA };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 2 );
   genericDataIdentifierMockForSWC.Offer();
   ASSERT_EQ( genericDataIdentifierMockForSWC.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericDataIdentifier_Implprocess_Offer_WriteFromSWC_WrongDomainError
/// Check that service WDBI returns an error when the application returns a different domain error
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Offer_WriteFromSWC_WrongDomainError )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   GenericDataIdentifierMockForSWCError genericDataIdentifierMockForSWC { instSpec };

   genericDataIdentifierMockForSWC.m_operationError = ara::core::FutureErrorDomain::Errc::future_already_retrieved;

   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier };
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0xF1, 0x85, 0x0F, 0xF0, 0x55, 0xAA };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 2 );
   genericDataIdentifierMockForSWC.Offer();
   ASSERT_EQ( genericDataIdentifierMockForSWC.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericDataIdentifier_Implprocess_Offer_ReadFromSWC_Error
/// Check that service RDBI returns an error when the application returns an error
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Offer_ReadFromSWC_Error )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMockForSWCError                                         genericDataIdentifierMockForSWC { instSpec };
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier };
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0xF1, 0x85, 0x0F, 0xF0, 0x55, 0xAA };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 2 );
   genericDataIdentifierMockForSWC.Offer();
   ASSERT_EQ( genericDataIdentifierMockForSWC.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericDataIdentifier_Implprocess_Offer_ReadFromSWC_WrongDomainError
/// Check that service RDBI returns an error when the application returns a different domain error
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Offer_ReadFromSWC_WrongDomainError )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );

   GenericDataIdentifierMockForSWCError genericDataIdentifierMockForSWC { instSpec };

   genericDataIdentifierMockForSWC.m_operationError = ara::core::FutureErrorDomain::Errc::future_already_retrieved;

   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier };
   ara::core::Vector<uint8_t>                                                   data { 0x5A, 0xF1, 0x85, 0x0F, 0xF0, 0x55, 0xAA };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 2 );
   genericDataIdentifierMockForSWC.Offer();
   ASSERT_EQ( genericDataIdentifierMockForSWC.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericDataIdentifier_Implprocess_Cancel_Read
/// Check that RDBI is succesfully called when all correct parameters are given
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Cancel_Read )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMock genericDataIdentifierMock { instSpec };
   uint32_t                  request_id { 1U };

   EXPECT_CALL( *iUdsSkeletonMock, offer() ).Times( 2 );
   genericDataIdentifierMock.Offer();

   ASSERT_NE( nullptr, genericDataIdentifierMock.m_impl );
   genericDataIdentifierMock.m_impl->cancel( request_id );
}

/// GenericDataIdentifier_Implprocess_Cancel_Read_With_NoOffer
/// Check that RDBI is succesfully called when all correct parameters are given
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Cancel_Read_With_NoOffer )
{
   ara::core::InstanceSpecifier             instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> iUdsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_CALL( *iUdsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier ) )
   .Times( 1 )
   .WillOnce( Return( iUdsSkeletonMock ) );
   GenericDataIdentifierMock genericDataIdentifierMock { instSpec };
   uint32_t                  request_id { 1U };

   ASSERT_NE( nullptr, genericDataIdentifierMock.m_impl );
   genericDataIdentifierMock.m_impl->cancel( request_id );
}
