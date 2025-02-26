//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <array>
#include <memory>
#include <gtest/gtest.h>

#include "AraUdsServiceHandlerMock.h"

#include <ara/diag/diag_error_domain.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#include <ara/diag/internal/PrivateApi.h>

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Address;
using ::testing::Property;
using ::testing::Le;
using ::testing::Pointer;
using ::testing::Return;
using ara::diag::internal::CancelNotifierMockHelper;
using bosch::vrte::dia::rb_diag_common::Logger;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: AraUdsServiceHandler_UT
///    :id: AraUdsServiceHandler_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * AraUdsServiceHandler::AraUdsServiceHandler( const ara::core::InstanceSpecifier& f_ara_diag_instance_specifier )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameter, it just initializes a member, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void AraUdsServiceHandler::registerHandler( std::shared_ptr<AraUdsServiceHandler> f_handler )
///         * Input: f_handler[std::shared_ptr<AraUdsServiceHandler>]
///            * Valid: registerHandler
///            * Invalid: registerHandler_nullptr
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<void> AraUdsServiceHandler::offer()
///         * Input: m_isOffered[bool]
///            * true: offer_twice
///            * false: offer
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void AraUdsServiceHandler::stopOffer()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls an internal method, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> AraUdsServiceHandler::process( std::uint32_t f_requestId, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType, ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo )
///         * Input: m_isOffered[bool]
///            * true: process
///            * false: process_noOffer
///         * Input: f_requestId[uint32_t]
///            * Any: process_stopOffer
///         * Input: f_requestType[bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType]
///            * Confirmation: process_reorderedConfirmation
///            * NotConfirmation: process
///         * Input: isRequestNewer[bool]
///            * true: process
///            * false: process_reordered
///         * Input: f_requestData[ara::core::Span<const uint8_t>]
///            * Any: process
///         * Input: f_metaInfo[const ara::diag::MetaInfo&]
///            * Any: process
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void AraUdsServiceHandler::cancel( std::uint32_t f_requestId )
///         * Input: m_isOffered[bool]
///            * true: cancel, cancel_requestNotifyError
///            * false: cancel_noOffer
///         * Input: f_requestId[uint32_t]
///            * Any: cancel_stopOffer
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void AraUdsServiceHandler::initRequestId()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, it just calls an external method, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///@endverbatim
class AraUdsServiceHandler_UT
   : public ::testing::Test
{
protected:
   ara::diag::internal::CancelNotifier*                                         m_cancelNotifier_p {};
   ara::core::InstanceSpecifier                                                 m_instSpec { "Executable/Port" };
   std::shared_ptr<AraUdsServiceHandlerMock>                                    m_araUdsServiceHandlerMock {};
   std::uint32_t                                                                m_requestId { 42 };
   std::uint32_t                                                                m_currentRequestId { 0 };
   UdsServiceRequestType                                                        m_requestType { UdsServiceRequestType::ReadDataByIdentifier };
   std::array<uint8_t, 5>                                                       m_requestData {};
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType m_metaInfoType {};
   ara::diag::MetaInfo                                                          m_metaInfo { m_metaInfoType };


   AraUdsServiceHandler_UT()
   {
      EXPECT_CALL( CancelNotifierMockHelper::getInstance(), ctor( _, m_currentRequestId, _ ) ).WillOnce( [this](auto& f_notifier, auto, auto)
      {
         m_cancelNotifier_p = &f_notifier;
      } );
      m_araUdsServiceHandlerMock = std::make_shared<AraUdsServiceHandlerMock>( m_instSpec );
   }

   void expectUpdateCancelNotifier( std::uint32_t f_requestId )
   {
      // Sequence for the update of m_cancelNotifier
      ::testing::InSequence cancelNotifierSeq;

      EXPECT_CALL( CancelNotifierMockHelper::getInstance(), ctor( _, f_requestId, _ ) )
      .WillOnce( [](auto& f_notifier, auto, auto)
      {
         EXPECT_CALL( f_notifier, getCancellationHandler );
      } );

      EXPECT_CALL( *m_cancelNotifier_p, checkAndUpdateCancelNotifierIfRequestIsNewer )
      .WillOnce( [this, f_requestId](auto&&) -> bool
      {
         if( f_requestId > m_currentRequestId )
         {
            m_currentRequestId = f_requestId;

            return true;
         }

         return false;
      } );
   }
};

/// Test whether the AraUdsServiceHandler is properly constructed and all
/// public and protected members are properly set up.
TEST_F( AraUdsServiceHandler_UT, constructor )
{
   EXPECT_EQ( m_instSpec, m_araUdsServiceHandlerMock->get_ara_diag_instance_specifier() );
}

/// Test normal operation of registerHandler().
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, registerHandler )
{
   EXPECT_CALL( *m_araUdsServiceHandlerMock, implRegisterHandler( Pointer( m_araUdsServiceHandlerMock.get() ) ) );

   m_araUdsServiceHandlerMock->registerHandler( m_araUdsServiceHandlerMock );
}

/// Test that registerHandler() aborts if argument is a nullptr.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, registerHandler_nullptr )
{
   EXPECT_DEATH(
   {
      EXPECT_CALL( *m_araUdsServiceHandlerMock, implRegisterHandler ).Times( 0 );

      m_araUdsServiceHandlerMock->registerHandler( nullptr );
   },
      "registerHandler()" );
}

/// Test normal operation of offer.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, offer )
{
   EXPECT_CALL( *m_araUdsServiceHandlerMock, implOffer );

   auto result = m_araUdsServiceHandlerMock->offer();

   EXPECT_TRUE( result.HasValue() );
}

/// Check that error is raised if offered twice.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, offer_twice )
{
   EXPECT_CALL( *m_araUdsServiceHandlerMock, implOffer ).Times( 1 );

   auto result = m_araUdsServiceHandlerMock->offer();

   EXPECT_TRUE( result.HasValue() );

   result = m_araUdsServiceHandlerMock->offer();

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kAlreadyOffered ) );
}

/// Test normal operation of stopOffer().
TEST_F( AraUdsServiceHandler_UT, stopOffer )
{
   m_araUdsServiceHandlerMock->offer();

   EXPECT_CALL( Logger::getLogger(), LogMessage( Le( Logger::LogLevel::enINFO ) ) ).Times( 0 );
   EXPECT_CALL( *m_araUdsServiceHandlerMock, implStopOffer );

   m_araUdsServiceHandlerMock->stopOffer();
}

/// Check that log entry is produced if offer is stopped twice.
TEST_F( AraUdsServiceHandler_UT, stopOffer_twice )
{
   m_araUdsServiceHandlerMock->offer();

   EXPECT_CALL( Logger::getLogger(), LogMessage( Le( Logger::LogLevel::enINFO ) ) ).Times( 0 );
   EXPECT_CALL( *m_araUdsServiceHandlerMock, implStopOffer );

   m_araUdsServiceHandlerMock->stopOffer();

   EXPECT_CALL( Logger::getLogger(), LogMessage( Le( Logger::LogLevel::enINFO ) ) ).Times( AtLeast( 1 ) );
   EXPECT_CALL( *m_araUdsServiceHandlerMock, implStopOffer );

   m_araUdsServiceHandlerMock->stopOffer();
}

/// Check that log entry is produced if stopOffer() is called without offer().
TEST_F( AraUdsServiceHandler_UT, stopOffer_withoutOffer )
{
   EXPECT_CALL( Logger::getLogger(), LogMessage( Le( Logger::LogLevel::enINFO ) ) ).Times( AtLeast( 1 ) );
   EXPECT_CALL( *m_araUdsServiceHandlerMock, implStopOffer );

   m_araUdsServiceHandlerMock->stopOffer();
}

/// Test normal operation of process().
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, process )
{
   m_araUdsServiceHandlerMock->offer();

   // There should not be any log messages
   EXPECT_CALL( Logger::getLogger(), LogMessage( Le( Logger::LogLevel::enINFO ) ) )
   .Times( 0 );

   expectUpdateCancelNotifier( m_requestId );

   EXPECT_CALL( *m_araUdsServiceHandlerMock, implProcess(
                   m_requestType,
                   Property( &ara::core::Span<const uint8_t>::data, m_requestData.data() ),
                   Address( &m_metaInfo ),
                   _ ) )
   .WillOnce( [](auto, auto, auto&, auto&&)
   {
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
      ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode> promise;
      promise.set_value( serviceResponse );

      return promise.get_future();
   } );

   auto future = m_araUdsServiceHandlerMock->process( m_requestId, m_requestType, m_requestData, m_metaInfo );

   EXPECT_EQ( future.get().getResponseCode(), UdsServiceNegativeResponseCode::kPositiveResponse );
}

/// Test process() without offer().
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, process_noOffer )
{
   EXPECT_CALL( *m_cancelNotifier_p, checkAndUpdateCancelNotifierIfRequestIsNewer )
   .Times( 0 );

   EXPECT_CALL( *m_araUdsServiceHandlerMock, implProcess )
   .Times( 0 );

   auto future = m_araUdsServiceHandlerMock->process( m_requestId, m_requestType, m_requestData, m_metaInfo );

   EXPECT_EQ( future.get().getResponseCode(), UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Test process() when offer is stopped.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, process_stopOffer )
{
   m_araUdsServiceHandlerMock->offer();
   m_araUdsServiceHandlerMock->stopOffer();

   EXPECT_CALL( *m_cancelNotifier_p, checkAndUpdateCancelNotifierIfRequestIsNewer )
   .Times( 0 );

   EXPECT_CALL( *m_araUdsServiceHandlerMock, implProcess )
   .Times( 0 );

   auto future = m_araUdsServiceHandlerMock->process( m_requestId, m_requestType, m_requestData, m_metaInfo );

   EXPECT_EQ( future.get().getResponseCode(), UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Test process() with reordered requests.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, process_reordered )
{
   m_araUdsServiceHandlerMock->offer();

   // Simulate first request was with higher requestId
   m_currentRequestId = m_requestId + 1;

   expectUpdateCancelNotifier( m_requestId );

   // There should be a warning logged
   EXPECT_CALL( Logger::getLogger(), LogMessage( Le( Logger::LogLevel::enWARN ) ) );

   // implProcess shall not be called because the request is old
   EXPECT_CALL( *m_araUdsServiceHandlerMock, implProcess )
   .Times( 0 );

   auto future = m_araUdsServiceHandlerMock->process( m_requestId, m_requestType, m_requestData, m_metaInfo );

   EXPECT_EQ( future.get().getResponseCode(), UdsServiceNegativeResponseCode::kGeneralReject );
}

/// Test process() with reordered requests but with UdsServiceRequestType::Confirmation.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, process_reorderedConfirmation )
{
   m_araUdsServiceHandlerMock->offer();

   // Simulate first request was with higher requestId
   m_currentRequestId = m_requestId + 1;

   EXPECT_CALL( CancelNotifierMockHelper::getInstance(), ctor( _, m_requestId, _ ) )
   .WillOnce( [](auto& f_notifier, auto, auto)
   {
      EXPECT_CALL( f_notifier, getCancellationHandler );
   } );

   EXPECT_CALL( *m_cancelNotifier_p, checkAndUpdateCancelNotifierIfRequestIsNewer )
   .Times( 0 );

   // There should not be any log messages
   EXPECT_CALL( Logger::getLogger(), LogMessage( Le( Logger::LogLevel::enINFO ) ) )
   .Times( 0 );

   EXPECT_CALL( *m_araUdsServiceHandlerMock, implProcess )
   .WillOnce( [](auto, auto, auto&, auto&&)
   {
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
      ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode> promise;
      promise.set_value( serviceResponse );

      return promise.get_future();
   } );

   auto future = m_araUdsServiceHandlerMock->process( m_requestId, UdsServiceRequestType::Confirmation, m_requestData, m_metaInfo );

   EXPECT_EQ( future.get().getResponseCode(), UdsServiceNegativeResponseCode::kPositiveResponse );
}

/// Test normal operation of cancel().
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, cancel )
{
   m_araUdsServiceHandlerMock->offer();

   // There should not be any log messages
   EXPECT_CALL( Logger::getLogger(), LogMessage( Le( Logger::LogLevel::enINFO ) ) )
   .Times( 0 );

   EXPECT_CALL( *m_cancelNotifier_p, requestNotify( m_requestId ) )
   .WillOnce( Return( true ) );

   m_araUdsServiceHandlerMock->cancel( m_requestId );
}

/// Test cancel() without offer().
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, cancel_noOffer )
{
   EXPECT_CALL( *m_cancelNotifier_p, requestNotify( m_requestId ) )
   .Times( 0 );

   m_araUdsServiceHandlerMock->cancel( m_requestId );
}

/// Test cancel() when offer is stopped.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, cancel_stopOffer )
{
   m_araUdsServiceHandlerMock->offer();
   m_araUdsServiceHandlerMock->stopOffer();

   EXPECT_CALL( *m_cancelNotifier_p, requestNotify( m_requestId ) )
   .Times( 0 );

   m_araUdsServiceHandlerMock->cancel( m_requestId );
}

/// Test cancel() with error on requestNotify.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraUdsServiceHandler_UT, cancel_requestNotifyError )
{
   m_araUdsServiceHandlerMock->offer();

   // There should be a warning logged
   EXPECT_CALL( Logger::getLogger(), LogMessage( Le( Logger::LogLevel::enWARN ) ) );

   EXPECT_CALL( *m_cancelNotifier_p, requestNotify( m_requestId ) )
   .WillOnce( Return( false ) );

   m_araUdsServiceHandlerMock->cancel( m_requestId );
}

/// Test initRequestId().
TEST_F( AraUdsServiceHandler_UT, initRequestId )
{
   EXPECT_CALL( *m_cancelNotifier_p, initRequestId() ).Times( 1 );
   m_araUdsServiceHandlerMock->initRequestId();
}
