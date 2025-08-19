//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::Test;

#include <ara/core/map.h>
#include <ara/core/promise.h>
#define private   protected
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComUdsServiceSkeleton.h>
#undef private
#include <ara/diag/internal/PrivateApi.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/ServiceHandlerSkeletonMock.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceNegativeResponseCode.h>
#include <dia_ConfigurationItem.h>
#include "ara/diag/diag_error_domain.h"
#include <memory>


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

using ServiceHandlerSkeletonMock = servicehandler::skeleton::ServiceHandlerSkeletonMock;
class AraComUdsServiceSkeletonMock
   : public AraComUdsServiceSkeleton
{
public:
   AraComUdsServiceSkeletonMock()
      : AraComUdsServiceSkeleton( ara::com::InstanceIdentifier( "1234" ), ara::diag::internal::s_privateApi )
   {
   }

   virtual ~AraComUdsServiceSkeletonMock()
   {
   }

   ara::core::Map<ara::core::InstanceSpecifier, std::weak_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler>>* getHandlersMapPtr()
   {
      return &handlers;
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


class UdsServiceHandlerMock
   : public bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler
{
public:
   virtual ~UdsServiceHandlerMock()
   {
   }

   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> process( uint32_t, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType, ara::core::Span<const uint8_t> request_data, const ara::diag::MetaInfo& )
   {
      std::vector<uint8_t> myvector;

      myvector.assign( request_data.begin(), request_data.end() );
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( std::move( myvector ) );

      promise = ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>();
      promise.set_value( serviceResponse );

      return promise.get_future();
   }

   virtual void cancel( uint32_t )
   {
   }

   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> promise;
};


class AraComUdsServiceSkeleton_UT
   : public Test
{
public:
   AraComUdsServiceSkeleton_UT()
   {
   }

   virtual ~AraComUdsServiceSkeleton_UT()
   {
   }

   ServiceHandlerSkeletonMock serviceHandlerSkeletonMock;
protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

/// Test register new service handler.
/// Verify that registering the new service handler is processed successfully.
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
TEST_F( AraComUdsServiceSkeleton_UT, lookupHandler_nullptr )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;

   ASSERT_EQ( nullptr, araComUdsServiceSkeletonMock.callLookupHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ) ) );
}

/// Test lookupHandler with a registered handler for the desired specifier.
/// Verify that the registered handler should be returned.
TEST_F( AraComUdsServiceSkeleton_UT, lookupHandler_success )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         registered_service_handler_shared = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared );
   ASSERT_EQ( registered_service_handler_shared.get(), araComUdsServiceSkeletonMock.callLookupHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ) ).get() );
}

/// Test process with no registered handler for the desired specifier.
/// Verify that response with NRC GeneralReject should be returned.
TEST_F( AraComUdsServiceSkeleton_UT, process_no_handler )
{
   AraComUdsServiceSkeletonMock   araComUdsServiceSkeletonMock;
   const char*                    cstr = "ara_diag_instance_specifier";
   servicehandler::ByteVectorType ara_diag_instance_specifier( cstr, cstr + strlen( cstr ) );
   uint32_t                       request_id { 1U };
   servicehandler::ByteVectorType request_data { 0, 1, 2, 3 };
   servicehandler::MetaInfoType   meta_info     = { '0', '0', '0', '0' };
   auto                           future        = araComUdsServiceSkeletonMock.process( ara_diag_instance_specifier, request_id, servicehandler::UdsServiceRequestType::ReadDataByIdentifier, request_data, meta_info );
   auto                           outputProcess = future.get();

   ASSERT_EQ( servicehandler::UDSNegativeResponseCode::kGeneralReject, outputProcess.response_code );
}

/// Test process with a registered handler for the desired specifier.
/// Verify that response with the content yield from the ara::com service call should be returned via the onServiceResponseFutureReady method.</dd>
TEST_F( AraComUdsServiceSkeleton_UT, process_onServiceResponseFutureReady_ok )
{
   AraComUdsServiceSkeletonMock araComUdsServiceSkeletonMock;
   auto                         registered_service_handler_shared = std::make_shared<UdsServiceHandlerMock>();

   araComUdsServiceSkeletonMock.registerHandler( ara::core::InstanceSpecifier( "ara_diag_instance_specifier" ), registered_service_handler_shared );

   const char*                    cstr = "ara_diag_instance_specifier";
   servicehandler::ByteVectorType ara_diag_instance_specifier( cstr, cstr + strlen( cstr ) );
   uint32_t                       request_id { 1U };
   servicehandler::ByteVectorType request_data { 0x88, 0x89, 0x90, 0x91 };
   servicehandler::MetaInfoType   meta_info = { '0', '0', '0', '0' };

   auto future = araComUdsServiceSkeletonMock.process( ara_diag_instance_specifier, request_id, servicehandler::UdsServiceRequestType::ReadDataByIdentifier, request_data, meta_info );

   // AraComUdsServiceSkeleton::onServiceResponseFutureReady() is called via then ...

   auto outputProcess = future.get();

   ASSERT_EQ( servicehandler::UDSNegativeResponseCode::kPositiveResponse, outputProcess.response_code );
   ASSERT_EQ( 0x88, outputProcess.response_data[0] );
   ASSERT_EQ( 0x89, outputProcess.response_data[1] );
   ASSERT_EQ( 0x90, outputProcess.response_data[2] );
   ASSERT_EQ( 0x91, outputProcess.response_data[3] );
}

/// Test cancel.
/// Verify that code coverage is increased.
TEST_F( AraComUdsServiceSkeleton_UT, cancel_handler_not_Regist )
{
   AraComUdsServiceSkeletonMock   araComUdsServiceSkeletonMock;
   const char*                    cstr = "ara_diag_instance_specifier";
   servicehandler::ByteVectorType ara_diag_instance_specifier( cstr, cstr + strlen( cstr ) );
   uint32_t                       request_id { 1U };

   araComUdsServiceSkeletonMock.cancel( ara_diag_instance_specifier, request_id );
}

/// Test cancel.
/// Verify that code coverage is increased.
TEST_F( AraComUdsServiceSkeleton_UT, cancel_handler_Registed )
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

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch
