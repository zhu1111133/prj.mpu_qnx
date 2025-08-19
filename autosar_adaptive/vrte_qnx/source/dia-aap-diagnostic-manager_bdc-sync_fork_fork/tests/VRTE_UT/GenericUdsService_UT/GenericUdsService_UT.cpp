//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "GenericUdsServiceMock.h"

#include <ara/core/future.h>
#include <ara/core/vector.h>
#include <ara/diag/cancellation_handler.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/internal/AraUdsServiceHandler.h>
#include <ara/diag/meta_info.h>

#include <gtest/gtest.h>
#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactoryMock.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeletonMock.h>

using ::testing::_;

using bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType;

namespace {

/// Returns true if the input spans point to the same memory
bool areSpansIdentical( ara::core::Span<const std::uint8_t> arg, ara::core::Span<const std::uint8_t> other )
{
   return arg.data() == other.data() && arg.size() == other.size();
}

/// Matches if the span points to the same memory
::testing::Matcher<ara::core::Span<const std::uint8_t>> SpanIdentical( ara::core::Span<const std::uint8_t> other )
{
   return ::testing::Truly( [other](ara::core::Span<const std::uint8_t> arg)
      {
         return areSpansIdentical( arg, other );
      } );
}

}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericUdsService_UT
///    :id: GenericUdsService_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * GenericUDSService::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericUDSService* interface_obj )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameters, it just initializes some members and calls other external methods,
///              therefore equivalence classes/boundary test technique could not be applied.
///
///      * void GenericUDSService::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameter, it just passes it to other method calls, therefore equivalence classes/boundary
///              test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void GenericUDSService::Impl::implOffer()
///         *Test techniques rationale:*
///            * the method has no input parameters, therefore equivalence classes/boundary test technique could not be applied.
///
///      * void GenericUDSService::Impl::implStopOffer()
///         *Test techniques rationale:*
///            * the method has no input parameters, therefore equivalence classes/boundary test technique could not be applied.
///
///      * ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericUDSService::Impl::implProcess( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType, ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo, ara::diag::CancellationHandler f_cancellationHandler )
///         * Input: f_requestType[bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType]
///            * GenericService: GenericUdsService_Implprocess_Read
///            * Invalid: GenericUdsService_Implprocess_InvalidRequestType
///         * Input: f_requestData.size()[size_t]
///            * 0: GenericUdsService_Implprocess_Invalid_RequestData_Size
///            * [GENERIC_UDS_SERVICE_MSG_DATA_OFFSET..SIZE_MAX]
///               * GENERIC_UDS_SERVICE_MSG_DATA_OFFSET: GenericUdsService_Implprocess_Read
///         * Input: f_metaInfo[ const ara::diag::MetaInfo& ]
///            * Any: GenericUdsService_Implprocess_Read
///         * Input: f_cancellationHandler[ara::diag::CancellationHandler]
///            * Any: GenericUdsService_Implprocess_Read
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericUDSService::Impl::onGenericServiceOutputFutureReady( ara::core::Future<GenericUDSService::OperationOutput> genericServiceOutputFuture )
///         * Input: genericServiceOutputFuture[ara::core::Future<GenericUDSService::OperationOutput>]
///            * HasValue: GenericUdsService_Implprocess_Read
///            * HasError: GenericUdsService_Implprocess_GenericUdsService_Error
///            * HasError_WrongDomain: GenericUdsService_Implprocess_GenericUdsService_WrongDomainError
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///@endverbatim
class GenericUdsService_UT
   : public ::testing::Test
{
public:
   GenericUdsService_UT()
   {
      EXPECT_CALL( *m_udsSkeletonMock, registerHandler ).Times( 1 ).WillRepeatedly(
         [this](auto, auto f_handler)
      {
         m_impl = std::dynamic_pointer_cast<ara::diag::internal::AraUdsServiceHandler>( f_handler );
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::GenericService ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );

      m_genericUDSServiceMock = std::make_unique<GenericUDSServiceMock>( m_instSpec );
   }

   AbstractUdsServiceSkeletonFactoryMock&                     m_skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();
   ara::core::InstanceSpecifier                               m_instSpec { "unknown" };
   std::shared_ptr<IUdsServiceSkeletonMock>                   m_udsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };
   std::shared_ptr<ara::diag::internal::AraUdsServiceHandler> m_impl;
   std::unique_ptr<GenericUDSServiceMock>                     m_genericUDSServiceMock;
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericUdsService_UT::GenericUDSServiceImpl_And_GenericUDSService_constructor
///    :id: TS_UT_GenericUdsService_UT_GenericUDSServiceImpl_And_GenericUDSService_constructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00602, SWS_DM_00616, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of GenericUdsService class can be created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of GenericUdsService class passing a valid instance specifier.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the GenericUdsService instance is created and the instance specifier is initalized.
///
///    Test Steps
///    ----------
///
///    1. Verify that that class method AraComUdsServiceSkeletonFactory::getSkeleton() is called once.
///    2. Check that the GenericUdsService instance is correctly created and the instance specifier is initalized.
///@endverbatim
TEST_F( GenericUdsService_UT, GenericUDSServiceImpl_And_GenericUDSService_constructor )
{
   EXPECT_NE( m_genericUDSServiceMock, nullptr );
   ASSERT_NE( m_impl, nullptr );
   EXPECT_EQ( m_impl->m_ara_diag_instance_specifier, m_instSpec );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericUdsService_UT::GenericUdsService_Offer
///    :id: TS_UT_GenericUdsService_UT_GenericUdsService_Offer
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00602, SWS_DM_00619, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Offer API of GenericUdsService class when the interface is not offered yet.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the GenericUdsService class and call the Offer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the interface is offered on calling the Offer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of GenericUdsService class.
///    2. Call Offer API and verify that a valid result is received.
///@endverbatim
TEST_F( GenericUdsService_UT, GenericUdsService_Offer )
{
   EXPECT_CALL( *m_impl, offer() ).WillOnce( [this]()
   {
      m_impl->implOffer();

      return ara::core::Result<void>::FromValue();
   } );
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 1 );

   auto result = m_genericUDSServiceMock->Offer();

   EXPECT_TRUE( result.HasValue() );
}

/// Test Offer() returning an error.
///
/// Test Methods:
/// test_interface
TEST_F( GenericUdsService_UT, GenericUdsService_Offer_Error )
{
   EXPECT_CALL( *m_impl, offer() ).WillOnce( [this]()
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kAlreadyOffered );
   } );
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 0 );

   auto result = m_genericUDSServiceMock->Offer();

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kAlreadyOffered ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericUdsService_UT::GenericUdsService_StopOffer
///    :id: TS_UT_GenericUdsService_UT_GenericUdsService_StopOffer
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00602, SWS_DM_00620, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the StopOffer API of GenericUdsService class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the GenericUdsService class and call the StopOffer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that interface is unoffered when calling the StopOffer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of GenericUdsService class.
///    2. Call StopOffer API and verify that a valid result is received.
///@endverbatim
TEST_F( GenericUdsService_UT, GenericUdsService_StopOffer )
{
   EXPECT_CALL( *m_impl, stopOffer ).WillOnce( [this]()
   {
      m_impl->implStopOffer();
   } );
   EXPECT_CALL( *m_udsSkeletonMock, stopOffer() ).Times( 1 );

   m_genericUDSServiceMock->StopOffer();
}

/// Check that we get an error when GenericUdsServiceImpl::process() is called with an invalid requestData size.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( GenericUdsService_UT, GenericUdsService_Implprocess_Invalid_RequestData_Size )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t> request_data {};

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

/// Check that we get an error when GenericUdsServiceImpl::process() is called without generic UDS service id.
///
/// Test Methods:
/// test_equi_class
TEST_F( GenericUdsService_UT, GenericUdsService_Implprocess_InvalidRequestType )
{
   UdsServiceRequestType      request_type { (UdsServiceRequestType) 0xFF };            // invalid
   ara::core::Vector<uint8_t> request_data { 0x5A, 0x01, 0x02, 0xFF, 0xFF };

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Check that HandleMessage is succesfully called when all correct parameters are given.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( GenericUdsService_UT, GenericUdsService_Implprocess_Read )
{
   UdsServiceRequestType               request_type { UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t>          data { 0x10, 0x01 };
   ara::core::Span<const std::uint8_t> request_data { data };
   auto                                payload = request_data.subspan( 1 );

   ara::core::Vector<std::uint8_t> responseData { 0x50, 0x01, 0x00, 0x32, 0x01, 0xF4 };

   EXPECT_CALL( *m_genericUDSServiceMock, HandleMessage( 0x10, SpanIdentical( payload ), _, _ ) )
   .WillOnce( [&](auto, auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::GenericUDSService::OperationOutput> promise;
      promise.set_value( { responseData } );

      return promise.get_future();
   } );

   auto processOutput = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// Check that service generic UDS returns an error when the application returns an error.
///
/// Test Methods:
/// test_equi_class
TEST_F( GenericUdsService_UT, GenericUdsService_Implprocess_GenericUdsService_Error )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t> request_data { 0x10, 0x01 };

   EXPECT_CALL( *m_genericUDSServiceMock, HandleMessage( 0x10, _, _, _ ) )
   .WillOnce( [&](auto, auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::GenericUDSService::OperationOutput> promise;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kBrakeSwitchNotClosed );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kBrakeSwitchNotClosed );
}

/// Check that service generic UDS returns an error when the application returns an error.
///
/// Test Methods:
/// test_equi_class
TEST_F( GenericUdsService_UT, GenericUdsService_Implprocess_GenericUdsService_WrongDomainError )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::GenericService };
   ara::core::Vector<uint8_t> request_data { 0x10, 0x01 };

   EXPECT_CALL( *m_genericUDSServiceMock, HandleMessage( 0x10, _, _, _ ) )
   .WillOnce( [&](auto, auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::GenericUDSService::OperationOutput> promise;
      promise.SetError( ara::core::FutureErrorDomain::Errc::future_already_retrieved );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}
