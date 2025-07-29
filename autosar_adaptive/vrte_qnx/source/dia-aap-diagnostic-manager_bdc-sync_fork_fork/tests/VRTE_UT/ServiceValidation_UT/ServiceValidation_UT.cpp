//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ServiceValidationMock.h"

#include <ara/core/promise.h>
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

namespace {

using bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType;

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
///.. test_spec:: ServiceValidation_UT
///    :id: ServiceValidation_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * ServiceValidation::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, ServiceValidation* interface_obj )
///         * Input: ara_diag_instance_specifier[const ara::core::InstanceSpecifier&]
///            * Any: ServiceValidationImpl_And_ServiceValidation_constructor
///         * Input: interface_obj[ServiceValidation*]
///            * Any: ServiceValidationImpl_And_ServiceValidation_constructor
///         * Input: serviceValidationValidateSkeleton[std::shared_ptr<IUdsServiceSkeleton>]
///            * Valid: ServiceValidationImpl_And_ServiceValidation_constructor
///            * nullptr: ServiceValidation_constructor_validateSkeletonNullptr
///         * Input: serviceValidationConfirmationSkeleton[std::shared_ptr<IUdsServiceSkeleton>]
///            * Valid: ServiceValidationImpl_And_ServiceValidation_constructor
///            * nullptr: ServiceValidation_constructor_confirmationSkeletonNullptr
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not use numeric values.
///
///      * void ServiceValidation::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameter, it just passes it to other method calls, therefore equivalence classes/boundary
///              test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void ServiceValidation::Impl::implOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls other external methods, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * void ServiceValidation::Impl::implStopOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls other external methods, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> ServiceValidation::Impl::implProcess( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType, ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo, ara::diag::CancellationHandler f_cancellationHandler )
///         * Input: f_requestType[bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType]
///            * Validate: ServiceValidationImpl_ImplProcess_Validate_ReturnPositive
///            * Confirmation: ServiceValidationImpl_ImplProcess_Confirmation_ReturnPositive
///            * Invalid: ServiceValidationImpl_ImplProcess_RequestInvalid
///         * Input: f_requestData.empty()[bool]
///            * false: ServiceValidationImpl_ImplProcess_Validate_ReturnPositive
///            * true: ServiceValidationImpl_ImplProcess_RequestDataEmpty
///         * Input: f_metaInfo[const ara::diag::MetaInfo&]
///            * Any: ServiceValidationImpl_ImplProcess_Validate_ReturnPositive
///         * Input: f_cancellationHandler[ara::diag::CancellationHandler]
///            * Any: ServiceValidationImpl_ImplProcess_Confirmation_ReturnPositive
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> ServiceValidation::Impl::onValidateOperationOutputFutureReady( ara::core::Future<void> validateOperationOutputFuture )
///         * Input: validateOperationOutputFuture[ara::core::Future<void>]
///            * HasValue: ServiceValidationImpl_ImplProcess_Validate_ReturnPositive
///            * HasError: ServiceValidationImpl_ImplProcess_Validate_ReturnNRC_DiagUdsNrcErrc
///            * HasError_WrongDomain: ServiceValidationImpl_ImplProcess_Validate_ReturnNRC_NotDiagUdsNrcErrc
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> ServiceValidation::Impl::onConfirmationOperationOutputFutureReady( ara::core::Future<void> confirmationOperationOutputFuture )
///         * Input: confirmationOperationOutputFuture[ara::core::Future<void>]
///            * HasValue: ServiceValidationImpl_ImplProcess_Confirmation_ReturnPositive
///            * HasError: ServiceValidationImpl_ImplProcess_Confirmation_ReturnNRC_DiagUdsNrcErrc
///            * HasError_WrongDomain: ServiceValidationImpl_ImplProcess_Confirmation_ReturnNRC_NotDiagUdsNrcErrc
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Future<void> ServiceValidation::Validate( ara::core::Span<const std::uint8_t>, const MetaInfo& )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameters, therefore equivalence classes/boundary test technique could not be applied.
///
///      * ara::core::Future<void> ServiceValidation::Confirmation( ara::diag::ConfirmationStatusType, const MetaInfo& )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameters, therefore equivalence classes/boundary test technique could not be applied.
///
///@endverbatim
class ServiceValidation_UT
   : public ::testing::Test
{
public:
   ServiceValidation_UT()
   {
      EXPECT_CALL( *m_udsSkeletonMock, registerHandler ).Times( 2 ).WillRepeatedly(
         [this](auto, auto f_handler)
      {
         m_impl = std::dynamic_pointer_cast<ara::diag::internal::AraUdsServiceHandler>( f_handler );
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::Validate ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::Confirmation ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );

      m_serviceValidationMock = std::make_unique<ServiceValidationMock>( m_instanceSpecifier );
   }

   AbstractUdsServiceSkeletonFactoryMock&                     m_skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();
   ara::core::InstanceSpecifier                               m_instanceSpecifier { "dummy" };
   std::shared_ptr<IUdsServiceSkeletonMock>                   m_udsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };
   std::shared_ptr<ara::diag::internal::AraUdsServiceHandler> m_impl;
   std::unique_ptr<ServiceValidationMock>                     m_serviceValidationMock;
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ServiceValidation_UT::ServiceValidationImpl_And_ServiceValidation_constructor
///    :id: TS_UT_ServiceValidation_UT_ServiceValidationImpl_And_ServiceValidation_constructor
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00771, SWS_DM_00772, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of ServiceValidation class can be created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of ServiceValidation class passing a valid instance specifier.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the ServiceValidation instance is created and the instance specifier is initalized.
///
///    Test Steps
///    ----------
///
///    1. Verify that AraComUdsServiceSkeletonFactory::getSkeleton() is called 2 times for Validate and Confirmation.
///    2. Check that the ServiceValidation instance is correctly created and the instance specifier is initalized.
///@endverbatim
TEST_F( ServiceValidation_UT, ServiceValidationImpl_And_ServiceValidation_constructor )
{
   // The other checks required by the constructor call are added in the constructor of the test class.
   EXPECT_NE( m_serviceValidationMock, nullptr );
   EXPECT_EQ( m_impl->m_ara_diag_instance_specifier, m_instanceSpecifier );
}

/// Check that constructor aborts if serviceValidationValidateSkeleton is nullptr.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( ServiceValidation_Constructor_UT, ServiceValidation_constructor_validateSkeletonNullptr )
{
   AbstractUdsServiceSkeletonFactoryMock&   skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();;
   ara::core::InstanceSpecifier             instanceSpecifier { "dummy" };
   std::shared_ptr<IUdsServiceSkeletonMock> udsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_DEATH(
   {
      EXPECT_CALL( *udsSkeletonMock, registerHandler ).Times( 0 );

      EXPECT_CALL( skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::Validate ) )
      .WillOnce( [&](auto&, auto)
      {
         return nullptr;
      } );

      EXPECT_CALL( skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::Confirmation ) )
      .WillOnce( [&](auto&, auto)
      {
         return udsSkeletonMock;
      } );

      ServiceValidationMock serviceValidationMock{ instanceSpecifier };
   },
      "SkeletonFactory returned nullptr!" );
}

/// Check that constructor aborts if serviceValidationConfirmationSkeleton is nullptr.
///
/// Test Methods:
/// test_equi_class, test_interface
TEST( ServiceValidation_Constructor_UT, ServiceValidation_constructor_confirmationSkeletonNullptr )
{
   AbstractUdsServiceSkeletonFactoryMock&   skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();;
   ara::core::InstanceSpecifier             instanceSpecifier { "dummy" };
   std::shared_ptr<IUdsServiceSkeletonMock> udsSkeletonMock { std::make_shared<IUdsServiceSkeletonMock>() };

   EXPECT_DEATH(
   {
      EXPECT_CALL( *udsSkeletonMock, registerHandler ).Times( 0 );

      EXPECT_CALL( skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::Validate ) )
      .WillOnce( [&](auto&, auto)
      {
         return udsSkeletonMock;
      } );

      EXPECT_CALL( skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::Confirmation ) )
      .WillOnce( [&](auto&, auto)
      {
         return nullptr;
      } );

      ServiceValidationMock serviceValidationMock{ instanceSpecifier };
   },
      "SkeletonFactory returned nullptr!" );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ServiceValidation_UT::ServiceValidation_Offer
///    :id: TS_UT_ServiceValidation_UT_ServiceValidation_Offer
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00771, SWS_DM_00776, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Offer API of ServiceValidation class when the interface is not offered yet.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the ServiceValidation class and call the Offer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the interface is offered on calling the Offer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of ServiceValidation class.
///    2. Call Offer API and verify that a valid result is received.
///@endverbatim
TEST_F( ServiceValidation_UT, ServiceValidation_Offer )
{
   EXPECT_CALL( *m_impl, offer() ).WillOnce( [this]()
   {
      m_impl->implOffer();

      return ara::core::Result<void>::FromValue();
   } );
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );

   auto result = m_serviceValidationMock->Offer();

   EXPECT_TRUE( result.HasValue() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ServiceValidation_UT::ServiceValidation_Offer_Error
///    :id: TS_UT_ServiceValidation_UT_ServiceValidation_Offer_Error
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00771, SWS_DM_00776, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Offer API of ServiceValidation class when the interface is already offered.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the ServiceValidation class, instruct the impl mock to return kAlreadyOffered and then call the Offer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kAlreadyOffered error can be returned when the interface is already offered.
///
///    Test Steps
///    ----------
///
///    1. Create instance of ServiceValidation class.
///    2. Call Offer API and verify that kAlreadyOffered is returned.
///@endverbatim
TEST_F( ServiceValidation_UT, ServiceValidation_Offer_Error )
{
   EXPECT_CALL( *m_impl, offer() ).WillOnce( [this]()
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kAlreadyOffered );
   } );
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 0 );

   auto result = m_serviceValidationMock->Offer();

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kAlreadyOffered ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ServiceValidation_UT::ServiceValidation_StopOffer
///    :id: TS_UT_ServiceValidation_UT_ServiceValidation_StopOffer
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00771, SWS_DM_00777, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the StopOffer API of ServiceValidation class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the ServiceValidation class and call the StopOffer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that interface is unoffered when calling the StopOffer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of ServiceValidation class.
///    2. Call StopOffer API and verify that a valid result is received.
///@endverbatim
TEST_F( ServiceValidation_UT, ServiceValidation_StopOffer )
{
   EXPECT_CALL( *m_impl, stopOffer ).WillOnce( [this]()
   {
      m_impl->implStopOffer();
   } );
   EXPECT_CALL( *m_udsSkeletonMock, stopOffer() ).Times( 2 );

   m_serviceValidationMock->StopOffer();
}

/// Check that Validate is successfully called when all correct parameters are given.
///
/// Test Methods:
/// test_equi_class
TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Validate_ReturnPositive )
{
   UdsServiceRequestType          requestType = UdsServiceRequestType::Validate;
   ara::core::Vector<uint8_t>     data        = { 0x10, 0x02 };
   ara::core::Span<const uint8_t> requestData( data );

   // This also ensures that we have zero copy.
   // Span is not only equal but also points to the same memory.
   EXPECT_CALL( *m_serviceValidationMock, Validate( SpanIdentical( requestData ), _ ) )
   .WillOnce( [&](auto, auto&)
   {
      ara::core::Promise<void> promise;
      promise.set_value();

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( requestType, requestData, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
}

/// Check that Confirmation is successfully called when all correct parameters are given.
///
/// Test Methods:
/// test_equi_class
TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Confirmation_ReturnPositive )
{
   UdsServiceRequestType      requestType = UdsServiceRequestType::Confirmation;
   ara::core::Vector<uint8_t> requestData = { 0x01 };

   EXPECT_CALL( *m_serviceValidationMock, Confirmation( ara::diag::ConfirmationStatusType::kResPosNotOk, _ ) )
   .WillOnce( [&](auto, auto&)
   {
      ara::core::Promise<void> promise;
      promise.set_value();

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( requestType, requestData, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
}

/// Check that Validate returns an error when the application returns an error.
///
/// Test Methods:
/// test_equi_class
TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Validate_ReturnNRC_DiagUdsNrcErrc )
{
   UdsServiceRequestType      requestType = UdsServiceRequestType::Validate;
   ara::core::Vector<uint8_t> requestData = { 0x10, 0x02 };

   EXPECT_CALL( *m_serviceValidationMock, Validate )
   .WillOnce( [&](auto, auto&)
   {
      ara::core::Promise<void> promise;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kNoProcessingNoResponse );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( requestType, requestData, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kNoProcessingNoResponse );
}

/// Check that Confirmation returns an error when the application returns an error.
///
/// Test Methods:
/// test_equi_class
TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Confirmation_ReturnNRC_DiagUdsNrcErrc )
{
   UdsServiceRequestType      requestType = UdsServiceRequestType::Confirmation;
   ara::core::Vector<uint8_t> requestData = { 0x01 };

   EXPECT_CALL( *m_serviceValidationMock, Confirmation )
   .WillOnce( [&](auto, auto&)
   {
      ara::core::Promise<void> promise;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kNoProcessingNoResponse );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( requestType, requestData, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kNoProcessingNoResponse );
}

/// Check that Validate returns an error when the application returns a different domain error.
///
/// Test Methods:
/// test_equi_class
TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Validate_ReturnNRC_NotDiagUdsNrcErrc )
{
   UdsServiceRequestType      requestType = UdsServiceRequestType::Validate;
   ara::core::Vector<uint8_t> requestData = { 0x10, 0x02 };

   EXPECT_CALL( *m_serviceValidationMock, Validate )
   .WillOnce( [&](auto, auto&)
   {
      ara::core::Promise<void> promise;
      promise.SetError( ara::core::FutureErrorDomain::Errc::future_already_retrieved );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( requestType, requestData, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Check that Confirmation returns an error when the application returns a different domain error.
///
/// Test Methods:
/// test_equi_class
TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Confirmation_ReturnNRC_NotDiagUdsNrcErrc )
{
   UdsServiceRequestType      requestType = UdsServiceRequestType::Confirmation;
   ara::core::Vector<uint8_t> requestData = { 0x01 };

   EXPECT_CALL( *m_serviceValidationMock, Confirmation )
   .WillOnce( [&](auto, auto&)
   {
      ara::core::Promise<void> promise;
      promise.SetError( ara::core::FutureErrorDomain::Errc::future_already_retrieved );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( requestType, requestData, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Check that we get an error when ServiceValidation::Impl::implProcess() is called with an invalid request type.
///
/// Test Methods:
/// test_equi_class
TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_RequestInvalid )
{
   UdsServiceRequestType      requestType = UdsServiceRequestType::ReadDataByIdentifier;
   ara::core::Vector<uint8_t> requestData = { 0x10, 0x02 };

   ASSERT_EQ( m_impl->implProcess( requestType, requestData, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Check that we get an error when ServiceValidation::Impl::implProcess is called with an invalid requestData size.
///
/// Test Methods:
/// test_equi_class
TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_RequestDataEmpty )
{
   UdsServiceRequestType      requestType = UdsServiceRequestType::Validate;
   ara::core::Vector<uint8_t> requestData;

   ASSERT_EQ( m_impl->implProcess( requestType, requestData, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ServiceValidation_UT::ServiceValidationImpl_ImplProcess_ValidateNotImplemented
///    :id: TS_UT_ServiceValidation_UT_ServiceValidationImpl_ImplProcess_ValidateNotImplemented
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00771, SWS_DM_00774, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the default implementation of the Validate API of ServiceValidation class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the ServiceValidation class and call the Validate API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kPositiveResponse is returned.
///
///    Test Steps
///    ----------
///
///    1. Create instance of ServiceValidation class.
///    2. Call Validate API and verify that kPositiveResponse is received.
///@endverbatim
TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_ValidateNotImplemented )
{
   // prepare
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler )
   .WillRepeatedly( [this](auto, auto f_handler)
   {
      m_impl = std::dynamic_pointer_cast<ara::diag::internal::AraUdsServiceHandler>( f_handler );
   } );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton )
   .WillRepeatedly( [this](auto&, auto)
   {
      return m_udsSkeletonMock;
   } );

   ara::diag::ServiceValidation serviceValidationMock( m_instanceSpecifier );

   // test execute
   UdsServiceRequestType      requestType = UdsServiceRequestType::Validate;
   ara::core::Vector<uint8_t> requestData = { 0x10, 0x02 };

   ASSERT_EQ( m_impl->implProcess( requestType, requestData, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ServiceValidation_UT::ServiceValidationImpl_ImplProcess_ConfirmationNotImplemented
///    :id: TS_UT_ServiceValidation_UT_ServiceValidationImpl_ImplProcess_ConfirmationNotImplemented
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00771, SWS_DM_00775, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the default implementation of the Confirmation API of ServiceValidation class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the ServiceValidation class and call the Confirmation API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kPositiveResponse is returned.
///
///    Test Steps
///    ----------
///
///    1. Create instance of ServiceValidation class.
///    2. Call Confirmation API and verify that kPositiveResponse is received.
///@endverbatim
TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_ConfirmationNotImplemented )
{
   // prepare
   EXPECT_CALL( *m_udsSkeletonMock, registerHandler )
   .WillRepeatedly( [this](auto, auto f_handler)
   {
      m_impl = std::dynamic_pointer_cast<ara::diag::internal::AraUdsServiceHandler>( f_handler );
   } );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton )
   .WillRepeatedly( [this](auto&, auto)
   {
      return m_udsSkeletonMock;
   } );

   ara::diag::ServiceValidation serviceValidationMock( m_instanceSpecifier );

   // test execute
   UdsServiceRequestType      requestType = UdsServiceRequestType::Confirmation;
   ara::core::Vector<uint8_t> requestData = { 0x01 };

   ASSERT_EQ( m_impl->implProcess( requestType, requestData, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
}
