//! @copyright 2021-2023 ETAS GmbH. All rights reserved.

#include "ara/core/future.h"
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#define private   public
#include <ara/diag/ecu_reset_request.h>
#undef private
#include <ara/diag/internal/PrivateApi.h>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <ara/diag/reentrancy.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/diag_error_domain.h>
#include <IUdsServiceSkeletonMock.h>
#include <AbstractUdsServiceSkeletonFactoryMock.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

#include <ara/diag/cancellation_handler.h>
#include <ara/diag/internal/EcuResetRequestImpl.h>

namespace {

constexpr uint8_t DIA_C_U8_UDS_RETVAL_SUCCESS                         = 1U;
constexpr uint8_t DIA_C_U8_UDS_RETVAL_WRONG_DOMAIN_ERROR              = 2U;
constexpr uint8_t DIA_C_U8_UDS_RETVAL_SUPPORTED_ERROR                 = 3U;
constexpr uint8_t DIA_C_U8_UDS_RETVAL_REJECTED                        = 4U;
constexpr uint8_t DIA_C_U8_UDS_RETVAL_REQUEST_FAILED                  = 5U;
constexpr uint8_t DIA_C_U8_UDS_RETVAL_CUSTOM_RESET_TYPE_NOT_SUPPORTED = 6U;
constexpr uint8_t DIA_C_U8_UDS_RETVAL_RESET_TYPE_NOT_SUPPORTED        = 7U;

}

// Mock for EcuResetRequest
class EcuResetRequestMock
   : public ara::diag::EcuResetRequest
{
public:
   std::uint8_t                setReqResetRetVal = 0;
   std::uint8_t                executeResetCount = 0;
   ara::diag::ResetRequestType resetTypeVal;
   std::uint8_t                idVal = 0;

   EcuResetRequestMock( const ara::core::InstanceSpecifier& specifier )
      : EcuResetRequest( specifier )
   {
      executeResetCount = 0;
      setReqResetRetVal = 0;
      resetTypeVal      = ara::diag::ResetRequestType::kCustomReset;
      idVal             = 0;
   }

   virtual ~EcuResetRequestMock()
   {
   }

   ara::core::Future<void> EnableRapidShutdown( bool, const ara::diag::MetaInfo&, ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<void> promise {};

      promise.set_value();

      return promise.get_future();
   }

   ara::core::Future<void> RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id, const ara::diag::MetaInfo&, ara::diag::CancellationHandler ) override
   {
      resetTypeVal = resetType;
      idVal        = id.value_or( 255 );
      ara::core::Promise<void, ara::core::ErrorCode> promise;

      if( DIA_C_U8_UDS_RETVAL_SUCCESS == setReqResetRetVal )
      {
         promise.set_value();
      }
      else if( DIA_C_U8_UDS_RETVAL_WRONG_DOMAIN_ERROR == setReqResetRetVal )
      {
         promise.SetError( ara::core::FutureErrorDomain::Errc::future_already_retrieved );
      }
      else if( DIA_C_U8_UDS_RETVAL_SUPPORTED_ERROR == setReqResetRetVal )
      {
         promise.SetError( ara::diag::DiagErrc::kBusy );
      }
      else if( DIA_C_U8_UDS_RETVAL_REJECTED == setReqResetRetVal )
      {
         promise.SetError( ara::diag::DiagErrc::kRejected );
      }
      else if( DIA_C_U8_UDS_RETVAL_REQUEST_FAILED == setReqResetRetVal )
      {
         promise.SetError( ara::diag::DiagErrc::kRequestFailed );
      }
      else if( DIA_C_U8_UDS_RETVAL_CUSTOM_RESET_TYPE_NOT_SUPPORTED == setReqResetRetVal )
      {
         promise.SetError( ara::diag::DiagErrc::kCustomResetTypeNotSupported );
      }
      else if( DIA_C_U8_UDS_RETVAL_RESET_TYPE_NOT_SUPPORTED == setReqResetRetVal )
      {
         promise.SetError( ara::diag::DiagErrc::kResetTypeNotSupported );
      }

      return promise.get_future();
   }

   void ExecuteReset( const ara::diag::MetaInfo& ) override
   {
      executeResetCount++;
   }

   //As this functionality is not supported as of now hence commented the mock part which can be commented once functionality is enabled
   //ara::core::Future<void> EnableRapidShutdown(bool, const ara::diag::MetaInfo&, ara::diag::CancellationHandler) override
   //{
   //    ara::core::Promise<void, ara::core::ErrorCode> promise;
   //    return promise.get_future( );
   //}
   //As this functionality is not supported as of now hence commented the mock part which can be commented once functionality is enabled
   //ara::core::Result<ara::diag::LastResetType> GetLastResetCause() override
   //{
   //    return ara::core::Result<ara::diag::LastResetType>::FromValue(ara::diag::LastResetType::kRegular);
   //}
};

class EcuResetRequest_UT
   : public testing::TestWithParam<uint8_t>
{
public:
   virtual ~EcuResetRequest_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      m_udsSkeletonMock = std::make_shared<IUdsServiceSkeletonMock>();
   }

   virtual void TearDown()
   {
   }

   ara::core::InstanceSpecifier             m_instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> m_udsSkeletonMock { nullptr };
   AbstractUdsServiceSkeletonFactoryMock&   m_skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();;
};

/// EcuResetRequest::Impl_And_EcuResetRequest_constructor
/// Check that class method AraComUdsServiceSkeletonFactory::getSkeleton() is called 2 times for ResetRequest and ExecuteReset
TEST_F( EcuResetRequest_UT, EcuResetRequest_And_EcuResetRequest_constructor )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock ecuResetRequestMock( m_instSpec );
}

/// EcuResetRequest::impl_Offer_Start_Stop
/// Check that object of type EcuResetRequest::Impl offer() and stopOffer() methods are called 2 times each for EcuResetRequest and ExecuteReset
TEST_F( EcuResetRequest_UT, EcuResetRequest_Offer_Start_Stop )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock ecuResetRequestMock( m_instSpec );

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   EXPECT_CALL( *m_udsSkeletonMock, stopOffer() ).Times( 2 );
   ecuResetRequestMock.Offer();
   ecuResetRequestMock.StopOffer();
}

/// EcuResetRequest_Implprocess_Execution_with_noOffer_EcuResetRequest
/// Check that if we do not offer the service for EcuResetRequest we get an generic error when trying to call them
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_noOffe_EcuResetRequest )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest;
   ara::core::Vector<uint8_t>                                                   data { 0x01 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( ecuResetRequestMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// EcuResetRequest_Implprocess_Execution_with_noOffer_ExecuteReset
/// Check that if we do not offer the service for EcuResetRequest we get an generic error when trying to call them
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_noOffer_ExecuteReset )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset;
   ara::core::Vector<uint8_t>                                                   data { 0x00 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( ecuResetRequestMock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// EcuResetRequest_Implprocess_Offer_with_Invalid_RequestType
/// Check that we get an error when EcuResetRequestImpl::process() is called without EcuResetRequest or ExecuteReset service id
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_Offer_InvalidRequestType )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier;
   ara::core::Vector<uint8_t>                                                   data { 0x01 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   ecuResetRequestMock.Offer();
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> future;

   future = ecuResetRequestMock.m_impl->process( request_id, request_type, request_data, meta_info );
   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// EcuResetRequest_Implprocess_ExecuteReset
/// Check that ExecuteReset is successfully called when all correct parameters are given
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_Offer_ExecuteReset )
{
   constexpr std::uint8_t EXECUTE_RESET_EXPECTED_CNT = 1;

   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset;
   ara::core::Vector<uint8_t>                                                   data { 0x00 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   ecuResetRequestMock.Offer();
   auto processOutput = ecuResetRequestMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( EXECUTE_RESET_EXPECTED_CNT, ecuResetRequestMock.executeResetCount );
}

/// EcuResetRequestImplprocess_RequestReset
/// Check that Request Reset is successfully called when all correct parameters are given
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_Offer_RequestReset )
{
   constexpr std::uint8_t DIA_ECURESET_HARDRESET = 1;

   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest;
   ara::core::Vector<uint8_t>                                                   data { DIA_ECURESET_HARDRESET };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ecuResetRequestMock.setReqResetRetVal = DIA_C_U8_UDS_RETVAL_SUCCESS;
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   ecuResetRequestMock.Offer();
   auto processOutput = ecuResetRequestMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   ASSERT_EQ( ecuResetRequestMock.resetTypeVal, ara::diag::ResetRequestType::kHardReset );
}

/// EcuResetRequest_Implprocess_RequestReset_Error
/// Check that impl class returns the error code which is returned by application in case of error condition
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_Offer_RequestReset_Error )
{
   constexpr std::uint8_t DIA_ECURESET_HARDRESET = 1;

   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest;
   ara::core::Vector<uint8_t>                                                   data { DIA_ECURESET_HARDRESET };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ecuResetRequestMock.setReqResetRetVal = DIA_C_U8_UDS_RETVAL_SUPPORTED_ERROR;
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   ecuResetRequestMock.Offer();
   auto processOutput = ecuResetRequestMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
   ASSERT_EQ( ecuResetRequestMock.resetTypeVal, ara::diag::ResetRequestType::kHardReset );
}

/// EcuResetRequest_Implprocess_RequestReset_Error
/// Check that impl class returns the error code which is returned by application
TEST_P( EcuResetRequest_UT, EcuResetRequest_Implprocess_Offer_RequestReset_Return )
{
   constexpr std::uint8_t DIA_ECURESET_HARDRESET = 1;

   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest;
   ara::core::Vector<uint8_t>                                                   data { DIA_ECURESET_HARDRESET };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ecuResetRequestMock.setReqResetRetVal = GetParam();
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   ecuResetRequestMock.Offer();
   auto processOutput = ecuResetRequestMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   ASSERT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kConditionsNotCorrect );
   ASSERT_EQ( ecuResetRequestMock.resetTypeVal, ara::diag::ResetRequestType::kHardReset );
}

INSTANTIATE_TEST_CASE_P(
   EcuReset_ErrCode_Set,
   EcuResetRequest_UT,
   testing::Values( DIA_C_U8_UDS_RETVAL_REJECTED, DIA_C_U8_UDS_RETVAL_REQUEST_FAILED,
                    DIA_C_U8_UDS_RETVAL_CUSTOM_RESET_TYPE_NOT_SUPPORTED, DIA_C_U8_UDS_RETVAL_RESET_TYPE_NOT_SUPPORTED ) );

/// EcuResetRequest_Implprocess_RequestReset_GenericError
/// Check that impl class returns the error code kGeneralReject in case of wrong domain error is given by application
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_RequestReset_GenericError )
{
   constexpr std::uint8_t DIA_ECURESET_HARDRESET = 1;

   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest;
   ara::core::Vector<uint8_t>                                                   data { DIA_ECURESET_HARDRESET };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ecuResetRequestMock.setReqResetRetVal = DIA_C_U8_UDS_RETVAL_WRONG_DOMAIN_ERROR;
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   ecuResetRequestMock.Offer();
   auto processOutput = ecuResetRequestMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
   ASSERT_EQ( ecuResetRequestMock.resetTypeVal, ara::diag::ResetRequestType::kHardReset );
}

/// EcuResetRequest_Implprocess_ResType_HardReset_Id_Validate
/// Check that for the case of valid parameters, ResetRequest function invoked with valid reset type extracted from received buffer
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_ResType_HardReset_Id_Validate )
{
   constexpr std::uint8_t DIA_ECURESET_HARDRESET = 1;

   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest;
   ara::core::Vector<uint8_t>                                                   data { DIA_ECURESET_HARDRESET };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ecuResetRequestMock.setReqResetRetVal = DIA_C_U8_UDS_RETVAL_SUCCESS;
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   ecuResetRequestMock.Offer();
   auto processOutput = ecuResetRequestMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   //Validate ResetType
   ASSERT_EQ( ecuResetRequestMock.resetTypeVal, ara::diag::ResetRequestType::kHardReset );
}

/// EcuResetRequest_Implprocess_ResType_KeyOffOnReset_Id_Validate
/// Check that for the case of valid parameters, ResetRequest function invoked with valid reset type extracted from received buffer
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_ResType_KeyOffOnReset_Id_Validate )
{
   constexpr std::uint8_t DIA_ECURESET_SOFTKEYOFFONRESET = 2;

   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest;
   ara::core::Vector<uint8_t>                                                   data { DIA_ECURESET_SOFTKEYOFFONRESET };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ecuResetRequestMock.setReqResetRetVal = DIA_C_U8_UDS_RETVAL_SUCCESS;
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   ecuResetRequestMock.Offer();
   auto processOutput = ecuResetRequestMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   //Validate ResetType
   ASSERT_EQ( ecuResetRequestMock.resetTypeVal, ara::diag::ResetRequestType::kKeyOffOnReset );
}

/// EcuResetRequest_Implprocess_ResType_SoftReset_Id_Validate
/// Check that for the case of valid parameters, ResetRequest function invoked with valid reset type extracted from received buffer
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_ResType_SoftReset_Id_Validate )
{
   constexpr std::uint8_t DIA_ECURESET_SOFTRESET = 3;

   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest;
   ara::core::Vector<uint8_t>                                                   data { DIA_ECURESET_SOFTRESET };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ecuResetRequestMock.setReqResetRetVal = DIA_C_U8_UDS_RETVAL_SUCCESS;
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   ecuResetRequestMock.Offer();
   auto processOutput = ecuResetRequestMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   //Validate ResetType and ID
   ASSERT_EQ( ecuResetRequestMock.resetTypeVal, ara::diag::ResetRequestType::kSoftReset );
}

/// EcuResetRequest_Implprocess_ResType_CustomReset_Id_Validate
/// Check that for the case of valid parameters, ResetRequest function invoked with valid reset type and id extracted from received buffer
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_ResType_CustomReset_Id_Validate )
{
   constexpr std::uint8_t DIA_ECURESET_VEHICLE_MANUFACTURER_SPECIFIC_RESET = 0x40;

   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest;
   ara::core::Vector<uint8_t>                                                   data { DIA_ECURESET_VEHICLE_MANUFACTURER_SPECIFIC_RESET };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ecuResetRequestMock.setReqResetRetVal = DIA_C_U8_UDS_RETVAL_SUCCESS;
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   ecuResetRequestMock.Offer();
   auto processOutput = ecuResetRequestMock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   //Validate ResetType and ID
   ASSERT_EQ( ecuResetRequestMock.resetTypeVal, ara::diag::ResetRequestType::kCustomReset );
   ASSERT_EQ( ecuResetRequestMock.idVal, DIA_ECURESET_VEHICLE_MANUFACTURER_SPECIFIC_RESET );
}

/// EcuResetRequest_Implprocess_Cancel_RequestReset
/// Check that Request Reset is successfully called when all correct parameters are given
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_Cancel_RequestReset )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock ecuResetRequestMock( m_instSpec );
   uint32_t            request_id { 1U };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );
   ecuResetRequestMock.Offer();

   ASSERT_NE( nullptr, ecuResetRequestMock.m_impl );
   ecuResetRequestMock.m_impl->cancel( request_id );
}

/// EcuResetRequest_Implprocess_Cancel_RequestReset_With_NoOffer
/// Check that Request Reset is successfully called when all correct parameters are given
TEST_F( EcuResetRequest_UT, EcuResetRequest_Implprocess_Cancel_RequestReset_With_NoOffer )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EcuResetRequestMock ecuResetRequestMock( m_instSpec );
   uint32_t            request_id { 1U };

   ASSERT_NE( nullptr, ecuResetRequestMock.m_impl );
   ecuResetRequestMock.m_impl->cancel( request_id );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: EcuResetRequest_UT::testEnableRapidShutdown
///     :id: TS_UT_EcuResetRequest_UT_testEnableRapidShutdown
///     :status: accepted
///     :tests: SWS_DM_01012
///
///     Test Design
///     -----------
///     Test AUTOSAR API signature of EnableRapidShutdown.
///
///     Test Steps
///     ----------
///     1. Test that EnableRapidShutdown gets called properly.
///         **Expected Result:**
///         Verify that Check that EnableRapidShutdown is successfully called when all parameters are given correctly.
/// @endverbatim
TEST_F( EcuResetRequest_UT, testEnableRapidShutdown )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 2 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );

   EcuResetRequestMock                                                          ecuResetRequestMock( m_instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   // Verify that the correct AUTOSAR API signature is used.
   // Call the "EnableRapidShutdown()" method on the mock.
   auto future = ecuResetRequestMock.EnableRapidShutdown( true, meta_info, std::move( c ) );

   future.wait();

   EXPECT_TRUE( future.valid() );
   EXPECT_TRUE( future.is_ready() );
}
