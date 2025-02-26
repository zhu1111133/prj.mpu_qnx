//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "ara/diag/internal/CancelNotifier.h"

#include <ara/diag/cancellation_handler.h>

using ara::diag::internal::CancelNotifier;
using ara::diag::CancellationHandlerMockHelper;

#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::_;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CancelNotifier_UT
///    :id: CancelNotifier_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * CancelNotifier::CancelNotifier( uint32_t f_requestId )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameters, it just initializes some members,
///              therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CancellationHandler CancelNotifier::getCancellationHandler()
///         *Test techniques rationale:*
///            * the method has no parameters, it just returns a response, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * bool CancelNotifier::checkAndUpdateCancelNotifierIfRequestIsNewer( CancelNotifier&& f_notifier )
///         * Input: isValid()[bool]
///            * true: checkAndUpdateCancelNotifierIfRequestIsNewer_incomingNewer
///            * false: checkAndUpdateCancelNotifierIfRequestIsNewer_cancel
///         * Input: f_notifier.isValid()[bool]
///            * true: checkAndUpdateCancelNotifierIfRequestIsNewer_incomingSame
///            * false: checkAndUpdateCancelNotifierIfRequestIsNewer_incomingInvalid
///         * Input: isRequestIdNewer()[bool]
///            * true: checkAndUpdateCancelNotifierIfRequestIsNewer_incomingNewer
///            * false: checkAndUpdateCancelNotifierIfRequestIsNewer_incomingOlder
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * bool CancelNotifier::initRequestId()
///         *Test techniques rationale:*
///            * the method just calls an internal method therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * CancelNotifier::isRequestIdNewer( std::uint32_t f_requestId ) const
///         * Input: f_requestId[uint32_t]
///            * [0..m_requestId-1]
///               * ( m_requestId - f_requestId ) < = UINT32_MAX / divideInHalf:
///                  * 1: checkAndUpdateCancelNotifierIfRequestIsNewer_incomingOlder
///               * ( m_requestId - f_requestId ) > UINT32_MAX / divideInHalf:
///                  * UINT32_MAX-1: checkAndUpdateCancelNotifierIfRequestIsNewer_uint32max
///            * [m_requestId..UINT32_MAX]
///               * ( f_requestId - m_requestId ) < UINT32_MAX / divideInHalf:
///                  * 1: checkAndUpdateCancelNotifierIfRequestIsNewer_incomingNewer
///               * ( f_requestId - m_requestId ) >= UINT32_MAX / divideInHalf:
///                  * UINT32_MAX-1: checkAndUpdateCancelNotifierIfRequestIsNewer_uint32max
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * void CancelNotifier::cancel()
///         *Test techniques rationale:*
///            * the method doesn't have any parameters therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * bool CancelNotifier::isValid( void ) const
///         * Input: m_requestId[uint32_t]
///            * 0: checkAndUpdateCancelNotifierIfRequestIsNewer_incomingInvalid
///            * !=0: checkAndUpdateCancelNotifierIfRequestIsNewer_incomingNewer
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * bool CancelNotifier::requestNotify( uint32_t f_requestId )
///         * Input: f_requestId[uint32_t]
///            * m_requestId : requestNotify, requestNotify_twice
///            * != m_requestId: requestNotify_nonMatchingId
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///@endverbatim

class CancelNotifier_UT
   : public ::testing::Test
{
public:
   /// Helper function that calls getCancellationHandler() and returns
   /// the future that it passed to the CancellationHandler constructor
   ara::core::Future<void> getCancellationHandlerFuture( CancelNotifier& f_notifier )
   {
      ara::core::Future<void> cancellationHandlerFuture;

      EXPECT_CALL( CancellationHandlerMockHelper::getInstance(), ctor )
      .WillOnce( [&](auto&, auto f_future)
      {
         cancellationHandlerFuture = std::move( f_future );
      } );

      f_notifier.getCancellationHandler();

      return cancellationHandlerFuture;
   }

   CancelNotifier m_notifier { 0 };
};

/// Test whether CancelNotifier can be created and whether it contains the correct request ID
TEST_F( CancelNotifier_UT, ctor )
{
   CancelNotifier notifier { 42 };
}

/// Test whether getCancellationHandler creates a proper CancellationHandler
TEST_F( CancelNotifier_UT, getCancellationHandler )
{
   CancelNotifier notifier { 42 };

   auto cancellationHandlerFuture = getCancellationHandlerFuture( notifier );

   EXPECT_TRUE( cancellationHandlerFuture.valid() );
   EXPECT_FALSE( cancellationHandlerFuture.is_ready() );
}

/// Test requestNotify with a matching request ID
///
/// Test Methods:
/// test_equi_class
TEST_F( CancelNotifier_UT, requestNotify )
{
   CancelNotifier notifier { 42 };
   auto           cancellationHandlerFuture = getCancellationHandlerFuture( notifier );

   auto result = notifier.requestNotify( 42 );

   EXPECT_TRUE( result );
   ASSERT_TRUE( cancellationHandlerFuture.is_ready() );
   EXPECT_TRUE( cancellationHandlerFuture.GetResult().HasValue() );
}

/// Test requestNotify with a request ID that does not match
///
/// Test Methods:
/// test_equi_class
TEST_F( CancelNotifier_UT, requestNotify_nonMatchingId )
{
   CancelNotifier notifier { 42 };
   auto           cancellationHandlerFuture = getCancellationHandlerFuture( notifier );

   auto result = notifier.requestNotify( 43 );

   EXPECT_FALSE( result );
   EXPECT_TRUE( cancellationHandlerFuture.valid() );
   EXPECT_FALSE( cancellationHandlerFuture.is_ready() );
}

/// Test requestNotify called twice
/// This should not throw an exception and original CancellationHandler should
/// stay valid
///
/// Test Methods:
/// test_equi_class
TEST_F( CancelNotifier_UT, requestNotify_twice )
{
   CancelNotifier notifier { 42 };
   auto           cancellationHandlerFuture = getCancellationHandlerFuture( notifier );

   notifier.requestNotify( 42 );

   notifier.requestNotify( 0 );
   ASSERT_TRUE( cancellationHandlerFuture.is_ready() );
   EXPECT_TRUE( cancellationHandlerFuture.GetResult().HasValue() );
}


/// Test whether checkAndUpdateCancelNotifierIfRequestIsNewer updates if the current
/// request is invalid (e.g. cancelled request).
///
/// Test Methods:
/// test_equi_class
TEST_F( CancelNotifier_UT, checkAndUpdateCancelNotifierIfRequestIsNewer_cancel )
{
   CancelNotifier first_notifier { 42 };
   auto           first_future = getCancellationHandlerFuture( first_notifier );

   EXPECT_TRUE( m_notifier.checkAndUpdateCancelNotifierIfRequestIsNewer( std::move( first_notifier ) ) );

   m_notifier.requestNotify( 42 );
   ASSERT_TRUE( first_future.is_ready() );
   EXPECT_TRUE( first_future.GetResult().HasValue() );
}

/// Test initRequestId
TEST_F( CancelNotifier_UT, initRequestId )
{
   CancelNotifier reinitialization_notifier { 1 };
   auto           reinitialization_future = getCancellationHandlerFuture( reinitialization_notifier );

   m_notifier.initRequestId();
}

/// Test whether checkAndUpdateCancelNotifierIfRequestIsNewer does not update if the
/// incoming request is older
///
/// Test Methods:
/// test_equi_class
TEST_F( CancelNotifier_UT, checkAndUpdateCancelNotifierIfRequestIsNewer_incomingOlder )
{
   CancelNotifier first_notifier { 42 };
   auto           first_future = getCancellationHandlerFuture( first_notifier );
   CancelNotifier second_notifier { 41 };
   auto           second_future = getCancellationHandlerFuture( second_notifier );

   EXPECT_TRUE( m_notifier.checkAndUpdateCancelNotifierIfRequestIsNewer( std::move( first_notifier ) ) );

   EXPECT_FALSE( m_notifier.checkAndUpdateCancelNotifierIfRequestIsNewer( std::move( second_notifier ) ) );

   m_notifier.requestNotify( 42 );
   ASSERT_TRUE( first_future.is_ready() );
   EXPECT_TRUE( first_future.GetResult().HasValue() );
}

/// Test whether checkAndUpdateCancelNotifierIfRequestIsNewer does not update if the
/// incoming request is invalid
///
/// Test Methods:
/// test_equi_class
TEST_F( CancelNotifier_UT, checkAndUpdateCancelNotifierIfRequestIsNewer_incomingInvalid )
{
   CancelNotifier first_notifier { 42U };
   auto           first_future { getCancellationHandlerFuture( first_notifier ) };
   CancelNotifier second_notifier { 0U };
   auto           second_future { getCancellationHandlerFuture( second_notifier ) };

   EXPECT_TRUE( m_notifier.checkAndUpdateCancelNotifierIfRequestIsNewer( std::move( first_notifier ) ) );

   EXPECT_FALSE( m_notifier.checkAndUpdateCancelNotifierIfRequestIsNewer( std::move( second_notifier ) ) );
}

/// Test whether checkAndUpdateCancelNotifierIfRequestIsNewer updates if the
/// incoming request is newer
///
/// Test Methods:
/// test_equi_class
TEST_F( CancelNotifier_UT, checkAndUpdateCancelNotifierIfRequestIsNewer_incomingNewer )
{
   CancelNotifier first_notifier { 42 };
   auto           first_future = getCancellationHandlerFuture( first_notifier );
   CancelNotifier second_notifier { 43 };
   auto           second_future = getCancellationHandlerFuture( second_notifier );

   EXPECT_TRUE( m_notifier.checkAndUpdateCancelNotifierIfRequestIsNewer( std::move( first_notifier ) ) );

   EXPECT_TRUE( m_notifier.checkAndUpdateCancelNotifierIfRequestIsNewer( std::move( second_notifier ) ) );

   ASSERT_TRUE( first_future.is_ready() );
   EXPECT_TRUE( first_future.GetResult().HasValue() );
   EXPECT_FALSE( second_future.is_ready() );

   m_notifier.requestNotify( 43 );
   ASSERT_TRUE( second_future.is_ready() );
   EXPECT_TRUE( second_future.GetResult().HasValue() );
}

/// Test whether checkAndUpdateCancelNotifierIfRequestIsNewer updates if the
/// incoming request has the same id (this is an invalid scenario)
///
/// Test Methods:
/// test_equi_class
TEST_F( CancelNotifier_UT, checkAndUpdateCancelNotifierIfRequestIsNewer_incomingSame )
{
   CancelNotifier first_notifier { 42 };
   auto           first_future = getCancellationHandlerFuture( first_notifier );
   CancelNotifier second_notifier { 42 };
   auto           second_future = getCancellationHandlerFuture( second_notifier );

   EXPECT_TRUE( m_notifier.checkAndUpdateCancelNotifierIfRequestIsNewer( std::move( first_notifier ) ) );

   EXPECT_TRUE( m_notifier.checkAndUpdateCancelNotifierIfRequestIsNewer( std::move( second_notifier ) ) );

   ASSERT_TRUE( first_future.is_ready() );
   EXPECT_TRUE( first_future.GetResult().HasValue() );
   EXPECT_FALSE( second_future.is_ready() );

   m_notifier.requestNotify( 42 );
   ASSERT_TRUE( second_future.is_ready() );
   EXPECT_TRUE( second_future.GetResult().HasValue() );
}

/// Test whether checkAndUpdateCancelNotifierIfRequestIsNewer updates correctly if the
/// values for request ID are very high
///
/// Test Methods:
/// test_equi_class, test_boundary
TEST_F( CancelNotifier_UT, checkAndUpdateCancelNotifierIfRequestIsNewer_uint32max )
{
   std::uint32_t requestId = UINT32_MAX - 1;

   CancelNotifier notifier { requestId };

   for(uint i = 0; i < 10; ++i )
   {
      std::uint32_t previousRequestId = requestId;
      ++requestId;

      // Zero is an invalid ID, so skip it.
      if( requestId == 0 )
      {
         requestId = 1;
      }

      EXPECT_TRUE( notifier.checkAndUpdateCancelNotifierIfRequestIsNewer( CancelNotifier{ requestId } ) );
      EXPECT_FALSE( notifier.checkAndUpdateCancelNotifierIfRequestIsNewer( CancelNotifier{ previousRequestId } ) );
   }
}
