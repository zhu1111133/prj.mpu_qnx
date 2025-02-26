//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "GenericRoutineMock.h"

#include <functional>
#include <tuple>

#include <ara/core/promise.h>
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
///.. test_spec:: GenericRoutine_UT
///    :id: GenericRoutine_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * GenericRoutine::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericRoutine* interface_obj )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameters, it just initializes some members and calls other external methods,
///              therefore equivalence classes/boundary test technique could not be applied.
///
///      * void GenericRoutine::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameter, it just passes it to other method calls, therefore equivalence classes/boundary
///              test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void GenericRoutine::Impl::implOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls other external methods, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * void GenericRoutine::Impl::implStopOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls other external methods, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericRoutine::Impl::implProcess( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType, ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo, ara::diag::CancellationHandler f_cancellationHandler )
///         * Input: f_requestType[bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType]
///            * RoutineControlStart: GenericRoutine_Implprocess
///            * RoutineControlStop: GenericRoutine_Implprocess
///            * RoutineControlRequestResult: GenericRoutine_Implprocess
///            * Invalid: GenericRoutine_Implprocess_InvalidRequestType
///         * Input: f_requestData.size()[size_t]
///            * [0, ROUTINE_CONTROL_MSG_DATA_OFFSET - 1]:
///               * ROUTINE_CONTROL_MSG_DATA_OFFSET - 1: GenericRoutine_Implprocess_Invalid_RequestData_Size
///            * ROUTINE_CONTROL_MSG_DATA_OFFSET: GenericRoutine_Implprocess_NoParameters
///            * [ROUTINE_CONTROL_MSG_DATA_OFFSET + 1, SIZE_MAX]:
///               * ROUTINE_CONTROL_MSG_DATA_OFFSET + 3: GenericRoutine_Implprocess
///         * Input: f_metaInfo[const ara::diag::MetaInfo&]
///            * Any: GenericRoutine_Implprocess
///         * Input: f_cancellationHandler[ara::diag::CancellationHandler]
///            * Any: GenericRoutine_Implprocess
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericRoutine::Impl::onRoutineControlStartOperationOutputFutureReady( ara::core::Future<GenericRoutine::OperationOutput> routineControlStartOutputFuture )
///         * Input: routineControlStartOutputFuture[ara::core::Future<GenericRoutine::OperationOutput>]
///            * HasValue: GenericRoutine_Implprocess
///            * HasError: GenericRoutine_Implprocess_Error
///            * HasError_WrongDomain: GenericRoutine_Implprocess_WrongDomainError
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericRoutine::Impl::onRoutineControlStopOperationOutputFutureReady( ara::core::Future<GenericRoutine::OperationOutput> routineControlStopOutputFuture )
///         * Input: routineControlStopOutputFuture[ara::core::Future<GenericRoutine::OperationOutput>]
///            * HasValue: GenericRoutine_Implprocess
///            * HasError: GenericRoutine_Implprocess_Error
///            * HasError_WrongDomain: GenericRoutine_Implprocess_WrongDomainError
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericRoutine::Impl::onRoutineControlRequestResultOperationOutputFutureReady( ara::core::Future<GenericRoutine::OperationOutput> routineControlRequestResultOutputFuture )
///         * Input: routineControlRequestResultOutputFuture[ara::core::Future<GenericRoutine::OperationOutput>]
///            * HasValue: GenericRoutine_Implprocess
///            * HasError: GenericRoutine_Implprocess_Error
///            * HasError_WrongDomain: GenericRoutine_Implprocess_WrongDomainError
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Future<ara::diag::GenericRoutine::OperationOutput> GenericRoutine::Stop( std::uint16_t, ara::core::Span<const uint8_t>, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameters, it just returns an error, therefore equivalence classes/boundary test technique could not be applied.
///
///      * ara::core::Future<ara::diag::GenericRoutine::OperationOutput> GenericRoutine::RequestResults( std::uint16_t, ara::core::Span<const uint8_t>, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameters, it just returns an error, therefore equivalence classes/boundary test technique could not be applied.
///
///@endverbatim

class GenericRoutine_UT
   : public ::testing::Test
{
public:
   GenericRoutine_UT()
   {
      EXPECT_CALL( *m_udsSkeletonMock, registerHandler ).Times( 3 ).WillRepeatedly(
         [this](auto, auto f_handler)
      {
         m_impl = std::dynamic_pointer_cast<ara::diag::internal::AraUdsServiceHandler>( f_handler );
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::RoutineControlStart ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );
      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::RoutineControlStop ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );
      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::RoutineControlRequestResult ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );

      m_genericRoutinemock = std::make_unique<GenericRoutineMock>( m_instSpec );
   }

   AbstractUdsServiceSkeletonFactoryMock&                     m_skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();
   ara::core::InstanceSpecifier                               m_instSpec { ara::core::StringView( "RbdiagUdsservicesTestApp/PPort_DidVIN" ) };
   std::shared_ptr<IUdsServiceSkeletonMock>                   m_udsSkeletonMock = std::make_shared<IUdsServiceSkeletonMock>();
   std::shared_ptr<ara::diag::internal::AraUdsServiceHandler> m_impl;
   std::unique_ptr<GenericRoutineMock>                        m_genericRoutinemock;
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericRoutine_UT::GenericRoutine_Impl_And_GenericRoutine_constructor
///    :id: TS_UT_GenericRoutine_UT_GenericRoutine_Impl_And_GenericRoutine_constructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00605, SWS_DM_00552, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of GenericRoutine class can be created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of GenericRoutine class passing a valid instance specifier.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the GenericRoutine instance is created and the instance specifier is initalized.
///
///    Test Steps
///    ----------
///
///    1. Verify that AraComUdsServiceSkeletonFactory::getSkeleton() is called 3 times for RoutineControl Start, Stop and RequestResult.
///    2. Check that the GenericRoutine instance is correctly created and the instance specifier is initalized.
///@endverbatim
TEST_F( GenericRoutine_UT, GenericRoutine_Impl_And_GenericRoutine_constructor )
{
   // The other checks required by the constructor call are added in the constructor of the test class.
   EXPECT_NE( m_genericRoutinemock, nullptr );
   ASSERT_NE( m_impl, nullptr );
   EXPECT_EQ( m_impl->m_ara_diag_instance_specifier, m_instSpec );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericRoutine_UT::GenericRoutine_Offer
///    :id: TS_UT_GenericRoutine_UT_GenericRoutine_Offer
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00605, SWS_DM_00557, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Offer API of GenericRoutine class when the interface is not offered yet.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the GenericRoutine class and call the Offer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the interface is offered on calling the Offer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of GenericRoutine class.
///    2. Call Offer API and verify that a valid result is received.
///@endverbatim
TEST_F( GenericRoutine_UT, GenericRoutine_Offer )
{
   EXPECT_CALL( *m_impl, offer() ).WillOnce( [this]()
   {
      m_impl->implOffer();

      return ara::core::Result<void>::FromValue();
   } );
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 3 );

   auto result = m_genericRoutinemock->Offer();

   EXPECT_TRUE( result.HasValue() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericRoutine_UT::GenericRoutine_Offer_Error
///    :id: TS_UT_GenericRoutine_UT_GenericRoutine_Offer_Error
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00605, SWS_DM_00557, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Offer API of GenericRoutine class when the interface is already offered.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the GenericRoutine class, instruct the impl mock to return kAlreadyOffered and then call the Offer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kAlreadyOffered error can be returned when the interface is already offered.
///
///    Test Steps
///    ----------
///
///    1. Create instance of GenericRoutine class.
///    2. Call Offer API and verify that kAlreadyOffered is returned.
///@endverbatim
TEST_F( GenericRoutine_UT, GenericRoutine_Offer_Error )
{
   EXPECT_CALL( *m_impl, offer() ).WillOnce( [this]()
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kAlreadyOffered );
   } );
   EXPECT_CALL( *m_udsSkeletonMock, offer() ).Times( 0 );

   auto result = m_genericRoutinemock->Offer();

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kAlreadyOffered ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: GenericRoutine_UT::GenericRoutine_StopOffer
///    :id: TS_UT_GenericRoutine_UT_GenericRoutine_StopOffer
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00605, SWS_DM_00558, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the StopOffer API of GenericRoutine class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the GenericRoutine class and call the StopOffer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that interface is unoffered when calling the StopOffer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of GenericRoutine class.
///    2. Call StopOffer API and verify that a valid result is received.
///@endverbatim
TEST_F( GenericRoutine_UT, GenericRoutine_StopOffer )
{
   EXPECT_CALL( *m_impl, stopOffer ).WillOnce( [this]()
   {
      m_impl->implStopOffer();
   } );
   EXPECT_CALL( *m_udsSkeletonMock, stopOffer() ).Times( 3 );

   m_genericRoutinemock->StopOffer();
}

/// Check that we get an error when GenericRoutine::Impl::process() is called with an invalid requestData size.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_Invalid_RequestData_Size )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::RoutineControlStart };
   ara::core::Vector<uint8_t> request_data { 0x5AU };

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

/// Check that we get an error when GenericRoutine::Impl::process() is called without routine id.
///
/// Test Methods:
/// test_equi_class
TEST_F( GenericRoutine_UT, GenericRoutine_Implprocess_InvalidRequestType )
{
   UdsServiceRequestType      request_type { (UdsServiceRequestType) 0xFF }; // invalid
   ara::core::Vector<uint8_t> request_data { 0x5A, 0x01, 0x02, 0xFF, 0xFF };

   auto future = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} );

   ASSERT_EQ( future.is_ready(), true );
   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Test fixture for testing GenericRoutine with each subfunction as parameter
class GenericRoutine_Subfunction_UT
   : public GenericRoutine_UT,
     public ::testing::WithParamInterface<UdsServiceRequestType>
{
};

INSTANTIATE_TEST_SUITE_P(
   GenericRoutine_Subfunction_UT_Set,
   GenericRoutine_Subfunction_UT,
   testing::Values(
      UdsServiceRequestType::RoutineControlStart,
      UdsServiceRequestType::RoutineControlStop,
      UdsServiceRequestType::RoutineControlRequestResult )
   );

/// Check that RoutineControl subfunction is successfully called when all correct parameters are given.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_P( GenericRoutine_Subfunction_UT, GenericRoutine_Implprocess )
{
   UdsServiceRequestType               request_type { GetParam() };
   ara::core::Vector<std::uint8_t>     data { 0xF0, 0x00, 0xFF, 0xFF, 0xFF };
   ara::core::Span<const std::uint8_t> request_data { data };
   auto                                payload = request_data.subspan( 2 );
   ara::core::Vector<std::uint8_t>     responseData { 0xF0, 0x00 };

   EXPECT_CALL( *m_genericRoutinemock, subfunction( GetParam(), 0xF000, SpanIdentical( payload ), _, _ ) )
   .WillOnce( [&](auto, auto, auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::GenericRoutine::OperationOutput> promise;
      promise.set_value( { responseData } );

      return promise.get_future();
   } );

   auto processOutput = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// Check that RoutineControl subfunction is successfully executed if there are no in and out parameters.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_P( GenericRoutine_Subfunction_UT, GenericRoutine_Implprocess_NoParameters )
{
   UdsServiceRequestType               request_type { GetParam() };
   ara::core::Vector<std::uint8_t>     data { 0xF0, 0x00 };
   ara::core::Span<const std::uint8_t> request_data { data };
   auto                                payload = request_data.subspan( 2 );
   ara::core::Vector<std::uint8_t>     responseData {};

   EXPECT_CALL( *m_genericRoutinemock, subfunction( GetParam(), 0xF000, SpanIdentical( payload ), _, _ ) )
   .WillOnce( [&](auto, auto, auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::GenericRoutine::OperationOutput> promise;
      promise.set_value( { responseData } );

      return promise.get_future();
   } );

   auto processOutput = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// Check that service RoutineControl returns an error when the application returns an error.
///
/// Test Methods:
/// test_equi_class
TEST_P( GenericRoutine_Subfunction_UT, GenericRoutine_Implprocess_Error )
{
   UdsServiceRequestType      request_type { GetParam() };
   ara::core::Vector<uint8_t> request_data { 0xF0, 0x00, 0xFF, 0xFF };

   EXPECT_CALL( *m_genericRoutinemock, subfunction( GetParam(), _, _, _, _ ) )
   .WillOnce( [&](auto, auto, auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::GenericRoutine::OperationOutput> promise;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kBrakeSwitchNotClosed );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kBrakeSwitchNotClosed );
}

/// Check that service RoutineControl returns an error when the application returns a different domain error.
///
/// Test Methods:
/// test_equi_class
TEST_P( GenericRoutine_Subfunction_UT, GenericRoutine_Implprocess_WrongDomainError )
{
   UdsServiceRequestType      request_type { GetParam() };
   ara::core::Vector<uint8_t> request_data { 0xF0, 0x00, 0xFF, 0xFF };

   EXPECT_CALL( *m_genericRoutinemock, subfunction( GetParam(), _, _, _, _ ) )
   .WillOnce( [&](auto, auto, auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::GenericRoutine::OperationOutput> promise;
      promise.SetError( ara::core::FutureErrorDomain::Errc::future_already_retrieved );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Test and cover the default implementation of Stop routine / RequestResult APIs in generic_routine.cpp
class Synchronous_GenericRoutine_UT
   : public GenericRoutine_UT
{
public:
   Synchronous_GenericRoutine_UT()
   {
      EXPECT_CALL( *m_udsSkeletonMock, registerHandler ).Times( 3 ).WillRepeatedly(
         [this](auto, auto f_handler)
      {
         m_impl = std::dynamic_pointer_cast<ara::diag::internal::AraUdsServiceHandler>( f_handler );
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::RoutineControlStart ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );
      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::RoutineControlStop ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );
      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::RoutineControlRequestResult ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock;
      } );

      m_synchronousRoutinemock = std::make_unique<SynchronousRoutineMock>( m_instSpec );
   }

   std::unique_ptr<SynchronousRoutineMock> m_synchronousRoutinemock;
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Synchronous_GenericRoutine_UT::SynchronousRoutine_StopRoutine
///    :id: TS_UT_Synchronous_GenericRoutine_UT_SynchronousRoutine_StopRoutine
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00605, SWS_DM_00555, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the default implementation of the Stop routine API of GenericRoutine class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the GenericRoutine class and call the Stop API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kGeneralReject is returned.
///
///    Test Steps
///    ----------
///
///    1. Create instance of GenericRoutine class.
///    2. Call Stop routine API and verify that kGeneralReject is received.
///@endverbatim
TEST_F( Synchronous_GenericRoutine_UT, SynchronousRoutine_StopRoutine )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::RoutineControlStop };
   ara::core::Vector<uint8_t> request_data { 0xF0, 0x00, 0xFF, 0xFF, 0xFF };

   auto processOutput = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Synchronous_GenericRoutine_UT::SynchronousRoutine_RoutineRequestResult
///    :id: TS_UT_Synchronous_GenericRoutine_UT_SynchronousRoutine_RoutineRequestResult
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00605, SWS_DM_00556, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the default implementation of the RequestResult API of GenericRoutine class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the GenericRoutine class and call the RequestResult API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kGeneralReject is returned.
///
///    Test Steps
///    ----------
///
///    1. Create instance of GenericRoutine class.
///    2. Call RequestResult API and verify that kGeneralReject is received.
///@endverbatim
TEST_F( Synchronous_GenericRoutine_UT, SynchronousRoutine_RoutineRequestResult )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::RoutineControlRequestResult };
   ara::core::Vector<uint8_t> request_data { 0xF0, 0x00, 0xFF, 0xFF, 0xFF };

   auto processOutput = m_impl->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get();

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}
