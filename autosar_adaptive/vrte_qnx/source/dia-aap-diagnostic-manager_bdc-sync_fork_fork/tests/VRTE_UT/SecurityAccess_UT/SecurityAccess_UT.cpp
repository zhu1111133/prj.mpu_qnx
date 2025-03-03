//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "SecurityAccessMock.h"

#include <ara/core/array.h>
#include <ara/core/promise.h>
#include <ara/core/vector.h>
#include <ara/diag/cancellation_handler.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/internal/AraUdsServiceHandler.h>
#include <ara/diag/meta_info.h>

#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactoryMock.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeletonMock.h>

#include <gtest/gtest.h>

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
///.. test_spec:: SecurityAccess_UT
///    :id: SecurityAccess_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * SecurityAccess::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, SecurityAccess* interface_obj )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameters, it just initializes some members and calls other external methods,
///              therefore equivalence classes/boundary test technique could not be applied.
///
///      * void SecurityAccess::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameter, it just passes it to other method calls, therefore equivalence classes/boundary
///              test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void SecurityAccess::Impl::implOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls other external methods, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * void SecurityAccess::Impl::implStopOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls other external methods, therefore equivalence classes/boundary
///              test technique could not be applied.
///
///      * ara::core::Future<ServiceResponse> SecurityAccess::Impl::implProcess( UdsServiceRequestType f_requestType, ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo, ara::diag::CancellationHandler f_cancellationHandler )
///         * Input: f_requestType[UdsServiceRequestType]
///            * GetSeed: SecurityAccess_Implprocess_GetSeed
///            * CompareKey:SecurityAccess_Implprocess_CompareKey
///            * Invalid: SecurityAccess_Implprocess_InvalidRequestType
///         * Input: f_requestData.size()[size_t]
///            * SECURITY_ACCESS_MSG_DATA_OFFSET: SecurityAccess_Implprocess_GetSeed_Error, SecurityAccess_Implprocess_CompareKey_Error
///            * [SECURITY_ACCESS_MSG_DATA_OFFSET+1...SIZE_MAX]:
///               * SECURITY_ACCESS_MSG_DATA_OFFSET+1: SecurityAccess_Implprocess_GetSeed_WrongDomain_Error, SecurityAccess_Implprocess_CompareKey_WrongDomain_Error
///         * Input: f_metaInfo[const ara::diag::MetaInfo&]
///            * Any: SecurityAccess_Implprocess_GetSeed
///         * Input: f_cancellationHandler[ara::diag::CancellationHandler]
///            * Any: SecurityAccess_Implprocess_CompareKey
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<ServiceResponse> SecurityAccess::Impl::onGetSeedOutputFutureReady( ara::core::Future<ara::core::Span<std::uint8_t>> getSeedOutputFuture )
///         * Input: getSeedOutputFuture[ara::core::Future<ara::core::Span<std::uint8_t>>]
///            * HasValue: SecurityAccess_Implprocess_GetSeed
///            * HasError: SecurityAccess_Implprocess_GetSeed_Error
///            * HasError_WrongDomain: SecurityAccess_Implprocess_GetSeed_WrongDomain_Error
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<ServiceResponse> SecurityAccess::Impl::onCompareKeyOutputFutureReady( ara::core::Future<KeyCompareResultType> compareKeyOutputFuture )
///         * Input: compareKeyOutputFuture[ara::core::Future<KeyCompareResultType>]
///            * HasValue: SecurityAccess_Implprocess_CompareKey
///            * HasError: SecurityAccess_Implprocess_CompareKey_Error
///            * HasError_WrongDomain: SecurityAccess_Implprocess_CompareKey_WrongDomain_Error
///         * Input: compareKeyOperationResult.Value()[KeyCompareResultType]
///            * kKeyValid: SecurityAccess_Implprocess_CompareKey
///            * kKeyInvalid: SecurityAccess_Implprocess_CompareKey_InvalidKey
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///@endverbatim
class SecurityAccess_UT
   : public ::testing::Test
{
public:
   SecurityAccess_UT()
   {
      EXPECT_CALL( *m_udsSkeletonMock_sp, registerHandler ).Times( 2 ).WillRepeatedly(
         [this](auto, auto f_handler)
      {
         m_impl_sp = std::dynamic_pointer_cast<ara::diag::internal::AraUdsServiceHandler>( f_handler );
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::GetSeed ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock_sp;
      } );

      EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, UdsServiceRequestType::CompareKey ) )
      .WillOnce( [this](auto&, auto)
      {
         return m_udsSkeletonMock_sp;
      } );

      m_securityAccessMock_up = std::make_unique<SecurityAccessMock>( m_instSpec );
   }

   AbstractUdsServiceSkeletonFactoryMock&                     m_skeletonFactoryMock { (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory() };
   ara::core::InstanceSpecifier                               m_instSpec { "unknown" };
   std::shared_ptr<IUdsServiceSkeletonMock>                   m_udsSkeletonMock_sp { std::make_shared<IUdsServiceSkeletonMock>() };
   std::shared_ptr<ara::diag::internal::AraUdsServiceHandler> m_impl_sp {};
   std::unique_ptr<SecurityAccessMock>                        m_securityAccessMock_up {};
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: SecurityAccess_UT::SecurityAccess_Impl_And_SecurityAccess_constructor
///    :id: TS_UT_SecurityAccess_UT_SecurityAccess_Impl_And_SecurityAccess_constructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00761, SWS_DM_00762, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of SecurityAccess class can be created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of SecurityAccess class passing a valid instance specifier.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the SecurityAccess instance is created and the instance specifier is initalized.
///
///    Test Steps
///    ----------
///
///    1. Verify that AraComUdsServiceSkeletonFactory::getSkeleton() is called 2 times for GetSeed and CompareKey.
///    2. Check that the SecurityAccess instance is correctly created and the instance specifier is initalized.
///
///@endverbatim
TEST_F( SecurityAccess_UT, SecurityAccess_Impl_And_SecurityAccess_constructor )
{
   EXPECT_NE( m_securityAccessMock_up, nullptr );
   ASSERT_NE( m_impl_sp, nullptr );
   EXPECT_EQ( m_impl_sp->m_ara_diag_instance_specifier, m_instSpec );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: SecurityAccess_UT::SecurityAccess_Offer
///    :id: TS_UT_SecurityAccess_UT_SecurityAccess_Offer
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00761, SWS_DM_00766, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Offer API of SecurityAccess class when the interface is not offered yet.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the SecurityAccess class and call the Offer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the interface is offered on calling the Offer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of SecurityAccess class.
///    2. Call Offer API and verify that a valid result is received.
///
///@endverbatim
TEST_F( SecurityAccess_UT, SecurityAccess_Offer )
{
   EXPECT_CALL( *m_impl_sp, offer() ).WillOnce( [this]()
   {
      m_impl_sp->implOffer();

      return ara::core::Result<void>::FromValue();
   } );
   EXPECT_CALL( *m_udsSkeletonMock_sp, offer() ).Times( 2 );

   auto result { m_securityAccessMock_up->Offer() };

   EXPECT_TRUE( result.HasValue() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: SecurityAccess_UT::SecurityAccess_Offer_Error
///    :id: TS_UT_SecurityAccess_UT_SecurityAccess_Offer_Error
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00761, SWS_DM_00766, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Offer API of SecurityAccess class when the interface is already offered.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the SecurityAccess class, instruct the impl mock to return kAlreadyOffered and then call the Offer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that kAlreadyOffered error is returned when the interface is already offered.
///
///    Test Steps
///    ----------
///
///    1. Create instance of SecurityAccess class.
///    2. Call Offer API and verify that kAlreadyOffered is returned.
///
///@endverbatim
TEST_F( SecurityAccess_UT, SecurityAccess_Offer_Error )
{
   EXPECT_CALL( *m_impl_sp, offer() ).WillOnce( [this]()
   {
      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kAlreadyOffered );
   } );
   EXPECT_CALL( *m_udsSkeletonMock_sp, offer() ).Times( 0 );

   auto result { m_securityAccessMock_up->Offer() };

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kAlreadyOffered ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: SecurityAccess_UT::SecurityAccess_StopOffer
///    :id: TS_UT_SecurityAccess_UT_SecurityAccess_StopOffer
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00761, SWS_DM_00767, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the StopOffer API of SecurityAccess class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the SecurityAccess class and call the StopOffer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that interface is unoffered when calling the StopOffer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of SecurityAccess class.
///    2. Call StopOffer API and verify that a valid result is received.
///
///@endverbatim
TEST_F( SecurityAccess_UT, SecurityAccess_StopOffer )
{
   EXPECT_CALL( *m_impl_sp, stopOffer ).WillOnce( [this]()
   {
      m_impl_sp->implStopOffer();
   } );
   EXPECT_CALL( *m_udsSkeletonMock_sp, stopOffer() ).Times( 2 );

   m_securityAccessMock_up->StopOffer();
}

/// Check that we get an error when SecurityAccess::Impl::process() is called without GetSeed, CompareKey service id.
///
/// Test Methods:
/// test_equi_class
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_InvalidRequestType )
{
   UdsServiceRequestType      request_type { (UdsServiceRequestType) 0xFFU }; // invalid
   ara::core::Vector<uint8_t> request_data { 0xFFU, 0x00U };

   auto future { m_impl_sp->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ) };

   ASSERT_EQ( future.is_ready(), true );
   ASSERT_EQ( future.get().getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Check that GetSeed is succesfully called when all correct parameters are given.
///
/// Test Methods:
/// test_equi_class
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_GetSeed )
{
   UdsServiceRequestType           request_type { UdsServiceRequestType::GetSeed };
   ara::core::Vector<uint8_t>      data { 0xFFU, 0x00U };
   ara::core::Span<const uint8_t>  request_data { data };
   auto                            securityAccessDataRecord { request_data.subspan( 0U ) };
   ara::core::Vector<std::uint8_t> responseData { 0xFFU, 0x00U };

   // This also ensures that we have zero copy.
   // Span is not only equal but also points to the same memory.
   EXPECT_CALL( *m_securityAccessMock_up, GetSeed( SpanIdentical( securityAccessDataRecord ), _, _ ) )
   .WillOnce( [&](auto, auto&, auto)
   {
      ara::core::Promise<ara::core::Span<std::uint8_t>> promise;
      promise.set_value( responseData );

      return promise.get_future();
   } );

   auto processOutput { m_impl_sp->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get() };

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_EQ( processOutput.getResponseData(), responseData );
}

/// Check that CompareKey is succesfully called when all correct parameters are given.
///
/// Test Methods:
/// test_equi_class
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_CompareKey )
{
   UdsServiceRequestType          request_type { UdsServiceRequestType::CompareKey };
   ara::core::Vector<uint8_t>     data { 0xC0U, 0xFFU, 0xEEU };
   ara::core::Span<const uint8_t> request_data { data };
   auto                           key { request_data.subspan( 0U ) };

   // This also ensures that we have zero copy.
   // Span is not only equal but also points to the same memory.
   EXPECT_CALL( *m_securityAccessMock_up, CompareKey( SpanIdentical( key ), _, _ ) )
   .WillOnce( [&](auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::KeyCompareResultType> promise;
      promise.set_value( ara::diag::KeyCompareResultType::kKeyValid );

      return promise.get_future();
   } );

   auto processOutput { m_impl_sp->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get() };

   EXPECT_EQ( processOutput.getResponseCode(), bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
}

/// Check that service GetSeed returns an error when the application returns an error.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_GetSeed_Error )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::GetSeed };
   ara::core::Vector<uint8_t> request_data {};

   EXPECT_CALL( *m_securityAccessMock_up, GetSeed )
   .WillOnce( [&](auto, auto&, auto)
   {
      ara::core::Promise<ara::core::Span<std::uint8_t>> promise;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kBrakeSwitchNotClosed );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl_sp->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kBrakeSwitchNotClosed );
}

/// Check that service GetSeed returns an error when the application returns a different domain error.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_GetSeed_WrongDomain_Error )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::GetSeed };
   ara::core::Vector<uint8_t> request_data { 0x27U };

   EXPECT_CALL( *m_securityAccessMock_up, GetSeed )
   .WillOnce( [&](auto, auto&, auto)
   {
      ara::core::Promise<ara::core::Span<std::uint8_t>> promise;
      promise.SetError( ara::core::FutureErrorDomain::Errc::future_already_retrieved );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl_sp->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Check that service CompareKey returns an error when the application returns an error.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_CompareKey_Error )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::CompareKey };
   ara::core::Vector<uint8_t> request_data {};

   EXPECT_CALL( *m_securityAccessMock_up, CompareKey )
   .WillOnce( [&](auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::KeyCompareResultType> promise;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kBrakeSwitchNotClosed );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl_sp->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kBrakeSwitchNotClosed );
}

/// Check that service CompareKey returns an error when the application returns a different domain error.
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_CompareKey_WrongDomain_Error )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::CompareKey };
   ara::core::Vector<uint8_t> request_data { 0xC0U };

   EXPECT_CALL( *m_securityAccessMock_up, CompareKey )
   .WillOnce( [&](auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::KeyCompareResultType> promise;
      promise.SetError( ara::core::FutureErrorDomain::Errc::future_already_retrieved );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl_sp->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Check that CompareKey  fails for invalid key.
///
/// Test Methods:
/// test_equi_class
TEST_F( SecurityAccess_UT, SecurityAccess_Implprocess_CompareKey_InvalidKey )
{
   UdsServiceRequestType      request_type { UdsServiceRequestType::CompareKey };
   ara::core::Vector<uint8_t> request_data { 0xC0U, 0xFFU, 0xEEU };

   EXPECT_CALL( *m_securityAccessMock_up, CompareKey )
   .WillOnce( [&](auto, auto&, auto)
   {
      ara::core::Promise<ara::diag::KeyCompareResultType> promise;
      promise.set_value( ara::diag::KeyCompareResultType::kKeyInvalid );

      return promise.get_future();
   } );

   ASSERT_EQ( m_impl_sp->implProcess( request_type, request_data, ara::diag::MetaInfo{}, ara::diag::CancellationHandler{} ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kInvalidKey );
}
