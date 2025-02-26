//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <EcuResetRequestMock.h>
#include <ara/com/com_error_domain.h>
#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include <ara/diag/cancellation_handler.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/EcuResetRequestImpl.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/EcuResetHandlerSkeletonMock.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Eq;
namespace {

using ara::diag::ResetRequestType;
using bosch::vrte::dia::rb_diag_common::Logger;
using bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType;
using ara::diag::internal::CancelNotifierMockHelper;
using bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;

}


///@verbatim embed:rst:leading-slashes
///.. test_spec:: EcuResetRequest_UT
///    :id: EcuResetRequest_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * EcuResetRequest::Impl::Impl( const ara::core::InstanceSpecifier& f_araDiagInstanceSpecifier, EcuResetRequest* f_interfaceObj )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameters, it just initializes some members and calls other external methods,
///              therefore equivalence classes/boundary test technique could not be applied.
///
///      * void EcuResetRequest::Impl::offer()
///         * Input: m_isOffered[bool]
///            * offerNotCalledBefore: Offer
///            * offerCalledBefore: Offer_Error
///         * Input: OfferService[ara::core::Result<void>]
///            * HasError: Offer_Skeleton_Error
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * void EcuResetRequest::Impl::stopOffer()
///         * Input: m_isOffered[bool]
///            * false: StopOffer_OfferNotCalled
///            * true: StopOffer
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ResetRequestType EcuResetRequest::Impl::extractResetType( std::uint8_t f_resetType )
///         * Input: f_resetType[std::uint8_t]
///            * [HARD_RESET..SOFT_RESET]:
///               * HARD_RESET: process_EcuResetRequest_ResetTypes
///            * [0, SOFT_RESET + 1..UINT8_MAX]:
///               * DIA_ECURESET_VEHICLE_MANUFACTURER_SPECIFIC_RESET : process_EcuResetRequest_CustomReset
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> EcuResetRequest::Impl::process(uint32_t f_requestId, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType f_requestType, uint8_t f_resetType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType f_metaInfo)
///         * Input: f_requestId[uint32_t]
///            * 0: process_InvalidRequestType
///            * [1..UINT32_MAX]:
///               * 99: process_ExecuteReset
///         * Input: f_requestType[UdsServiceRequestType]
///            * EcuResetRequest: process_EcuResetRequest_CustomReset
///            * ExecuteReset: process_ExecuteReset
///            * Invalid: process_InvalidRequestType
///         * Input: f_resetType[std::uint8_t]
///            * [HARD_RESET..SOFT_RESET]:
///               * HARD_RESET: process_EcuResetRequest_ResetTypes
///            * [0, SOFT_RESET + 1..UINT8_MAX]:
///               * DIA_ECURESET_VEHICLE_MANUFACTURER_SPECIFIC_RESET : process_EcuResetRequest_CustomReset
///         * Input: m_isOffered[bool]
///            * false: process_NotOfferedBefore
///            * true: process_ExecuteReset
///         * Input: f_metaInfo[ const ara::diag::MetaInfo& ]
///            * Any: process_ExecuteReset
///         * Input: isRequestNewer[bool]
///            * true: process_ExecuteReset
///            * false: process_isRequestNewer_false
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> EcuResetRequest::Impl::onResetOperationResultFutureReady( ara::core::Future<void> f_requestResetOutputFuture )
///         * Input: requestResetOperationResult[ara::core::Future<void>]
///            * HasValue: process_EcuResetRequest_CustomReset
///            * HasError: process_EcuResetRequest_ApplicationErrors
///            * HasErrorWrongDomain: process_EcuResetRequest_ApplicationErrors
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void EcuResetRequest::Impl::cancel( const uint32_t f_requestId )
///         * Input: m_isOffered[bool]
///            * false: cancel_notOffered
///            * true: cancel_requestNotify_success
///         * Input: requestNotify[bool]
///            * false: cancel_requestNotify_failed
///            * true: cancel_requestNotify_success
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///@endverbatim

class EcuResetRequest_UT
   : public testing::Test
{
protected:
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::skeleton::EcuResetHandlerSkeletonMock m_ecuresetHandlerSkeletonMock;
   ara::core::InstanceSpecifier                                                                          m_instSpec { "resetPort" };
   // when Impl object is instantiated the EcuResetHandlerSkeleton(instanceSpecifier) is called and the instanceSpecifier is passed to the EcuResetHandlerSkeleton constructor
   // the EcuResetHandlerSkeleton constructor then calls the ctor() method of the EcuResetHandlerSkeletonMock also passing this pointer  which is an Impl
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::skeleton::EcuResetHandlerSkeleton* m_ecuresetHandlerSkeleton_p;


   std::uint32_t                        m_currentRequestId { 0 };
   ara::diag::internal::CancelNotifier* m_cancelNotifier_p {};

   EcuResetRequest_UT()
   {
      // if we have an instance of EcuresetHandler then we have an Impl instance which has a CancelNotifier object which will lead to its constructor being called (default allocator)
      EXPECT_CALL( CancelNotifierMockHelper::getInstance(), ctor( _, m_currentRequestId, _ ) ).WillOnce( [this](auto& f_notifier /*CancelNotifier*/, auto f_requestId, bool f_isAraCoreAllocator)
      {
         m_cancelNotifier_p = &f_notifier;
         EXPECT_FALSE( f_isAraCoreAllocator ); // when EcuResetRequest is instantiaed then Impl is instantiated and has an member CancelNotifier is instantiated with default allocator
         EXPECT_TRUE( f_requestId == 0x00 );   //CancelNotifier constructed always with 0x00 as request id
      } );
      ara::core::InstanceSpecifier skeletonInstanceSpecifier( "resetPort__pEcuResetHandler" );

      EXPECT_CALL( m_ecuresetHandlerSkeletonMock, ctor( _, Eq( skeletonInstanceSpecifier ) ) ).WillOnce( [this](auto f_skeleton, const auto )
      {
         m_ecuresetHandlerSkeleton_p = f_skeleton;
         ASSERT_NE( m_ecuresetHandlerSkeleton_p, nullptr );
      } );
   }
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: EcuResetRequest_UT::test_EcuResetRequest_Class
///    :id: TS_UT_EcuResetRequest_UT_test_EcuResetRequest_Class
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_01009, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the basic class properties of EcuResetRequest class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Check if EcuResetRequest is a class.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that EcuResetRequest is a class.
///
///    Test Steps
///    ----------
///
///    1. Check that the EcuResetRequest is a class using std::is_class static member constant value.
///@endverbatim
TEST_F( EcuResetRequest_UT, test_EcuResetRequest_Class )
{
   EXPECT_TRUE( std::is_class<ara::diag::EcuResetRequest>::value );
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: EcuResetRequest_UT::constructor
///    :id: TS_UT_EcuResetRequest_UT_constructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_01010, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of EcuResetRequest class can be created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of EcuResetRequest class passing an instance specifier.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the EcuResetRequest instance is created, the underlying skeleton is initialized.
///
///    Test Steps
///    ----------
///
///    1. Create an EcuResetRequestMock instance.
///    2. Verify that the EcuResetRequest instance is correctly created and the skeleton instance is initialized with the proper instance specifier.
///@endverbatim
TEST_F( EcuResetRequest_UT, constructor )
{
   // the expected call is already in EcuResetRequest_UT constructor
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: EcuResetRequest_UT::Offer
///    :id: TS_UT_EcuResetRequest_UT_Offer
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_01016, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Offer API of EcuResetRequest class when the interface is not offered yet.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the EcuResetRequest class and call the Offer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the interface is offered on calling the Offer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of EcuResetRequest class.
///    2. Call Offer API and verify that a valid result is received.
///@endverbatim
TEST_F( EcuResetRequest_UT, Offer )
{
   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, OfferService() ).WillOnce( ::testing::Return( ara::core::Result<void>::FromValue() ) );
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );

   EXPECT_TRUE( m_ecuResetRequestMock.Offer().HasValue() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: EcuResetRequest_UT::Offer_Error
///    :id: TS_UT_EcuResetRequest_UT_Offer_Error
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_01016, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the Offer API of EcuResetRequest class returns an error when the interface is already offered.
///
///    Procedure
///    ~~~~~~~~~
///
///    1. Create an instance of the EcuResetRequest class.
///    2. Call the Offer API.
///    3. Call the Offer API again.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the first call to Offer returns a valid result and the second call returns an error indicating that the interface is already offered.
///
///    Test Steps
///    ----------
///
///    1. Create an instance of EcuResetRequest class.
///    2. Call Offer API for the first time and verify a valid result.
///    3. Call Offer API for the second time and verify that the expected error (ara::diag::DiagErrc::kAlreadyOffered) is returned.
///@endverbatim
TEST_F( EcuResetRequest_UT, Offer_Error )
{
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );

   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, OfferService() ).WillOnce( ::testing::Return( ara::core::Result<void>::FromValue() ) );
   auto firstOffer = m_ecuResetRequestMock.Offer();

   EXPECT_TRUE( firstOffer.HasValue() );
   auto secondOffer = m_ecuResetRequestMock.Offer();

   EXPECT_FALSE( secondOffer.HasValue() );
   EXPECT_TRUE( secondOffer.CheckError( ara::diag::DiagErrc::kAlreadyOffered ) );
}

/// Test Offer() returns no error when ara::com skeleton OfferService() returns an error
///
/// Test Methods:
/// test_equi_class
TEST_F( EcuResetRequest_UT, Offer_Skeleton_Error )
{
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );

   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, OfferService() ).WillOnce( ::testing::Return( ara::core::Result<void>::FromError( ara::com::ComErrc::kCommunicationStackError ) ) );
   auto offer = m_ecuResetRequestMock.Offer();

   EXPECT_TRUE( offer.HasValue() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: EcuResetRequest_UT::StopOffer
///    :id: TS_UT_EcuResetRequest_UT_StopOffer
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_01017, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the StopOffer API of EcuResetRequest class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the EcuResetRequest class and call the StopOffer API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that interface is unoffered when calling the StopOffer method.
///
///    Test Steps
///    ----------
///
///    1. Create instance of EcuResetRequest class.
///    2. Call StopOffer API and verify that StopOfferService() is called on the skeleton.
///@endverbatim
TEST_F( EcuResetRequest_UT, StopOffer )
{
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );

   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, OfferService() ).Times( 1U );
   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, StopOfferService() ).Times( 1U );

   m_ecuResetRequestMock.Offer();
   m_ecuResetRequestMock.StopOffer();
}

/// Test impl::stopOffer() called when offer was not made before.
///
/// Test Methods:
/// test_equi_class
TEST_F( EcuResetRequest_UT, StopOffer_OfferNotCalled )
{
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );

   //StopOfferService() is not called on skeleton if no offer was made before
   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, StopOfferService() ).Times( 0U );

   m_ecuResetRequestMock.StopOffer();
}

/// Test process() called with invalid service id.
///
/// Test Methods:
/// test_equi_class
TEST_F( EcuResetRequest_UT, process_InvalidRequestType )
{
   constexpr auto      kInvalidServiceType = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::ReadDataByIdentifier;
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );

   uint32_t requestId = 0;

   EXPECT_CALL( *m_cancelNotifier_p, initRequestId() ).Times( 1 );
   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, OfferService() ).WillOnce( ::testing::Return( ara::core::Result<void>::FromValue() ) );

   EXPECT_CALL( CancelNotifierMockHelper::getInstance(), ctor( _, requestId + 1, _ ) ).WillOnce( [requestId](auto& f_notifier, auto f_requestId, auto f_isAraCoreAllocator)
   {
      EXPECT_CALL( f_notifier, getCancellationHandler );
      EXPECT_TRUE( f_isAraCoreAllocator );     // check that a non default allocator is used to construct cancelNotifier { f_requestId, m_polymorphicAllocatorCancel };
      EXPECT_EQ( f_requestId, requestId + 1 ); // check that CancelNotifier is constructed with the id passed to the process() function
   } );

   EXPECT_CALL( *m_cancelNotifier_p, checkAndUpdateCancelNotifierIfRequestIsNewer ).WillOnce( ::testing::Return( true ) );

   m_ecuResetRequestMock.Offer();
   auto result = m_ecuresetHandlerSkeleton_p->processReset( requestId,
                                                            kInvalidServiceType,                                                  // service id
                                                            0x01,                                                                 //reset type
                                                            bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType {} //metainfo
                                                            );

   auto val = result.get().response_code;

   ASSERT_EQ( val, UDSNegativeResponseCode::kGeneralReject );
}

/// Test process() function call behaviour when the service was not offered before.
///
/// Test Methods:
/// test_equi_class
TEST_F( EcuResetRequest_UT, process_NotOfferedBefore )
{
   constexpr auto      kValidServiceType = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::ExecuteReset;
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );
   uint32_t            requestId = 0;

   auto result = m_ecuresetHandlerSkeleton_p->processReset( requestId,
                                                            kValidServiceType,                                                  // service id
                                                            0x01,                                                               //reset type
                                                            bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType {} //metainfo
                                                            );

   auto val = result.get().response_code;

   ASSERT_EQ( val, UDSNegativeResponseCode::kGeneralReject );
}

/// Test normal operation of process() with ExecuteReset.
///
/// Test Methods:
/// test_equi_class
TEST_F( EcuResetRequest_UT, process_ExecuteReset )
{
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );

   uint32_t requestId = 99U;

   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, OfferService() ).WillOnce( ::testing::Return( ara::core::Result<void>::FromValue() ) );

   EXPECT_CALL( CancelNotifierMockHelper::getInstance(), ctor( _, requestId, _ ) ).WillOnce( [requestId](auto& f_notifier, auto f_requestId, auto f_isAraCoreAllocator)
   {
      EXPECT_CALL( f_notifier, getCancellationHandler );
      EXPECT_TRUE( f_isAraCoreAllocator );  // check that a non default allocator is used to construct cancelNotifier { f_requestId, m_polymorphicAllocatorCancel };
      EXPECT_EQ( f_requestId, requestId );  // check that CancelNotifier is constructed with the id passed to the process() function
   } );

   EXPECT_CALL( *m_cancelNotifier_p, checkAndUpdateCancelNotifierIfRequestIsNewer ).WillOnce( ::testing::Return( true ) );
   m_ecuResetRequestMock.Offer();
   EXPECT_CALL( m_ecuResetRequestMock, ExecuteReset( _ ) ).Times( 1 );
   auto result = m_ecuresetHandlerSkeleton_p->processReset( requestId,
                                                            bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::ExecuteReset, // service id
                                                            0x01,                                                                                                //reset type
                                                            bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType {} //metainfo
                                                            );
   auto val = result.get().response_code;

   ASSERT_EQ( val, UDSNegativeResponseCode::kPositiveResponse );
}


/// Test operation of process() when isRequestNewer is false.
///
/// Test Methods:
/// test_equi_class
TEST_F( EcuResetRequest_UT, process_isRequestNewer_false )
{
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );

   uint32_t requestId = 99U;

   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, OfferService() ).WillOnce( ::testing::Return( ara::core::Result<void>::FromValue() ) );

   EXPECT_CALL( CancelNotifierMockHelper::getInstance(), ctor( _, requestId, _ ) ).WillOnce( [requestId](auto& f_notifier, auto f_requestId, auto f_isAraCoreAllocator)
   {
      EXPECT_CALL( f_notifier, getCancellationHandler );
      EXPECT_TRUE( f_isAraCoreAllocator );  // check that a non default allocator is used to construct cancelNotifier { f_requestId, m_polymorphicAllocatorCancel };
      EXPECT_EQ( f_requestId, requestId );  // check that CancelNotifier is constructed with the id passed to the process() function
   } );

   EXPECT_CALL( *m_cancelNotifier_p, checkAndUpdateCancelNotifierIfRequestIsNewer ).WillOnce( ::testing::Return( false ) );
   m_ecuResetRequestMock.Offer();
   auto result = m_ecuresetHandlerSkeleton_p->processReset( requestId,
                                                            bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::ExecuteReset, // service id
                                                            0x01,                                                                                                //reset type
                                                            bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType {} //metainfo
                                                            );
   auto val = result.get().response_code;

   ASSERT_EQ( val, UDSNegativeResponseCode::kGeneralReject );
}


/// Test process() with EcuResetRequest for custom reset id.
///
/// Test Methods:
/// test_equi_class
TEST_F( EcuResetRequest_UT, process_EcuResetRequest_CustomReset )
{
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );

   EXPECT_CALL( *m_cancelNotifier_p, initRequestId() ).Times( 1 );
   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, OfferService() ).WillOnce( ::testing::Return( ara::core::Result<void>::FromValue() ) );

   uint32_t requestId = 0;

   EXPECT_CALL( CancelNotifierMockHelper::getInstance(), ctor( _, requestId + 1, _ ) ).WillOnce( [requestId](auto& f_notifier, auto f_requestId, auto f_isAraCoreAllocator)
   {
      EXPECT_CALL( f_notifier, getCancellationHandler );
      EXPECT_TRUE( f_isAraCoreAllocator );     // check that a non default allocator is used to construct cancelNotifier { f_requestId, m_polymorphicAllocatorCancel };
      EXPECT_EQ( f_requestId, requestId + 1 ); // check that CancelNotifier is constructed with the id passed to the process() function
   } );

   EXPECT_CALL( *m_cancelNotifier_p, checkAndUpdateCancelNotifierIfRequestIsNewer ).WillOnce( ::testing::Return( true ) );
   m_ecuResetRequestMock.Offer();

   constexpr std::uint8_t DIA_ECURESET_VEHICLE_MANUFACTURER_SPECIFIC_RESET = 0x40;

   EXPECT_CALL( m_ecuResetRequestMock, RequestReset( _ /*resetType*/, _ /*customresetid */, _ /*metainfo*/, _ /*cancellationhandler*/ ) ).
   WillOnce( [DIA_ECURESET_VEHICLE_MANUFACTURER_SPECIFIC_RESET](auto resetType, ara::core::Optional<uint8_t> customResetId, auto&, auto)
   {
      EXPECT_EQ( resetType, ara::diag::ResetRequestType::kCustomReset );
      EXPECT_EQ( customResetId.value_or( 255 ), DIA_ECURESET_VEHICLE_MANUFACTURER_SPECIFIC_RESET );
      ara::core::Promise<void> promise;
      promise.set_value();

      return promise.get_future();
   } );

   auto result = m_ecuresetHandlerSkeleton_p->processReset( requestId,
                                                            bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::EcuResetRequest, // service id
                                                            DIA_ECURESET_VEHICLE_MANUFACTURER_SPECIFIC_RESET,                                                       //custom reset id
                                                            bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType {} //metainfo
                                                            );
   auto val = result.get().response_code;

   ASSERT_EQ( val, UDSNegativeResponseCode::kPositiveResponse );
}
namespace {

class EcuResetRequest_UT_ApplicationErrors
   : public EcuResetRequest_UT,
     public testing::WithParamInterface<std::tuple<ara::core::Result<void>, UdsServiceNegativeResponseCode>>
{
public:
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType m_meta_info {};
};

/// Test application error returned from process() for EcuResetRequest.
///
/// Test Methods:
/// test_equi_class
TEST_P( EcuResetRequest_UT_ApplicationErrors, process_EcuResetRequest_ApplicationErrors )
{
   constexpr std::uint8_t DIA_ECURESET_HARDRESET = 1;
   EcuResetRequestMock    m_ecuResetRequestMock( m_instSpec );


   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, OfferService() )
   .WillOnce( [&]()
      {
         EXPECT_CALL( CancelNotifierMockHelper::getInstance(), ctor( _, _, _ ) ).WillOnce( [](auto& f_notifier, auto, auto)
         {
            EXPECT_CALL( f_notifier, getCancellationHandler );
         } );

         EXPECT_CALL( *m_cancelNotifier_p, checkAndUpdateCancelNotifierIfRequestIsNewer ).WillOnce( testing::Return( true ) );

         return ara::core::Result<void>::FromValue();
      } );
   m_ecuResetRequestMock.Offer();


   EXPECT_CALL( m_ecuResetRequestMock, RequestReset ).WillOnce(
      [this](auto, auto, auto&, auto)
      {
         ara::core::Promise<void> promise;
         promise.SetResult( std::get<0>( GetParam() ) );

         return promise.get_future();
      } );

   auto processOutput = m_ecuresetHandlerSkeleton_p->processReset( 0x01,
                                                                   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::EcuResetRequest,
                                                                   DIA_ECURESET_HARDRESET, m_meta_info ).get();

   ASSERT_EQ( static_cast<UdsServiceNegativeResponseCode>( processOutput.response_code ), std::get<1>( GetParam() ) );
}

// tuples of (application error, expected UDS response code)
const static EcuResetRequest_UT_ApplicationErrors::ParamType s_applicationErrors[] = {
   // Error from the wrong error domain
   { ara::core::Result<void>{ ara::core::FutureErrorDomain::Errc::future_already_retrieved }, UdsServiceNegativeResponseCode::kGeneralReject        },

   // Error is not supported by EcuReset
   { ara::core::Result<void>{ ara::diag::DiagErrc::kBusy                                   }, UdsServiceNegativeResponseCode::kGeneralReject        },

   { ara::core::Result<void>{ ara::diag::DiagErrc::kRejected                               }, UdsServiceNegativeResponseCode::kConditionsNotCorrect },
   { ara::core::Result<void>{ ara::diag::DiagErrc::kRequestFailed                          }, UdsServiceNegativeResponseCode::kConditionsNotCorrect },
   { ara::core::Result<void>{ ara::diag::DiagErrc::kCustomResetTypeNotSupported            }, UdsServiceNegativeResponseCode::kConditionsNotCorrect },
   { ara::core::Result<void>{ ara::diag::DiagErrc::kResetTypeNotSupported                  }, UdsServiceNegativeResponseCode::kConditionsNotCorrect }
};
INSTANTIATE_TEST_SUITE_P(
   EcuReset_ErrCode_Set,
   EcuResetRequest_UT_ApplicationErrors,
   testing::ValuesIn( s_applicationErrors ) );

class EcuResetRequest_UT_ResetTypes
   : public EcuResetRequest_UT,
     public testing::WithParamInterface<std::tuple<ResetRequestType, std::uint8_t>>
{
public:
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType m_meta_info {};
};

/// Test process() with EcuResetRequest.
///
/// Test Methods:
/// test_equi_class
TEST_P( EcuResetRequest_UT_ResetTypes, process_EcuResetRequest_ResetTypes )
{
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );


   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, OfferService() )
   .WillOnce( [&]()
      {
         EXPECT_CALL( CancelNotifierMockHelper::getInstance(), ctor( _, _, _ ) ).WillOnce( [](auto& f_notifier, auto, auto)
         {
            EXPECT_CALL( f_notifier, getCancellationHandler );
         } );

         EXPECT_CALL( *m_cancelNotifier_p, checkAndUpdateCancelNotifierIfRequestIsNewer ).WillOnce( testing::Return( true ) );

         return ara::core::Result<void>::FromValue();
      } );
   m_ecuResetRequestMock.Offer();

   EXPECT_CALL( m_ecuResetRequestMock, RequestReset( std::get<0>( GetParam() ), Eq( ara::core::nullopt ), _, _ ) ).WillOnce( [](auto, auto, auto&, auto)
      {
         ara::core::Promise<void> promise;
         promise.set_value();

         return promise.get_future();
      } );

   auto processOutput = m_ecuresetHandlerSkeleton_p->processReset( 0x01,
                                                                   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::EcuResetRequest,
                                                                   std::get<1>( GetParam() ), m_meta_info ).get();

   EXPECT_EQ( processOutput.response_code, UDSNegativeResponseCode::kPositiveResponse )
      << "Expected positive response for reset type " << static_cast<uint32_t>( std::get<0>( GetParam() ) );
}


// tuples of (ResetRequestType, UDS subfunction value)
const static std::tuple<ResetRequestType, std::uint8_t> s_resetTypes[] = {
   { ResetRequestType::kHardReset,     1 },
   { ResetRequestType::kKeyOffOnReset, 2 },
   { ResetRequestType::kSoftReset,     3 }
};

INSTANTIATE_TEST_SUITE_P(
   EcuReset_ResetType_Set,
   EcuResetRequest_UT_ResetTypes,
   testing::ValuesIn( s_resetTypes ) );

} // end anonymous namespace

/// Test cancel fails because the request id is not found.
///
/// Test Methods:
/// test_equi_class
TEST_F( EcuResetRequest_UT, cancel_requestNotify_failed )
{
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );

   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, OfferService() ).WillOnce( ::testing::Return( ara::core::Result<void>::FromValue() ) );

   m_ecuResetRequestMock.Offer();

   EXPECT_CALL( *m_cancelNotifier_p, requestNotify( 0x01 ) ).WillOnce( ::testing::Return( false ) );

   m_ecuresetHandlerSkeleton_p->cancelReset( 0x01 );
}

/// Test cancel() called when offer was not made before.
///
/// Test Methods:
/// test_equi_class
TEST_F( EcuResetRequest_UT, cancel_notOffered )
{
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );

   EXPECT_CALL( *m_cancelNotifier_p, requestNotify( _ ) ).Times( 0 );

   m_ecuresetHandlerSkeleton_p->cancelReset( 0x01 );
}

/// Test cancel() called when offer was made before and  the request id is found.
///
/// Test Methods:
/// test_equi_class
TEST_F( EcuResetRequest_UT, cancel_requestNotify_success )
{
   EcuResetRequestMock m_ecuResetRequestMock( m_instSpec );

   EXPECT_CALL( m_ecuresetHandlerSkeletonMock, OfferService() ).WillOnce( ::testing::Return( ara::core::Result<void>::FromValue() ) );

   m_ecuResetRequestMock.Offer();

   EXPECT_CALL( *m_cancelNotifier_p, requestNotify( 0x01 ) ).WillOnce( ::testing::Return( true ) );

   m_ecuresetHandlerSkeleton_p->cancelReset( 0x01 );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: EcuResetRequest_UT::testEnableRapidShutdown
///     :id: TS_UT_EcuResetRequest_UT_testEnableRapidShutdown
///     :status: accepted
///     :tags: test_interface, test_req_based
///     :tests: SWS_DM_01012, [[tr_link_pubif_testspec()]]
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
   EcuResetRequestMock                                                          m_ecuResetRequestMock( m_instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType m_meta_info;
   ara::diag::MetaInfo                                                          m_metaInfo { m_meta_info };

   ara::core::Promise<void>       cancelPromise;
   ara::diag::CancellationHandler c {};

   EXPECT_CALL( m_ecuResetRequestMock, EnableRapidShutdown ).WillOnce(
      [](auto, auto&, auto)
   {
      ara::core::Promise<void> promise {};
      promise.set_value();

      return promise.get_future();
   }
      );

   // Verify that the correct AUTOSAR API signature is used.
   // Call the "EnableRapidShutdown()" method on the mock.
   auto future = m_ecuResetRequestMock.EnableRapidShutdown( true, m_metaInfo, std::move( c ) );

   EXPECT_TRUE( future.valid() );
   EXPECT_TRUE( future.is_ready() );
}
