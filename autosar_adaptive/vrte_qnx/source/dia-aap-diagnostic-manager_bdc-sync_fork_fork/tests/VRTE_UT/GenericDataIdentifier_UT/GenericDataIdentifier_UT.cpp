//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "GenericDataIdentifierMock.h"

#include <ara/core/future.h>
#include <ara/diag/cancellation_handler.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/internal/AraUdsServiceHandler.h>
#include <ara/diag/meta_info.h>

#include <gtest/gtest.h>
#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactoryMock.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeletonMock.h>

using ::testing::_;
using ::testing::Test;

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
///.. test_spec:: GenericDataIdentifier_UT
///    :id: GenericDataIdentifier_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * GenericDataIdentifier::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericDataIdentifier* interface_obj )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameters, it just initializes some members and calls other external methods,
///              therefore equivalence classes/boundary test technique could not be applied.
///
///      * void GenericDataIdentifier::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameter, it just passes it to other method calls, therefore equivalence classes/boundary
///              test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void GenericDataIdentifier::Impl::implOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls other external methods, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * void GenericDataIdentifier::Impl::implStopOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls other external methods, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericDataIdentifier::Impl::implProcess( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType, ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo, ara::diag::CancellationHandler f_cancellationHandler )
///         * Input: f_requestType[bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType]
///            * ReadDataByIdentifier: GenericDataIdentifier_Implprocess_Read
///            * WriteDataByIdentifier: GenericDataIdentifier_Implprocess_Write_RequestDataCheck
///            * Invalid: GenericDataIdentifier_Implprocess_InvalidRequestType
///         * Input: f_requestData.size()[size_t]
///            * [0, DATA_IDENTIFIER_MSG_MIN_LENGTH - 1]:
///               * DATA_IDENTIFIER_MSG_MIN_LENGTH - 1: GenericDataIdentifier_Implprocess_Read_Invalid_RequestData_Size
///            * DATA_IDENTIFIER_MSG_MIN_LENGTH: GenericDataIdentifier_Implprocess_Read, GenericDataIdentifier_Implprocess_Write_Invalid_RequestData_Size
///            * WDBI_MSG_MIN_LENGTH: GenericDataIdentifier_Implprocess_Write_Error
///            * [WDBI_MSG_MIN_LENGTH + 1, SIZE_MAX]:
///               * WDBI_MSG_MIN_LENGTH + 1: GenericDataIdentifier_Implprocess_Write_RequestDataCheck
///         * Input: f_metaInfo[const ara::diag::MetaInfo&]
///            * Any: GenericDataIdentifier_Implprocess_Read
///         * Input: f_cancellationHandler[ara::diag::CancellationHandler]
///            * Any: GenericDataIdentifier_Implprocess_Write_RequestDataCheck
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericDataIdentifier::Impl::onReadOperationOutputFutureReady( ara::core::Future<GenericDataIdentifier::OperationOutput> readOperationOutputFuture )
///         * Input: readOperationOutputFuture[ara::core::Future<GenericDataIdentifier::OperationOutput>]
///            * HasValue: GenericDataIdentifier_Implprocess_Read
///            * HasError: GenericDataIdentifier_Implprocess_Read_Error
///            * HasError_WrongDomain: GenericDataIdentifier_Implprocess_Read_WrongDomainError
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericDataIdentifier::Impl::onWriteOperationOutputFutureReady( ara::core::Future<void> writeOperationOutputFuture )
///         * Input: writeOperationOutputFuture[ara::core::Future<void>]
///            * HasValue: GenericDataIdentifier_Implprocess_Write_RequestDataCheck
///            * HasError: GenericDataIdentifier_Implprocess_Write_Error
///            * HasError_WrongDomain: GenericDataIdentifier_Implprocess_Write_WrongDomainError
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Future<void> GenericDataIdentifier::Write( std::uint16_t, ara::core::Span<const std::uint8_t>, const MetaInfo&, ara::diag::CancellationHandler )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameters, it just returns an error, therefore equivalence classes/boundary test technique could not be applied.
///
///@endverbatim
class GenericDataIdentifier_UT
   : public Test
{
public:
   GenericDataIdentifier_UT()
   {
      EXPECT_CALL( *m_udsSkeletonMock, registerHandler ).Times( 2 ).WillRepeatedly(
         [this](auto, auto f_handler)
      {
         m_impl = std::dynamic_pointer_cast<ara::diag::internal::AraUdsServiceHandler>( f_handler );
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::ReadDataByIdentifier ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::WriteDataByIdentifier ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );

      m_genericDataIdentifierMock = std::make_unique<GenericDataIdentifierMock>( m_instSpec );
   }

   AbstractUdsServiceSkeletonFactoryMock&                     m_skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();
   ara::core::InstanceSpecifier                               m_instSpec { "RbdiagUdsservicesTestApp/PPort_DidVIN" };
   std::shared_ptr<IUdsServiceSkeletonMock>                   m_udsSkeletonMock = std::make_shared<IUdsServiceSkeletonMock>();
   std::shared_ptr<ara::diag::internal::AraUdsServiceHandler> m_impl;
   std::unique_ptr<GenericDataIdentifierMock>                 m_genericDataIdentifierMock;
};

class GenericDataIdentifierReadOnly_UT
   : public GenericDataIdentifier_UT
{
public:
   GenericDataIdentifierReadOnly_UT()
   {
      EXPECT_CALL( *m_udsSkeletonMock, registerHandler ).Times( 2 ).WillRepeatedly(
         [this](auto, auto f_handler)
      {
         m_impl = std::dynamic_pointer_cast<ara::diag::internal::AraUdsServiceHandler>( f_handler );
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::ReadDataByIdentifier ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::WriteDataByIdentifier ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );

      m_genericDataIdentifierMock = std::make_unique<GenericDataIdentifierReadOnlyMock>( m_instSpec );
   }

   std::unique_ptr<GenericDataIdentifierReadOnlyMock> m_genericDataIdentifierMock;
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericDataIdentifier_UT::GenericDataIdentifierImpl_And_GenericDataIdentifier_constructor
///    :id: TS_UT_GenericDataIdentifier_UT_GenericDataIdentifierImpl_And_GenericDataIdentifier_constructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00607, SWS_DM_00634, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of GenericDataIdentifier class can be created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of GenericDataIdentifier class passing a valid instance specifier.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the GenericDataIdentifier instance is created and the instance specifier is initalized.
///
///    Test Steps
///    ----------
///
///    1. Verify that AraComUdsServiceSkeletonFactory::getSkeleton() is called 2 times for RDBI and WDBI.
///    2. Check that the GenericDataIdentifier instance is correctly created and the instance specifier is initalized.
///@endverbatim
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifierImpl_And_GenericDataIdentifier_constructor )
{
   // The other checks required by the constructor call are added in the constructor of the test class.
   EXPECT_NE( m_genericDataIdentifierMock, nullptr );
   ASSERT_NE( m_impl, nullptr );
   EXPECT_EQ( m_impl->m_ara_diag_instance_specifier, m_instSpec );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericDataIdentifier_UT::GenericDataIdentifier_Offer
///    :id: TS_UT_GenericDataIdentifier_UT_GenericDataIdentifier_Offer
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00607, SWS_DM_00638, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Offer API of GenericDataIdentifier class when the interface is not offered yet.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the GenericDataIdentifier class and call the Offer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the interface is offered on calling the Offer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of GenericDataIdentifier class.
///    2. Call Offer API and verify that a valid result is received.
///@endverbatim
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Offer )
{
   EXPECT_CALL( *m_impl, offer() ).WillOnce( [this]()
   {
      m_impl->implOffer();

      return ara::core::Result<void>::FromValue();
   } );
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 2 );

   auto result = m_genericDataIdentifierMock->Offer();

   EXPECT_TRUE( result.HasValue() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericDataIdentifier_UT::GenericDataIdentifier_Offer_Error
///    :id: TS_UT_GenericDataIdentifier_UT_GenericDataIdentifier_Offer_Error
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00607, SWS_DM_00638, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Offer API of GenericDataIdentifier class when the interface is already offered.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the GenericDataIdentifier class, instruct the impl mock to return kAlreadyOffered and then call the Offer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kAlreadyOffered error can be returned when the interface is already offered.
///
///    Test Steps
///    ----------
///
///    1. Create instance of GenericDataIdentifier class.
///    2. Call Offer API and verify that kAlreadyOffered is returned.
///@endverbatim
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Offer_Error )
{
   EXPECT_CALL( *m_impl, offer() ).WillOnce( [this]()
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kAlreadyOffered );
   } );
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 0 );

   auto result = m_genericDataIdentifierMock->Offer();

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kAlreadyOffered ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericDataIdentifier_UT::GenericDataIdentifier_StopOffer
///    :id: TS_UT_GenericDataIdentifier_UT_GenericDataIdentifier_StopOffer
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00607, SWS_DM_00639, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the StopOffer API of GenericDataIdentifier class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the GenericDataIdentifier class and call the StopOffer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that interface is unoffered when calling the StopOffer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of GenericDataIdentifier class.
///    2. Call StopOffer API and verify that a valid result is received.
///@endverbatim
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_StopOffer )
{
   EXPECT_CALL( *m_impl, stopOffer ).WillOnce( [this]()
   {
      m_impl->implStopOffer();
   } );
   EXPECT_CALL( *m_udsSkeletonMock, stopOffer() ).Times( 2 );

   m_genericDataIdentifierMock->StopOffer();
}

/// Check that we get an error when GenericDataIdentifierImpl::process() is called without RBDI or WDBI service id.
///
/// Test Methods:
/// test_equi_class
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_InvalidRequestType )
{
   UdsServiceRequestType      request_type { (UdsServiceRequestType) 0xFFU };            // invalid
   ara::core::Vector<uint8_t> request_data { 0x5AU, 0x01U, 0x02U, 0xFFU, 0xFFU };

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Check that RDBI is succesfully called when all correct parameters are given.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Read )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::ReadDataByIdentifier };
   ara::core::Vector<uint8_t> request_data { 0x22U, 0x01U, 0x02U };

   ara::core::Vector<std::uint8_t> responseData { 0x5AU, 0x5BU };

   EXPECT_CALL( *m_genericDataIdentifierMock, Read( 0x0102U, _, _ ) )
   .WillOnce( [&](auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput> promise;
      promise.set_value( { responseData } );

      return promise.get_future();
   } );

   auto processOutput = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// Check that service RDBI returns an error when the size of the requestData is invalid.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Read_Invalid_RequestData_Size )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::ReadDataByIdentifier };
   ara::core::Vector<uint8_t> request_data { 0x22U, 0xF1U };

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

/// Check that service WDBI returns an error when the size of the requestData is invalid.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Write_Invalid_RequestData_Size )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::WriteDataByIdentifier };
   ara::core::Vector<uint8_t> request_data { 0x2EU, 0xF1U, 0x8AU };

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericDataIdentifierReadOnly_UT::GenericDataIdentifier_Implprocess_WriteFromReadOnly
///    :id: TS_UT_GenericDataIdentifierReadOnly_UT_GenericDataIdentifier_Implprocess_WriteFromReadOnly
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00607, SWS_DM_00637, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that if the WDBI service is not implemented an error is returned.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the GenericDataIdentifier class and call the Write API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kGeneralReject is returned.
///
///    Test Steps
///    ----------
///
///    1. Create instance of GenericDataIdentifier class.
///    2. Call Write API and verify that kGeneralReject is received.
///@endverbatim
TEST_F( GenericDataIdentifierReadOnly_UT, GenericDataIdentifier_Implprocess_WriteFromReadOnly )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::WriteDataByIdentifier };
   ara::core::Vector<uint8_t> request_data { 0x2EU, 0x01U, 0x02U, 0xFFU, 0xFFU };

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Check that WDBI is succesfully called when all correct parameters are given.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Write_RequestDataCheck )
{
   UdsServiceRequestType               request_type { UdsServiceRequestType::WriteDataByIdentifier };
   ara::core::Vector<uint8_t>          data { 0x2EU, 0xF1U, 0x85U, 0x0FU, 0xF0U };
   ara::core::Span<const std::uint8_t> request_data { data };

   auto payload = request_data.subspan( 3 );

   // This also ensures that we have zero copy.
   // Span is not only equal but also points to the same memory.
   EXPECT_CALL( *m_genericDataIdentifierMock, Write( 0xF185U, SpanIdentical( payload ), _, _ ) )
   .WillOnce( [&](auto, auto, auto&, auto)
   {
      ara::core::Promise<void> promise;
      promise.set_value();

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
}

/// Check that service WDBI returns an error when the application returns an error.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Write_Error )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::WriteDataByIdentifier };
   ara::core::Vector<uint8_t> request_data { 0x2EU, 0xF1U, 0x85U, 0x0FU };

   EXPECT_CALL( *m_genericDataIdentifierMock, Write )
   .WillOnce( [&](auto, auto, auto&, auto)
   {
      ara::core::Promise<void> promise;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kBrakeSwitchNotClosed );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kBrakeSwitchNotClosed );
}

/// Check that service WDBI returns an error when the application returns a different domain error.
///
/// Test Methods:
/// test_equi_class
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Write_WrongDomainError )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::WriteDataByIdentifier };
   ara::core::Vector<uint8_t> request_data { 0x2EU, 0xF1U, 0x85U, 0x0FU, 0xF0U, 0x55U, 0xAAU };

   EXPECT_CALL( *m_genericDataIdentifierMock, Write )
   .WillOnce( [&](auto, auto, auto&, auto)
   {
      ara::core::Promise<void> promise;
      promise.SetError( ara::core::FutureErrorDomain::Errc::future_already_retrieved );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Check that service RDBI returns an error when the application returns an error.
///
/// Test Methods:
/// test_equi_class
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Read_Error )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::ReadDataByIdentifier };
   ara::core::Vector<uint8_t> request_data { 0x22U, 0xF1U, 0x85U, 0x0FU, 0xF0U, 0x55U, 0xAAU };

   EXPECT_CALL( *m_genericDataIdentifierMock, Read )
   .WillOnce( [&](auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput> promise;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kBrakeSwitchNotClosed );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kBrakeSwitchNotClosed );
}

/// Check that service RDBI returns an error when the application returns a different domain error.
///
/// Test Methods:
/// test_equi_class
TEST_F( GenericDataIdentifier_UT, GenericDataIdentifier_Implprocess_Read_WrongDomainError )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::ReadDataByIdentifier };
   ara::core::Vector<uint8_t> request_data { 0x22U, 0xF1U, 0x85U, 0x0FU, 0xF0U, 0x55U, 0xAAU };

   EXPECT_CALL( *m_genericDataIdentifierMock, Read )
   .WillOnce( [&](auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput> promise;
      promise.SetError( ara::core::FutureErrorDomain::Errc::future_already_retrieved );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}
