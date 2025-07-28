//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/UdsServiceHandlerMock.h"

#include <gtest/gtest.h>

using ::testing::Test;

#include <ara/core/map.h>
#define private   public
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComUdsServiceSkeleton.h>
#undef private
#include <ara/diag/internal/PrivateApi.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/ServiceHandlerSkeletonMock.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceNegativeResponseCode.h>
#include "ara/diag/diag_error_domain.h"
#include <memory>

namespace {

const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metainfo;

}
namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

using ServiceHandlerSkeletonMock = servicehandler::skeleton::ServiceHandlerSkeletonMock;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: AraComUdsServiceSkeleton_UT
///    :id: AraComUdsServiceSkeleton_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * AraComUdsServiceSkeleton::AraComUdsServiceSkeleton( const ara::com::InstanceIdentifier& instance_identifier, const ara::diag::internal::PrivateApi& )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameters, it just initializes some members,
///              therefore equivalence classes/boundary test technique could not be applied.
///
///      * void AraComUdsServiceSkeleton::registerHandler( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> handler )
///         * Input: ara_diag_instance_specifier[const ara::core::InstanceSpecifier&]
///            * Any: registerHandler_NewHandler
///         * Input: handler[std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler>]
///            * Any: registerHandler_NewHandler
///         * Input: result.second[bool]
///            * true: registerHandler_NewHandler
///            * false: registerHandler_SameHandlerAlreadyRegistered
///         * Input: registered_service_handler[std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler>]
///            * Invalid: registerHandler_ExpiredHandlerAlreadyRegistered
///            * = handler: registerHandler_SameHandlerAlreadyRegistered
///            * != handler: registerHandler_ErrorDifferentHandlerForSameInstanceIdentifier
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void AraComUdsServiceSkeleton::offer()
///         * Input: count[size_t]
///            * [0..OFFERED_ONCE]
///               0: offer_stopOffer
///            * [OFFERED_ONCE + 1..SIZE_MAX]
///               OFFERED_ONCE + 1: offer_stopOffer
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void AraComUdsServiceSkeleton::stopOffer()
///         * Input: count[size_t]
///            * = OFFERED_ONCE: offer_stopOffer
///            * != OFFERED_ONCE: offer_stopOffer
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> AraComUdsServiceSkeleton::lookupHandler( const ara::core::InstanceSpecifier& ara_diag_instance_specifier )
///         * Input: ara_diag_instance_specifier[const ara::core::InstanceSpecifier&]
///            * Any: lookupHandler_success
///         * Input: m_handlers.find( ara_diag_instance_specifier )
///            * m_handlers.end(): lookupHandler_nullptr
///            * != m_handlers.end(): lookupHandler_success
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Future<servicehandler::Outputprocess> AraComUdsServiceSkeleton::process( const servicehandler::ByteVectorType ara_diag_instance_specifier, uint32_t request_id, const servicehandler::UdsServiceRequestType f_requestType, const servicehandler::ByteVectorType f_requestData, const servicehandler::MetaInfoType f_metaInfo )
///         * Input: ara_diag_instance_specifier[const servicehandler::ByteVectorType]
///            * Any: process_onServiceResponseFutureReady_ok
///         * Input: request_id[uint32_t]
///            * startRequestId: process_initRequest_onServiceResponseFutureReady_ok
///            * !=startRequestId: process_onServiceResponseFutureReady_ok
///         * Input: f_requestType[bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType]
///            * Any: process_onServiceResponseFutureReady_ok
///         * Input: handler[std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler>]
///            * Valid: process_onServiceResponseFutureReady_ok
///            * Invalid: process_no_handler
///         * Input: f_requestData[ara::core::Span<const uint8_t>]
///            * Any: process_onServiceResponseFutureReady_ok
///         * Input: f_metaInfo[const ara::diag::MetaInfo&]
///            * Any: process_onServiceResponseFutureReady_ok
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void AraComUdsServiceSkeleton::initRequestIds()
///         * Input: m_handlers[ara::core::Map<ara::core::InstanceSpecifier, std::weak_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler>>]
///            * Empty: initRequestIds_no_handlers
///            * NotEmpty: initRequestIds_with_handler
///         * Input: handler[std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler>]
///            * Valid: initRequestIds_with_handler
///            * Invalid: initRequestIds_with_handler_nullptr
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void AraComUdsServiceSkeleton::cancel( const servicehandler::ByteVectorType ara_diag_instance_specifier, const uint32_t request_id )
///         * Input: ara_diag_instance_specifier[const servicehandler::ByteVectorType]
///            * Any: cancel_handler_Registered
///         * Input: request_id[const uint32_t]
///            * Any: cancel_handler_Registered
///         * Input: handler[std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler>]
///            * Valid: cancel_handler_Registered
///            * Invalid: cancel_handler_not_Registered
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<servicehandler::Outputprocess> AraComUdsServiceSkeleton::onServiceResponseFutureReady( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> serviceResponseFuture )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameter, it just passes it to other method calls, therefore equivalence classes/boundary
///              test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///@endverbatim

class AraComUdsServiceSkeletonMock
   : public AraComUdsServiceSkeleton
{
public:
   AraComUdsServiceSkeletonMock()
      : AraComUdsServiceSkeleton( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), ara::diag::internal::s_privateApi )
   {
   }

   virtual ~AraComUdsServiceSkeletonMock()
   {
   }

   ara::core::Map<ara::core::InstanceSpecifier, std::weak_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler>>* getHandlersMapPtr()
   {
      return &m_handlers;
   }

   std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> callLookupHandler( ara::core::InstanceSpecifier ara_diag_instance_specifier )
   {
      return lookupHandler( ara_diag_instance_specifier );
   }

   void callOnServiceResponseFutureReady( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> serviceResponseFuture )
   {
      onServiceResponseFutureReady( std::move( serviceResponseFuture ) );
   }
};

class AraComUdsServiceSkeleton_UT
   : public Test
{
public:
   ServiceHandlerSkeletonMock serviceHandlerSkeletonMock;
};

/// Test register new service handler.
/// Verify that registering the new service handler is processed successfully.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, registerHandler_NewHandler )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         pHandlersMap = araComUdsServiceSkeletonMock.getHandlersMapPtr();

   ASSERT_TRUE( pHandlersMap->empty() );
   auto registered_service_handler_shared = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared );
   ASSERT_EQ( 1, pHandlersMap->size() );
}

/// Test register the same service handler again.
/// Verify that registering the same service handler again will not change the previously available state.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, registerHandler_SameHandlerAlreadyRegistered )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         pHandlersMap = araComUdsServiceSkeletonMock.getHandlersMapPtr();

   ASSERT_TRUE( pHandlersMap->empty() );
   auto registered_service_handler_shared = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared );
   ASSERT_EQ( 1, pHandlersMap->size() );
   ASSERT_EQ( registered_service_handler_shared.get(), pHandlersMap->at( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ) ).lock().get() );
   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared );
   ASSERT_EQ( 1, pHandlersMap->size() );
   ASSERT_EQ( registered_service_handler_shared.get(), pHandlersMap->at( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ) ).lock().get() );
}

/// Test register a by now expired service handler again.
/// Verify that registering the service handler is processed successfully and the service handler is updated.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, registerHandler_ExpiredHandlerAlreadyRegistered )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         pHandlersMap = araComUdsServiceSkeletonMock.getHandlersMapPtr();

   ASSERT_TRUE( pHandlersMap->empty() );
   auto expired_registered_service_handler_shared = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), expired_registered_service_handler_shared );
   ASSERT_EQ( 1, pHandlersMap->size() );
   ASSERT_EQ( expired_registered_service_handler_shared.get(), pHandlersMap->at( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ) ).lock().get() );
   expired_registered_service_handler_shared.reset();
   ASSERT_FALSE( expired_registered_service_handler_shared );
   ASSERT_TRUE( pHandlersMap->at( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ) ).expired() );

   auto registered_service_handler_shared = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared );
   ASSERT_EQ( 1, pHandlersMap->size() );
   ASSERT_EQ( registered_service_handler_shared.get(), pHandlersMap->at( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ) ).lock().get() );
}

/// Test register a different services handler.
/// Verify that registering a different service handler will not change the previously available state.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, registerHandler_ErrorDifferentHandlerForSameInstanceIdentifier )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         pHandlersMap = araComUdsServiceSkeletonMock.getHandlersMapPtr();

   ASSERT_TRUE( pHandlersMap->empty() );
   auto registered_service_handler_shared_1 = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared_1 );
   ASSERT_EQ( 1, pHandlersMap->size() );
   ASSERT_EQ( registered_service_handler_shared_1.get(), pHandlersMap->at( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ) ).lock().get() );

   auto registered_service_handler_shared_2 = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared_2 );
   ASSERT_EQ( 1, pHandlersMap->size() );
   ASSERT_EQ( registered_service_handler_shared_1.get(), pHandlersMap->at( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ) ).lock().get() );
}

/// Test offer and stop offer.
/// Verify that Offer and stopOffer are processed correctly, offering the service only with the first call to offer and stop offering when the same amount of calls to stop happened.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, offer_stopOffer )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;

   EXPECT_CALL( serviceHandlerSkeletonMock, OfferService( ::testing::_ ) ).Times( 1 );
   EXPECT_CALL( serviceHandlerSkeletonMock, StopOfferService() ).Times( 1 );


   araComUdsServiceSkeletonMock.offer();
   araComUdsServiceSkeletonMock.offer();     // will not call OfferService of ServiceHandlerSkeleton
   araComUdsServiceSkeletonMock.stopOffer();
   araComUdsServiceSkeletonMock.stopOffer(); // will not call StopOfferService of ServiceHandlerSkeleton
}

/// Test offer in case of error.
/// Verify that return value is kGenericError.
TEST_F( AraComUdsServiceSkeleton_UT, offer_Error )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;

   auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( serviceHandlerSkeletonMock, OfferService( ::testing::_ ) ).Times( 1 ).WillOnce( testing::Return( result ) );

   araComUdsServiceSkeletonMock.offer();
}

/// Test lookupHandler with no registered handler for the desired specifier.
/// Verify that nullptr is returned.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, lookupHandler_nullptr )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;

   ASSERT_EQ( nullptr, araComUdsServiceSkeletonMock.callLookupHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ) ) );
}

/// Test lookupHandler with a registered handler for the desired specifier.
/// Verify that the registered handler should be returned.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, lookupHandler_success )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         registered_service_handler_shared = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared );
   ASSERT_EQ( registered_service_handler_shared.get(), araComUdsServiceSkeletonMock.callLookupHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ) ).get() );
}

/// Test process with no registered handler for the desired specifier.
/// Verify that response with NRC GeneralReject should be returned.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, process_no_handler )
{
   AraComUdsServiceSkeletonMock   araComUdsServiceSkeletonMock;
   const char*                    cstr = "ara_diag_instance_specifier";
   servicehandler::ByteVectorType ara_diag_instance_specifier( cstr, cstr + strlen( cstr ) );
   uint32_t                       request_id { 1U };
   servicehandler::ByteVectorType request_data { 0, 1, 2, 3 };
   servicehandler::MetaInfoType   meta_info { metainfo };

   auto future        = araComUdsServiceSkeletonMock.process( ara_diag_instance_specifier, request_id, servicehandler::UdsServiceRequestType::ReadDataByIdentifier, request_data, meta_info );
   auto outputProcess = future.get();

   ASSERT_EQ( servicehandler::UDSNegativeResponseCode::kGeneralReject, outputProcess.response_code );
}

/// Test process with a registered handler for the desired specifier.
/// Verify that response with the content yield from the ara::com service call should be returned via the onServiceResponseFutureReady method.</dd>
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, process_onServiceResponseFutureReady_ok )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         registered_service_handler_shared = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared );

   const char*                    cstr = "ara_diag_instance_specifier";
   servicehandler::ByteVectorType ara_diag_instance_specifier( cstr, cstr + strlen( cstr ) );
   uint32_t                       request_id { 1U };
   servicehandler::ByteVectorType request_data { 0x88, 0x89, 0x90, 0x91 };
   servicehandler::MetaInfoType   meta_info { metainfo };

   auto future = araComUdsServiceSkeletonMock.process( ara_diag_instance_specifier, request_id, servicehandler::UdsServiceRequestType::ReadDataByIdentifier, request_data, meta_info );

   // AraComUdsServiceSkeleton::onServiceResponseFutureReady() is called via then ...

   auto outputProcess = future.get();

   ASSERT_EQ( servicehandler::UDSNegativeResponseCode::kPositiveResponse, outputProcess.response_code );
   ASSERT_EQ( 0x88, outputProcess.response_data[0] );
   ASSERT_EQ( 0x89, outputProcess.response_data[1] );
   ASSERT_EQ( 0x90, outputProcess.response_data[2] );
   ASSERT_EQ( 0x91, outputProcess.response_data[3] );
}

/// Test process with a registered handler for the desired specifier and request ID is 0.
/// Verify that response with the content yield from the ara::com service call should be returned via the onServiceResponseFutureReady method.</dd>
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, process_initRequest_onServiceResponseFutureReady_ok )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         registered_service_handler_shared = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared );

   const char*                    cstr = "ara_diag_instance_specifier";
   servicehandler::ByteVectorType ara_diag_instance_specifier( cstr, cstr + strlen( cstr ) );
   uint32_t                       request_id { 0U };
   servicehandler::ByteVectorType request_data { 0x88, 0x89, 0x90, 0x91 };
   servicehandler::MetaInfoType   meta_info { metainfo };

   EXPECT_CALL( *registered_service_handler_shared, initRequestId() ).Times( 1 );
   auto future = araComUdsServiceSkeletonMock.process( ara_diag_instance_specifier, request_id, servicehandler::UdsServiceRequestType::ReadDataByIdentifier, request_data, meta_info );

   // AraComUdsServiceSkeleton::onServiceResponseFutureReady() is called via then ...

   auto outputProcess = future.get();

   ASSERT_EQ( servicehandler::UDSNegativeResponseCode::kPositiveResponse, outputProcess.response_code );
   ASSERT_EQ( 0x88, outputProcess.response_data[0] );
   ASSERT_EQ( 0x89, outputProcess.response_data[1] );
   ASSERT_EQ( 0x90, outputProcess.response_data[2] );
   ASSERT_EQ( 0x91, outputProcess.response_data[3] );
}

/// Test cancel with an unregistered service handler
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, cancel_handler_not_Registered )
{
   AraComUdsServiceSkeletonMock   araComUdsServiceSkeletonMock;
   const char*                    cstr = "ara_diag_instance_specifier";
   servicehandler::ByteVectorType ara_diag_instance_specifier( cstr, cstr + strlen( cstr ) );
   uint32_t                       request_id { 1U };

   araComUdsServiceSkeletonMock.cancel( ara_diag_instance_specifier, request_id );
}

/// Test cancel with a registered service handler
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, cancel_handler_Registered )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         pHandlersMap = araComUdsServiceSkeletonMock.getHandlersMapPtr();

   ASSERT_TRUE( pHandlersMap->empty() );
   auto registered_service_handler_shared = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared );
   ASSERT_EQ( 1, pHandlersMap->size() );

   const char*                    cstr = "ara_diag_instance_specifier";
   servicehandler::ByteVectorType ara_diag_instance_specifier( cstr, cstr + strlen( cstr ) );
   uint32_t                       request_id { 1U };

   araComUdsServiceSkeletonMock.cancel( ara_diag_instance_specifier, request_id );
}

/// Test initRequestIds without registered service handlers.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, initRequestIds_no_handlers )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         pHandlersMap = araComUdsServiceSkeletonMock.getHandlersMapPtr();

   ASSERT_TRUE( pHandlersMap->empty() );

   araComUdsServiceSkeletonMock.initRequestIds();
}

/// Test initRequestIds having one registered service handler.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, initRequestIds_with_handler )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         pHandlersMap = araComUdsServiceSkeletonMock.getHandlersMapPtr();

   ASSERT_TRUE( pHandlersMap->empty() );
   auto registered_service_handler_shared = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared );
   ASSERT_EQ( 1, pHandlersMap->size() );

   EXPECT_CALL( *registered_service_handler_shared, initRequestId() ).Times( 1 );
   araComUdsServiceSkeletonMock.initRequestIds();
}

/// Test initRequestIds while having an invalid service handler registered.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeleton_UT, initRequestIds_with_handler_nullptr )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         pHandlersMap = araComUdsServiceSkeletonMock.getHandlersMapPtr();

   ASSERT_TRUE( pHandlersMap->empty() );

   {
      auto registered_service_handler_shared = std::make_shared<UdsServiceHandlerMock>();

      araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared );
   }
   // registered_service_handler_shared out of scope, lock of internal weak poiter returns now nullptr
   ASSERT_EQ( 1, pHandlersMap->size() );

   araComUdsServiceSkeletonMock.initRequestIds();
}

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch
