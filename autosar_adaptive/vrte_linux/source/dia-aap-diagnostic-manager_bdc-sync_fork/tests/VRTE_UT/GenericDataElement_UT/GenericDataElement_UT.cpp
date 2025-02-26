//! @copyright 2021-2023 ETAS GmbH. All rights reserved.

#include "ara/core/future.h"
#include <ara/core/promise.h>

#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#define private   public
#include <bosch/vrte/dia/generic_data_element.h>
#undef private
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <IUdsServiceSkeletonMock.h>
#include <AbstractUdsServiceSkeletonFactoryMock.h>
#include <bosch/vrte/dia/rb_diag_udsservices/internal/GenericDataElementImpl.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/cancellation_handler.h>
#include <memory>
#include <AbstractUdsServiceSkeletonFactoryMock.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

namespace {

constexpr uint8_t DIA_C_U8_UDS_RETVAL_SUCCESS            = 1U;
constexpr uint8_t DIA_C_U8_UDS_RETVAL_WRONG_DOMAIN_ERROR = 2U;
constexpr uint8_t DIA_C_U8_UDS_RETVAL_SUPPORTED_ERROR    = 3U;

}

// mock for GenericDataElement
class GenericDataElementMock
   : public bosch::vrte::dia::GenericDataElement
{
public:
   std::uint8_t setReqResetRetVal = 0;
   GenericDataElementMock( const ara::core::InstanceSpecifier& specifier )
      : GenericDataElement( specifier )
   {
      setReqResetRetVal   = 0;
      output.responseData = { 0x5A, 0x5B };
   }

   virtual ~GenericDataElementMock()
   {
   }

   ara::core::Future<bosch::vrte::dia::GenericDataElement::OperationOutput> ReadGenericDataElement( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
   {
      ara::core::Promise<bosch::vrte::dia::GenericDataElement::OperationOutput> promise;

      if( DIA_C_U8_UDS_RETVAL_SUCCESS == setReqResetRetVal )
      {
         promise.set_value( output );
      }
      else if( DIA_C_U8_UDS_RETVAL_WRONG_DOMAIN_ERROR == setReqResetRetVal )
      {
         promise.SetError( ara::core::FutureErrorDomain::Errc::future_already_retrieved );
      }
      else if( DIA_C_U8_UDS_RETVAL_SUPPORTED_ERROR == setReqResetRetVal )
      {
         promise.SetError( ara::diag::DiagUdsNrcErrc::kInvalidKey );
      }

      return promise.get_future();
   }

   bosch::vrte::dia::GenericDataElement::OperationOutput output;
};

class GenericDataElement_UT
   : public Test
{
public:
   virtual ~GenericDataElement_UT()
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

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GenericDataElement_UT::GenericDataElement_constructor_check
///     :id: TS_UT_GenericDataElement_UT_GenericDataElement_constructor_check
///     :status: accepted
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00934, SWS_AUTOSAR_DIAGNOSTICS_EXT_00907, SWS_AUTOSAR_DIAGNOSTICS_EXT_00935
///
///     Test the constructor call.
///
///     Test Steps
///     ----------
///
///     1. Check that registerHandler() is invoked to register and getSkeleton() is called with ReadDataElement as UDS service type to get the skeleton value
///
///         **Expected Result:**
///         registerHandler and getSkeleton shall be invoked once
/// @endverbatim
TEST_F( GenericDataElement_UT, GenericDataElement_constructor_check )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericDataElementMock genericdataelementmock( m_instSpec );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GenericDataElement_UT::GenericDataElement_offer_and_stopoffer
///     :id: TS_UT_GenericDataElement_UT_GenericDataElement_offer_and_stopoffer
///     :status: accepted
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00938, SWS_AUTOSAR_DIAGNOSTICS_EXT_00939
///
///     Test to check functionality of  offer and stopoffer.
///
///     Test Steps
///     ----------
///
///     1. Check call of offer and stopOffer is navigated to UDSSkeleton class.
///
///         **Expected Result:**
///         offer and stopOffer of UDSSkeleton class shall be invoked
/// @endverbatim
TEST_F( GenericDataElement_UT, GenericDataElement_offer_and_stopoffer )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericDataElementMock genericdataelementmock( m_instSpec );

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   EXPECT_CALL( *m_udsSkeletonMock, stopOffer() ).Times( 1 );
   genericdataelementmock.Offer();
   genericdataelementmock.StopOffer();
}

/// Test to check behavior of process() without offer.
/// Check that kGeneralReject is returned by process() because service is not offered
TEST_F( GenericDataElement_UT, GenericDataElement_implprocess_generalreject )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericDataElementMock                                                       genericdataelementmock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement;
   ara::core::Vector<uint8_t>                                                   data         = { 0x01 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( genericdataelementmock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Test to check behavior of implProcess in case of invalid Request Type.
/// Check that kGeneralReject is returned by process() because request type is not supported
TEST_F( GenericDataElement_UT, GenericDataElement_implprocess_invalidRequestType )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericDataElementMock                                                       genericdataelementmock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier;
   ara::core::Vector<uint8_t>                                                   data         = { 0x00 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericdataelementmock.Offer();
   genericdataelementmock.setReqResetRetVal = DIA_C_U8_UDS_RETVAL_SUCCESS;
   auto future = genericdataelementmock.m_impl->process( request_id, request_type, request_data, meta_info );

   ASSERT_EQ( future.is_ready(), true );
   auto result = future.GetResult();

   ASSERT_EQ( result.HasValue(), true );
   ASSERT_EQ( result.Value().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GenericDataElement_UT::GenericDataElement_implprocess_success
///     :id: TS_UT_GenericDataElement_UT_GenericDataElement_implprocess_success
///     :status: accepted
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00941, SWS_AUTOSAR_DIAGNOSTICS_EXT_00931
///
///     Test behaviour of implProcess in case of valid request type.
///
///     Test Steps
///     ----------
///
///     1. Check that positive response code is received and data provided by application is returned.
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( GenericDataElement_UT, GenericDataElement_implprocess_success )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericDataElementMock                                                       genericdataelementmock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement;
   ara::core::Vector<uint8_t>                                                   data         = { 0x00 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<std::uint8_t> responseData = { 0x5A, 0x5B };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericdataelementmock.Offer();
   genericdataelementmock.setReqResetRetVal = DIA_C_U8_UDS_RETVAL_SUCCESS;
   auto processOutput = genericdataelementmock.m_impl->process( request_id, request_type, request_data, meta_info ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GenericDataElement_UT::GenericDataElement_implprocess_ReadFromSWC_Error
///     :id: TS_UT_GenericDataElement_UT_GenericDataElement_implprocess_ReadFromSWC_Error
///     :status: accepted
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00936
///
///     Test behavior of implProcess in case of error is returned from application.
///
///     Test Steps
///     ----------
///
///     1. Check that error provided from application is returned
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( GenericDataElement_UT, GenericDataElement_implprocess_ReadFromSWC_Error )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericDataElementMock                                                       genericdataelementmock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement;
   ara::core::Vector<uint8_t>                                                   data         = { 0x00 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<std::uint8_t> responseData = { 0x5A, 0x5B };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericdataelementmock.Offer();
   genericdataelementmock.setReqResetRetVal = DIA_C_U8_UDS_RETVAL_SUPPORTED_ERROR;
   ASSERT_EQ( genericdataelementmock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kInvalidKey );
}

/// Test behavior of implProcess in case if error returned from application is of different error domain.
/// Check that kGeneralReject is returned by process() because request type is not supported
TEST_F( GenericDataElement_UT, GenericDataElement_implprocess_ReadFromSWC_Error_Different_Domain )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericDataElementMock                                                       genericdataelementmock( m_instSpec );
   uint32_t                                                                     request_id { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement;
   ara::core::Vector<uint8_t>                                                   data         = { 0x00 };
   ara::core::Span<const uint8_t>                                               request_data( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ara::core::Vector<std::uint8_t> responseData = { 0x5A, 0x5B };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericdataelementmock.Offer();
   genericdataelementmock.setReqResetRetVal = DIA_C_U8_UDS_RETVAL_WRONG_DOMAIN_ERROR;
   ASSERT_EQ( genericdataelementmock.m_impl->process( request_id, request_type, request_data, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// GenericDataElement_UT::GenericDataElement_implprocess_Cancel_With_Offer
/// Test behaviour of Cancel in case of valid request type.
TEST_F( GenericDataElement_UT, GenericDataElement_implprocess_Cancel_With_Offer )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericDataElementMock genericdataelementmock( m_instSpec );
   uint32_t               request_id { 1U };

   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );
   genericdataelementmock.Offer();

   ASSERT_NE( nullptr, genericdataelementmock.m_impl );
   genericdataelementmock.m_impl->cancel( request_id );
}

/// GenericDataElement_UT::GenericDataElement_implprocess_Cancel_With_NoOffer
/// Test behaviour of Cancel in case of valid request type.
TEST_F( GenericDataElement_UT, GenericDataElement_implprocess_Cancel_With_NoOffer )
{
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler( _, _ ) ).Times( 1 );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement ) )
   .Times( 1 )
   .WillOnce( Return( m_udsSkeletonMock ) );
   GenericDataElementMock genericdataelementmock( m_instSpec );
   uint32_t               request_id { 1U };

   ASSERT_NE( nullptr, genericdataelementmock.m_impl );
   genericdataelementmock.m_impl->cancel( request_id );
}
