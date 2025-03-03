//! @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <ara/core/span.h>
#include <ara/core/vector.h>
#include <ara/diag/generic_uds_service.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/servicehandler_skeleton.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/ServiceHandlerSkeletonMock.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>

#include <gtest/gtest.h>

#include <cstdint>
#include <random>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

using ServiceHandlerSkeleton     = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::skeleton::ServiceHandlerSkeleton;
using ServiceHandlerSkeletonMock = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::skeleton::ServiceHandlerSkeletonMock;
using UdsServiceRequestType      = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType;

// This class implements the GenericUDSService Interface using gmock.
class GenericUdsServiceMock
   : public ara::diag::GenericUDSService
{
public:
   GenericUdsServiceMock( ara::core::String context )
      : ara::diag::GenericUDSService( ara::core::InstanceSpecifier( ara::core::StringView( context ) ) )
   {
   }

   ~GenericUdsServiceMock() override = default;

   MOCK_METHOD4( HandleMessageMock, ara::core::Future<ara::diag::GenericUDSService::OperationOutput>( std::uint8_t sid, ara::core::Span<const std::uint8_t> request_data, const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler && cancellation_handler ) );

   // This method is not implemented as MOCK_METHOD due to ara::diag::CancellationHandler. It is not copy constructible as per standard.
   // When gtest creates the mock function, it creates some implicit copy-constructor which collides with the original definition.
   // Solution is to define the mock method which implicitly takes ara::diag::CancellationHandler parameter as universal reference (see MOCK_METHOD above).
   ara::core::Future<ara::diag::GenericUDSService::OperationOutput> HandleMessage( std::uint8_t sid, ara::core::Span<const std::uint8_t> request_data,
                                                                                   const ara::diag::MetaInfo& meta_info,
                                                                                   ara::diag::CancellationHandler cancellation_handler ) override
   {
      return HandleMessageMock( sid, request_data, meta_info, std::move( cancellation_handler ) );
   }
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: RbDiagUdsServices_CT::largeUDSRequest
///    :id: TS_CT_RbDiagUdsServices_CT_largeUDSRequest
///    :status: accepted
///    :tests: SC_rb_diag_udsservices
///    :tags: test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that a large UDS request (1 MB) is processed successfully by rb_diag_udsservices.
///    SEQ_GenericService_Process is tested with this CT.
///
///    Procedure
///    ~~~~~~~~~
///
///    A large UDS request is sent to rb_diag_udsservice component by ara::com mock. This request is forwarded to the application interface registered for the service.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    It is verified that the request is correctly received by the application and the response sent by the application is also received correctly by the ara::com mock handler.
///
///    Test Steps
///    ----------
///
///    1. Create a pseudo-random UDS payload of size 1MB.
///    2. Create an object of GenericUdsServiceMock class which implements the GenericUdsService interface.
///        **Expected Result:**
///        OfferService() function is called.
///    3. Send the large UDS request by calling the process() method of serviceHandlerSkeleton mock object initialized after offering the interface.
///        **Expected Result:**
///        HandleMessageMock() method is called and receives the correct SID in sid parameter and correct payload in request_data parameter.
///    4. Send the payload received by HandleMessageMock() in request_data parameter as response_data.
///        **Expected Result:**
///        Correct response is received in the returned value of process() method.
///    5. Unoffer the interface.
///        **Expected Result:**
///        StopOfferService() function is called.
///
///@endverbatim
TEST( RbDiagUdsServices_CT, largeUDSRequest )
{
   constexpr std::size_t  REQUEST_MSG_SIZE { 0x100000U };
   constexpr std::size_t  UDS_REQUEST_SID_OFFSET { 0U };
   constexpr std::uint8_t SID_TRANSFER_DATA { 0x36 };

   ServiceHandlerSkeleton*                                                         serviceHandlerSkeleton_p { nullptr }; // This pointer is set and unset via the offer/stopOffer() calls
   ServiceHandlerSkeletonMock                                                      serviceHandlerSkeletonMock;
   ara::core::Vector<uint8_t>                                                      requestData( REQUEST_MSG_SIZE );      // Create a request data vector with size=1MB
   LIBARADIAGFlatBuffer::ServiceHandler                                            serviceHandler;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::ServiceHandler*> ServiceHeaderVec;
   bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock                            flatCfgFactoryMock;
   auto                                                                            flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   const LIBARADIAGFlatBuffer::flatbuffer::String instanceSpecifier { "instance_specifier" };

   // Pseudo-random number generation
   std::uniform_int_distribution<uint8_t> distribution( std::numeric_limits<uint8_t>::min(), std::numeric_limits<uint8_t>::max() );
   std::default_random_engine             defaultEngine {};

   // Fill requestData vector with pseudo-random numbers
   std::generate( requestData.begin(), requestData.end(), [&distribution, &defaultEngine]()
   {
      return distribution( defaultEngine );
   } );
   requestData[UDS_REQUEST_SID_OFFSET] = SID_TRANSFER_DATA; // Set the first byte with SID

   ara::core::Vector<uint8_t> payload( requestData );

   payload.erase( payload.begin() ); // Extract payload from the requestData (remove SID)

   ServiceHeaderVec.push_back( &serviceHandler );

   EXPECT_CALL( flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
   EXPECT_CALL( *flatBufferPtr, serviceHandler() ).Times( 2 ).WillRepeatedly( Return( &ServiceHeaderVec ) );
   EXPECT_CALL( serviceHandler, instanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );

   // Create instance of GenericUdsServiceMock class
   GenericUdsServiceMock genericUdsServiceMock( "pPort_TransferData" );

   EXPECT_CALL( serviceHandlerSkeletonMock, OfferService( _ ) ).WillOnce( [&serviceHandlerSkeleton_p](ServiceHandlerSkeleton* arg0)
   {
      // Save pointer of the skeleton object who called this function.
      serviceHandlerSkeleton_p = arg0;

      return ara::core::Result<void>{};
   } );

   EXPECT_CALL( serviceHandlerSkeletonMock, StopOfferService() ).WillOnce( [&serviceHandlerSkeleton_p]()
   {
      // Delete pointer to the skeleton object. Object is not destroyed.
      serviceHandlerSkeleton_p = nullptr;
   } );

   // Expect call on HandleMessage method called to process the received UDS Request.
   EXPECT_CALL( genericUdsServiceMock, HandleMessageMock( _, _, _, _ ) ).WillOnce( [REQUEST_MSG_SIZE, SID_TRANSFER_DATA, &payload](std::uint8_t sid, ara::core::Span<const std::uint8_t> request_data, const ara::diag::MetaInfo&, ara::diag::CancellationHandler ) -> ara::core::Future<GenericUdsServiceMock::OperationOutput>
   {
      EXPECT_EQ( sid, SID_TRANSFER_DATA );
      EXPECT_EQ( request_data.size(), REQUEST_MSG_SIZE - 1 );  // sid is removed from the request message
      // Create vector from request_data Span to compare the contents
      EXPECT_EQ( ara::core::Vector<uint8_t>( request_data.begin(), request_data.end() ), payload );

      ara::core::Promise<ara::diag::GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

      // Create response message from received request_data (payload)
      ara::diag::GenericUDSService::OperationOutput output { ara::core::Vector<uint8_t>{ request_data.begin(), request_data.end() } };
      promise.set_value( output );

      return promise.get_future();
   } );

   // Offer the service
   genericUdsServiceMock.Offer();
   ASSERT_NE( nullptr, serviceHandlerSkeleton_p );

   // Create UDS request
   auto     ara_diag_instance_specifier { ara::core::String( "pPort_TransferData" ) };
   uint32_t request_id { 1U };

   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ByteVectorType instance_specifier( ara_diag_instance_specifier.begin(), ara_diag_instance_specifier.end() );

   auto proxyFuture = serviceHandlerSkeleton_p->process( instance_specifier,
                                                         request_id,
                                                         static_cast<UdsServiceRequestType>( UdsServiceRequestType::GenericService ),
                                                         requestData,
                                                         bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType{} );


   // Retrieve the future. Since we return a future that is already fulfilled through EXPECT_CALL, we do not wait for it to become ready.
   auto outputProcess = proxyFuture.get();

   ASSERT_EQ( outputProcess.response_data, payload );

   // Stop offering the service
   genericUdsServiceMock.StopOffer();
   ASSERT_EQ( nullptr, serviceHandlerSkeleton_p );
}
