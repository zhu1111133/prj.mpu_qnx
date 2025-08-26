//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "GenericDataElementMock.h"

#include <memory>

#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/diag/cancellation_handler.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/internal/AraUdsServiceHandler.h>
#include <ara/diag/meta_info.h>

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactoryMock.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeletonMock.h>

using ::testing::_;
using ::testing::Test;

using bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericDataElement_UT
///    :id: GenericDataElement_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * GenericDataElement::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericDataElement* interface_obj )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameters, it just initializes some members and calls other external methods,
///              therefore equivalence classes/boundary test technique could not be applied.
///
///      * void GenericDataElement::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameter, it just passes it to other method calls, therefore equivalence classes/boundary
///              test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void GenericDataElement::Impl::implOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls other external methods, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * void GenericDataElement::Impl::implStopOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls other external methods, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericDataElement::Impl::implProcess( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType, ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo, ara::diag::CancellationHandler f_cancellationHandler)
///         * Input: f_requestType[bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType]
///            * ReadDataElement: GenericDataElement_implprocess_async
///            * Invalid: GenericDataElement_implprocess_invalidRequestType
///         * Input: f_requestData[ara::core::Span<const uint8_t>]
///            * Any: GenericDataElement_implprocess_async
///         * Input: f_metaInfo[ const ara::diag::MetaInfo& ]
///            * Any: GenericDataElement_implprocess_async
///         * Input: f_cancellationHandler[ara::diag::CancellationHandler]
///            * Any: GenericDataElement_implprocess_async
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericDataElement::Impl::onReadOperationOutputFutureReady( ara::core::Future<GenericDataElement::OperationOutput> readOperationOutputFuture )
///         * Input: readOperationOutputFuture[ara::core::Future<GenericDataElement::OperationOutput>]
///            * HasValue: GenericDataElement_implprocess_success
///            * HasError: GenericDataElement_implprocess_ReadFromSWC_Error
///            * HasErrorWrongDomain: GenericDataElement_implprocess_ReadFromSWC_Error_Different_Domain
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///@endverbatim
class GenericDataElement_UT
   : public Test
{
public:
   GenericDataElement_UT()
   {
      EXPECT_CALL( *m_udsSkeletonMock, registerHandler ).Times( 1 ).WillRepeatedly(
         [this](auto, auto f_handler)
      {
         m_impl = std::dynamic_pointer_cast<ara::diag::internal::AraUdsServiceHandler>( f_handler );
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::ReadDataElement ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );

      m_genericDataElementmock = std::make_unique<GenericDataElementMock>( m_instSpec );
   }

   AbstractUdsServiceSkeletonFactoryMock&                     m_skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();
   ara::core::InstanceSpecifier                               m_instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock>                   m_udsSkeletonMock = std::make_shared<IUdsServiceSkeletonMock>();
   std::shared_ptr<ara::diag::internal::AraUdsServiceHandler> m_impl;
   std::unique_ptr<GenericDataElementMock>                    m_genericDataElementmock;
};

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GenericDataElement_UT::GenericDataElement_constructor_check
///     :id: TS_UT_GenericDataElement_UT_GenericDataElement_constructor_check
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00934, SWS_AUTOSAR_DIAGNOSTICS_EXT_00907, SWS_AUTOSAR_DIAGNOSTICS_EXT_00935, [[tr_link_pubif_testspec()]]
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
///
///     2. Check that the instance specifier is set to the value given in the constructor.
///
///         **Expected Result:**
///         Instance specifier given to the AraUdsServiceHandler is equal to the one passed in constructor.
/// @endverbatim
TEST_F( GenericDataElement_UT, GenericDataElement_constructor_check )
{
   EXPECT_NE( m_genericDataElementmock, nullptr );
   ASSERT_NE( m_impl, nullptr );
   EXPECT_EQ( m_impl->m_ara_diag_instance_specifier, m_instSpec );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GenericDataElement_UT::GenericDataElement_Offer
///     :id: TS_UT_GenericDataElement_UT_GenericDataElement_Offer
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00938, [[tr_link_pubif_testspec()]]
///
///     Test to check functionality of Offer().
///
///     Test Steps
///     ----------
///
///     1. Call Offer().
///
///         **Expected Result:**
///         Offer() returns a value.
/// @endverbatim
TEST_F( GenericDataElement_UT, GenericDataElement_Offer )
{
   EXPECT_CALL( *m_impl, offer() ).WillOnce( [this]()
   {
      m_impl->implOffer();

      return ara::core::Result<void>::FromValue();
   } );
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );

   auto result = m_genericDataElementmock->Offer();

   EXPECT_TRUE( result.HasValue() );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GenericDataElement_UT::GenericDataElement_Offer_Error
///     :id: TS_UT_GenericDataElement_UT_GenericDataElement_Offer_Error
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00938, [[tr_link_pubif_testspec()]]
///
///     Test Offer() returning an error.
///
///     Test Steps
///     ----------
///
///     1. Call Offer().
///
///         **Expected Result:**
///         Offer() returns an error.
/// @endverbatim
TEST_F( GenericDataElement_UT, GenericDataElement_Offer_Error )
{
   EXPECT_CALL( *m_impl, offer() ).WillOnce( [this]()
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kAlreadyOffered );
   } );
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 0 );

   auto result = m_genericDataElementmock->Offer();

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kAlreadyOffered ) );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GenericDataElement_UT::GenericDataElement_StopOffer
///     :id: TS_UT_GenericDataElement_UT_GenericDataElement_StopOffer
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00939, [[tr_link_pubif_testspec()]]
///
///     Test to check functionality of StopOffer.
///
///     Test Steps
///     ----------
///
///     1. Call StopOffer().
///
///         **Expected Result:**
///         AraUdsServiceHandler::stopOffer() is called.
/// @endverbatim
TEST_F( GenericDataElement_UT, GenericDataElement_StopOffer )
{
   EXPECT_CALL( *m_impl, stopOffer ).WillOnce( [this]()
   {
      m_impl->implStopOffer();
   } );
   EXPECT_CALL( *m_udsSkeletonMock, stopOffer() ).Times( 1 );

   m_genericDataElementmock->StopOffer();
}

/// Test to check behavior of implProcess in case of invalid Request Type.
/// Check that kGeneralReject is returned by process() because request type is not supported
///
/// Test Methods:
/// test_equi_class
TEST_F( GenericDataElement_UT, GenericDataElement_implprocess_invalidRequestType )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier;
   ara::core::Vector<uint8_t>                                   request_data = { 0x00 };

   EXPECT_CALL( *m_genericDataElementmock, ReadGenericDataElement )
   .Times( 0 );

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   auto output = future.get();

   ASSERT_EQ( output.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GenericDataElement_UT::GenericDataElement_implprocess_success
///     :id: TS_UT_GenericDataElement_UT_GenericDataElement_implprocess_success
///     :status: accepted
///     :tags: test_equi_class, test_req_based
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00936, SWS_AUTOSAR_DIAGNOSTICS_EXT_00941, SWS_AUTOSAR_DIAGNOSTICS_EXT_00931, [[tr_link_pubif_testspec()]]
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
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement;
   ara::core::Vector<uint8_t>                                   request_data = { 0x00 };

   ara::core::Vector<std::uint8_t> responseData = { 0x5A, 0x5B };

   EXPECT_CALL( *m_genericDataElementmock, ReadGenericDataElement )
   .WillOnce( [&](auto&, auto)
   {
      bosch::vrte::dia::GenericDataElement::OperationOutput output;
      output.responseData = responseData;

      ara::core::Promise<bosch::vrte::dia::GenericDataElement::OperationOutput> promise;
      promise.set_value( output );

      return promise.get_future();
   } );

   auto processOutput = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GenericDataElement_UT::GenericDataElement_implprocess_async
///     :id: TS_UT_GenericDataElement_UT_GenericDataElement_implprocess_async
///     :status: accepted
///     :tags: test_equi_class, test_req_based
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00936, [[tr_link_pubif_testspec()]]
///
///     Test behaviour of implProcess in case of not yet ready future.
///
///     Test Steps
///     ----------
///
///     1. Call implProcess() and return not ready future.
///
///         **Expected Result:**
///         Returned future is not ready.
///
///     2. Set value on promise.
///
///         **Expected Result:**
///         Future contains data.
/// @endverbatim
TEST_F( GenericDataElement_UT, GenericDataElement_implprocess_async )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement;
   ara::core::Vector<uint8_t>                                   request_data = { 0x00 };

   ara::core::Promise<bosch::vrte::dia::GenericDataElement::OperationOutput> promise;

   EXPECT_CALL( *m_genericDataElementmock, ReadGenericDataElement )
   .WillOnce( [&](auto&, auto)
   {
      return promise.get_future();
   } );

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   EXPECT_FALSE( future.is_ready() );

   ara::core::Vector<std::uint8_t> responseData = { 0x5A, 0x5B };

   promise.set_value( { responseData } );

   ASSERT_TRUE( future.is_ready() );
   auto processOutput = future.get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: GenericDataElement_UT::GenericDataElement_implprocess_ReadFromSWC_Error
///     :id: TS_UT_GenericDataElement_UT_GenericDataElement_implprocess_ReadFromSWC_Error
///     :status: accepted
///     :tags: test_equi_class, test_req_based
///     :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00936, [[tr_link_pubif_testspec()]]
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
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement;
   ara::core::Vector<uint8_t>                                   request_data = { 0x00 };

   EXPECT_CALL( *m_genericDataElementmock, ReadGenericDataElement )
   .WillOnce( [&](auto&, auto)
   {
      ara::core::Promise<bosch::vrte::dia::GenericDataElement::OperationOutput> promise;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kInvalidKey );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kInvalidKey );
}

/// Test behavior of implProcess in case if error returned from application is of different error domain.
/// Check that kGeneralReject is returned by process() because request type is not supported
///
/// Test Methods:
/// test_equi_class
TEST_F( GenericDataElement_UT, GenericDataElement_implprocess_ReadFromSWC_Error_Different_Domain )
{
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement;
   ara::core::Vector<uint8_t>                                   request_data = { 0x00 };

   EXPECT_CALL( *m_genericDataElementmock, ReadGenericDataElement )
   .WillOnce( [&](auto&, auto)
   {
      ara::core::Promise<bosch::vrte::dia::GenericDataElement::OperationOutput> promise;
      promise.SetError( ara::core::FutureErrorDomain::Errc::future_already_retrieved );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}
