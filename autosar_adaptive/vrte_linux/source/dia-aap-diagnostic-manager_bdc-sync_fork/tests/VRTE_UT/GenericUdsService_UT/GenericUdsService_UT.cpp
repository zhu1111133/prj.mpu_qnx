//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include "ara/core/future.h"
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#define private   public
#include <ara/diag/generic_uds_service.h>
#undef private
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <ara/core/vector.h>

#include <ara/diag/diag_uds_nrc_error_domain.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

#include <ara/diag/cancellation_handler.h>
#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactory.h>
#include <ara/diag/internal/GenericUdsServiceImpl.h>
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

   MOCK_METHOD2( registerHandler, void ( const ara::core::InstanceSpecifier& f_ara_diag_instance_specifier, std::shared_ptr<IUdsServiceHandler> f_handler ) );
   MOCK_METHOD0( offer, void() );
   MOCK_METHOD0( stopOffer, void() );
};

// Mock for GenericUDSService
class GenericUDSServiceMock
   : public ara::diag::GenericUDSService
{
public:
   GenericUDSServiceMock( const ara::core::InstanceSpecifier& f_specifier )
      : GenericUDSService( f_specifier )
   {
   }

   virtual ~GenericUDSServiceMock()
   {
   }

   ara::core::Future<OperationOutput> HandleMessage( std::uint8_t f_sid, ara::core::Span<const std::uint8_t> f_request_data, const ara::diag::MetaInfo&,
                                                     ara::diag::CancellationHandler f_cancellation_handler ) override
   {
      (void) f_cancellation_handler;
      std::cout << "current f_sid is: " << (int) f_sid << std::endl;

      switch( f_sid )
      {
         case 0x28:
         {
            m_communicationControl_output.responseData = { static_cast<std::uint8_t>( f_sid + 0x40 ), f_request_data[0] };
            ara::core::Promise<ara::diag::GenericUDSService::OperationOutput> promise_CommunicationControl;
            promise_CommunicationControl.set_value( m_communicationControl_output );

            return( promise_CommunicationControl.get_future() );
         }

         case 0x34:
         {
            m_m_requestDownloadData_output.responseData = { static_cast<std::uint8_t>( f_sid + 0x40 ), 0x30, 0x00, 0x01, 0xF4 };
            ara::core::Promise<ara::diag::GenericUDSService::OperationOutput> promise_RequestDownloadData;
            promise_RequestDownloadData.set_value( m_m_requestDownloadData_output );

            return( promise_RequestDownloadData.get_future() );
         }

         case 0x36:
         {
            m_downloadData_output.responseData = { static_cast<std::uint8_t>( f_sid + 0x40 ), f_request_data[0] };
            ara::core::Promise<ara::diag::GenericUDSService::OperationOutput> promise_DownloadData;
            promise_DownloadData.set_value( m_downloadData_output );

            return( promise_DownloadData.get_future() );
         }

         case 0x37:
         {
            m_requestDownloadExit_output.responseData = { static_cast<std::uint8_t>( f_sid + 0x40 ) };
            ara::core::Promise<ara::diag::GenericUDSService::OperationOutput> promise_RequestDownloadExit;
            promise_RequestDownloadExit.set_value( m_requestDownloadExit_output );

            return( promise_RequestDownloadExit.get_future() );
         }

         default:
            break;
      }

      ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

      promise.SetError( ara::diag::DiagUdsNrcErrc::kGeneralReject );

      return( promise.get_future() );
   }

   ara::core::Vector<std::uint8_t>               m_data {};
   ara::diag::GenericUDSService::OperationOutput m_communicationControl_output {};
   ara::diag::GenericUDSService::OperationOutput m_m_requestDownloadData_output {};
   ara::diag::GenericUDSService::OperationOutput m_downloadData_output {};
   ara::diag::GenericUDSService::OperationOutput m_requestDownloadExit_output {};
};

/* Mock for GenericUDSService that returns an error*/
class GenericUDSServiceMockForSWCError
   : public ara::diag::GenericUDSService
{
public:
   GenericUDSServiceMockForSWCError( const ara::core::InstanceSpecifier& f_specifier )
      : GenericUDSService( f_specifier )
   {
   }

   virtual ~GenericUDSServiceMockForSWCError()
   {
   }

   ara::core::Future<OperationOutput> HandleMessage( std::uint8_t f_sid, ara::core::Span<const std::uint8_t> f_requestData, const ara::diag::MetaInfo&,
                                                     ara::diag::CancellationHandler f_cancellationHandler ) override
   {
      (void) f_cancellationHandler;
      (void) f_requestData;

      switch( f_sid )
      {
         case 0x28:
         {
            ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise_CommunicationControl;
            promise_CommunicationControl.SetError( m_operationError );

            return( promise_CommunicationControl.get_future() );
         }

         case 0x34:
         {
            ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise_RequestDownloadData;
            promise_RequestDownloadData.SetError( m_operationError );

            return( promise_RequestDownloadData.get_future() );
         }

         case 0x36:
         {
            ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise_DownloadData;
            promise_DownloadData.SetError( m_operationError );

            return( promise_DownloadData.get_future() );
         }

         case 0x37:
         {
            ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise_RequestDownloadExit;
            promise_RequestDownloadExit.SetError( m_operationError );

            return( promise_RequestDownloadExit.get_future() );
         }

         default:
            break;
      }

      ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

      promise.SetError( m_operationError );

      return( promise.get_future() );
   }

   ara::core::Vector<std::uint8_t> m_data {};
   ara::core::ErrorCode            m_operationError { ara::diag::DiagUdsNrcErrc::kGeneralReject };
};

class GenericUdsService_UT
   : public Test
{
public:
   virtual ~GenericUdsService_UT()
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

/// GenericUDSServiceImpl_And_GenericUDSService_constructor
/// Check that class method AraComUdsServiceSkeletonFactory::getSkeleton() is called 3 times for requestDownload, downloadData and requestDownloadExit
TEST_F( GenericUdsService_UT, GenericUDSServiceImpl_And_GenericUDSService_constructor )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );

   GenericUDSServiceMock genericUDSServiceMock { m_instSpec };
}

/// GenericUDSServiceImpl_Offer_Start_Stop
/// Check that object of type GenericUDSServiceImpl offer() and StopOffer() methods are called 3 times each
TEST_F( GenericUdsService_UT, GenericUDSServiceImpl_Offer_Start_Stop )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMock genericUDSServiceMock { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( *m_udsSkeletonMock, stopOffer() ).Times( 1 );
   genericUDSServiceMock.Offer();
   genericUDSServiceMock.StopOffer();
}

/// DownloadService_noOffer
/// Check that if we don't offer the service for CommunicationControl, requestDownload, downloadData and requestDownloadExit, we get an error，when trying to call them
TEST_F( GenericUdsService_UT, DownloadService_noOffer )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMock genericUDSServiceMock { m_instSpec };

   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t>                                                   data { 0x34, 0x00, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( genericUDSServiceMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService;
   data         = { 0x36, 0x01, 0xFF, 0xFF };

   ASSERT_EQ( genericUDSServiceMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService;
   data         = { 0x37, 0xFF, 0xFF };

   ASSERT_EQ( genericUDSServiceMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService;
   data         = { 0x28, 0xFF, 0xFF };

   ASSERT_EQ( genericUDSServiceMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericUDSService_Implprocess_Offer_InvalidRequestType
/// Check that we get an error when GenericUDSServiceImpl::process() is called without requestDownload, downloadData and， requestDownloadExit service id
TEST_F( GenericUdsService_UT, GenericUDSService_Implprocess_Offer_InvalidRequestType )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMock genericUDSServiceMock { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericUDSServiceMock.Offer();

   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = (bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType) 0xFF; // invalid
   ara::core::Vector<uint8_t>                                                   data { 0x34, 0x00, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>    future { genericUDSServiceMock.m_impl->process( request_id, request_type, request_data, meta_info ) };

   ASSERT_EQ( future.is_ready(), true );
   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericUDSService_Implprocess_Offer_CommunicationControl
/// Check that CommunicationControl is succesfully called when all correct parameters are given
TEST_F( GenericUdsService_UT, GenericUDSService_Implprocess_Offer_CommunicationControl )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMock genericUDSServiceMock { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericUDSServiceMock.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t>                                                   data { 0x28, 0x00 };
   ara::core::Span<const uint8_t>                                               request_data { data };
   ara::core::Vector<std::uint8_t>                                              responseData { 0x68, 0x00 };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse                       processOutput { genericUDSServiceMock.m_impl->process( request_id, request_type, request_data, meta_info ).get() };

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// GenericUDSService_Implprocess_Offer_RequestDownload
/// Check that RequestDownload is succesfully called when all correct parameters are given
TEST_F( GenericUdsService_UT, GenericUDSService_Implprocess_Offer_RequestDownload )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMock genericUDSServiceMock { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericUDSServiceMock.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t>                                                   data { 0x34, 0x00, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
   ara::core::Span<const uint8_t>                                               request_data { data };
   ara::core::Vector<std::uint8_t>                                              responseData { 0x74, 0x30, 0x00, 0x01, 0xF4 };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse                       processOutput { genericUDSServiceMock.m_impl->process( request_id, request_type, request_data, meta_info ).get() };

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// GenericUDSService_Implprocess_Offer_DownloadData
/// Check that DownloadData is succesfully called when all correct parameters are given
TEST_F( GenericUdsService_UT, GenericUDSService_Implprocess_Offer_DownloadData )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMock genericUDSServiceMock { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericUDSServiceMock.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t>                                                   data { 0x36, 0x01, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   ara::core::Vector<std::uint8_t>                                              responseData = { 0x76, 0x01 };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse processOutput = genericUDSServiceMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// GenericUDSService_Implprocess_Offer_requestDownloadExit
/// Check that requestDownloadExit is succesfully called when all correct parameters are given
TEST_F( GenericUdsService_UT, GenericUDSService_Implprocess_Offer_requestDownloadExit )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMock genericUDSServiceMock { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericUDSServiceMock.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t>                                                   data { 0x37, 0xFF, 0xFF, 0x78 };
   ara::core::Span<const uint8_t>                                               request_data { data };
   ara::core::Vector<std::uint8_t>                                              responseData { 0x77 };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   auto processOutput = genericUDSServiceMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// GenericUDSService_Implprocess_Offer_CommunicationControl_Error
/// Check that service CommunicationControl returns an error when the application returns an error
TEST_F( GenericUdsService_UT, GenericUDSService_Implprocess_Offer_CommunicationControl_Error )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMockForSWCError genericUDSServiceMockForSWCError { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericUDSServiceMockForSWCError.Offer();
   uint32_t                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t>                                   data { 0x28, 0x00 };
   ara::core::Span<const uint8_t>                               request_data { data };

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( genericUDSServiceMockForSWCError.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericUDSService_Implprocess_Offer_CommunicationControl_WrongDomainError
/// Check that service CommunicationControl returns an error when the application returns a different domain error
TEST_F( GenericUdsService_UT, GenericUDSService_Implprocess_Offer_CommunicationControl_WrongDomainError )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );

   GenericUDSServiceMockForSWCError genericUDSServiceMockForSWCError { m_instSpec };

   genericUDSServiceMockForSWCError.m_operationError = ara::core::FutureErrorDomain::Errc::future_already_retrieved;

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericUDSServiceMockForSWCError.Offer();
   uint32_t                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t>                                   data { 0x28, 0x00 };
   ara::core::Span<const uint8_t>                               request_data { data };

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( genericUDSServiceMockForSWCError.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericUDSService_Implprocess_Offer_RequestDownload_Error
/// Check that service RequestDownload returns an error when the application returns an error
TEST_F( GenericUdsService_UT, GenericUDSService_Implprocess_Offer_RequestDownload_Error )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMockForSWCError genericUDSServiceMockForSWCError { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericUDSServiceMockForSWCError.Offer();
   uint32_t                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t>                                   data { 0x34, 0x00, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
   ara::core::Span<const uint8_t>                               request_data { data };

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( genericUDSServiceMockForSWCError.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericUDSService_Implprocess_Offer_DownloadData_Error
/// Check that service DownloadData returns an error when the application returns an error
TEST_F( GenericUdsService_UT, GenericUDSService_Implprocess_Offer_DownloadData_Error )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMockForSWCError genericUDSServiceMockForSWCError { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericUDSServiceMockForSWCError.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t>                                                   data { 0x36, 0x01, 0xFF, 0xFF };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( genericUDSServiceMockForSWCError.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericUDSService_Implprocess_Offer_RequestDownloadExit_Error
/// Check that service RequestDownloadExit returns an error when the application returns an error
TEST_F( GenericUdsService_UT, GenericUDSService_Implprocess_Offer_RequestDownloadExit_Error )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMockForSWCError genericUDSServiceMockForSWCError { m_instSpec };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericUDSServiceMockForSWCError.Offer();
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t>                                                   data { 0x37, 0xFF, 0xFF, 0x78 };
   ara::core::Span<const uint8_t>                                               request_data { data };
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( genericUDSServiceMockForSWCError.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericUDSService_Implprocess_Cancel_CommunicationControl
/// Check that CommunicationControl is succesfully called when all correct parameters are given
TEST_F( GenericUdsService_UT, GenericUDSService_Implprocess_Cancel_CommunicationControl )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMock genericUDSServiceMock { m_instSpec };
   uint32_t              request_id { 1U };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericUDSServiceMock.Offer();

   ASSERT_NE( nullptr, genericUDSServiceMock.m_impl );
   genericUDSServiceMock.m_impl->cancel( request_id );
}

/// GenericUDSService_Implprocess_Cancel_CommunicationControl_With_NoOffer
/// Check that CommunicationControl is succesfully called when all correct parameters are given
TEST_F( GenericUdsService_UT, GenericUDSService_Implprocess_Cancel_CommunicationControl_With_NoOffer )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMock genericUDSServiceMock { m_instSpec };
   uint32_t              request_id { 1U };

   ASSERT_NE( nullptr, genericUDSServiceMock.m_impl );
   genericUDSServiceMock.m_impl->cancel( request_id );
}

/// Test AraUdsServiceHandler::registerHandler abort case
TEST_F( GenericUdsService_UT, Test_registerHandler_Abort )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService ) )
   .Times( 2 )
   .WillRepeatedly( Return( m_udsSkeletonMock ) );
   GenericUDSServiceMock        genericUDSServiceMock { m_instSpec };
   ara::core::InstanceSpecifier inst { ara::core::StringView( "InstanceSpecifier" ) };
   GenericUDSServiceMock        genericUDSServiceInstance { inst };

   ASSERT_NE( nullptr, genericUDSServiceMock.m_impl );
   ASSERT_NE( nullptr, genericUDSServiceInstance.m_impl );
   EXPECT_DEATH( genericUDSServiceMock.m_impl->registerHandler( genericUDSServiceInstance.m_impl ), _ );
}
