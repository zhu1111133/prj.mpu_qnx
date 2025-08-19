//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <ara/diag/cancellation_handler.h>

#include <ara/diag/internal/PrivateApi.h>

using ::testing::_;
using ::testing::Test;

class CancellationHandler_UT
   : public Test
{
public:
   virtual ~CancellationHandler_UT()
   {
   }

   MOCK_METHOD0( cancelFunction, void() );

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

/// Description: Test of IsCanceled when futureStatus is kReady.
/// Expected result: return true.
TEST_F( CancellationHandler_UT, CancellationHandler_IsCanceled_futureStatus_is_Ready )
{
   ara::core::Promise<void>       promise;
   ara::diag::CancellationHandler cancellation_handler { promise.get_future(), ara::diag::internal::s_privateApi };

   promise.set_value();

   ASSERT_TRUE( cancellation_handler.IsCanceled() );
}

/// Description: Test of IsCanceled when futureStatus is not kReady.
/// Expected result: return false.
TEST_F( CancellationHandler_UT, CancellationHandler_IsCanceled_futureStatus_is_not_Ready )
{
   ara::core::Promise<void>       promise;
   ara::diag::CancellationHandler cancellation_handler { promise.get_future(), ara::diag::internal::s_privateApi };

   ASSERT_FALSE( cancellation_handler.IsCanceled() );
}

/// Description: Test of IsCanceled when m_future is not valid.
/// Expected result: return true.
TEST_F( CancellationHandler_UT, CancellationHandler_IsCanceled_future_isnotValid )
{
   ara::diag::CancellationHandler cancellation_handler { ara::core::Future<void> {}, ara::diag::internal::s_privateApi };

   ASSERT_TRUE( cancellation_handler.IsCanceled() );
}

/// Description: Test of SetNotifier when m_future is valid.
/// Expected result: Should increase code coverage.
TEST_F( CancellationHandler_UT, CancellationHandler_SetNotifier_future_isValid )
{
   ara::core::Promise<void>       promise;
   ara::diag::CancellationHandler cancellation_handler { promise.get_future(), ara::diag::internal::s_privateApi };

   EXPECT_CALL( *this, cancelFunction() ).Times( 1 );
   promise.set_value();

   cancellation_handler.SetNotifier( std::bind( &CancellationHandler_UT::cancelFunction, this ) );
}

/// Description: Test of SetNotifier when m_future is not valid.
/// Expected result: Should increase code coverage.
TEST_F( CancellationHandler_UT, CancellationHandler_SetNotifier_future_isnotValid )
{
   ara::diag::CancellationHandler cancellation_handler { ara::core::Future<void> {}, ara::diag::internal::s_privateApi };

   EXPECT_CALL( *this, cancelFunction() ).Times( 0 );

   cancellation_handler.SetNotifier( std::bind( &CancellationHandler_UT::cancelFunction, this ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CancellationHandler_UT::CancellationHandler_constructor
///    :id: TS_UT_CancellationHandler_UT_CancellationHandler_constructor
///    :status: accepted
///    :tests: SWS_DM_00608, SWS_DM_00609, SWS_DM_00610, SWS_DM_00611
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of CancellationHandler class can be created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of CancellationHandler.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that CancellationHandler instance is created and the CancellationHandler instance is initialized(can be used).
///
///    Test Steps
///    ----------
///
///    1. Verify that the created instance is initialized.
///    2. Verify that an instance of its impl class is also created and can be used.
///        **Expected Result:**
///        The created instance can be used.
///@endverbatim
TEST_F( CancellationHandler_UT, CancellationHandler_constructor )
{
   ara::core::Promise<void>       promise;
   ara::diag::CancellationHandler cancellation_handler { promise.get_future(), ara::diag::internal::s_privateApi };

   promise.set_value();

   ara::diag::CancellationHandler cancellationHandler { std::move( cancellation_handler ) };

   ASSERT_TRUE( cancellationHandler.IsCanceled() );

   // following are verified deleted constructor, we can confirm at compiling

   // Test for default constructor
   //   ara::diag::CancellationHandler createWithDefaultConstructor;
   // Result of compiling error
   //   error: use of deleted function 'ara::diag::CancellationHandler::CancellationHandler()'

   // Test for copy constructor
   //   ara::diag::CancellationHandler createWithCopyConstructor { pCancellationHandlerImpl->m_interfaceObj };
   // Result of compliling error
   //   error: use of deleted function 'ara::diag::CancellationHandler::CancellationHandler(ara::diag::CancellationHandler&)'
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CancellationHandler_UT::CancellationHandler_equalOperator
///    :id: TS_UT_CancellationHandler_UT_CancellationHandler_equalOperator
///    :status: accepted
///    :tests: SWS_DM_00612, SWS_DM_00613
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that '=' operator of CancellationHandler class can be used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the '=' operator of CancellationHandler.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that CancellationHandler instance is moved by using '=' operator.
///
///    Test Steps
///    ----------
///
///    1. Verify that CancellationHandler instance is moved by using '=' operator.
///    2. Verify that the moved instance can be used.
///        **Expected Result:**
///        The moved instance can be used.
///@endverbatim
TEST_F( CancellationHandler_UT, CancellationHandler_equalOperator )
{
   ara::core::Promise<void>       promise;
   ara::diag::CancellationHandler cancellation_handler { promise.get_future(), ara::diag::internal::s_privateApi };
   ara::diag::CancellationHandler cancellationHandler { std::move( cancellation_handler ) };

   promise.set_value();

   ara::core::Promise<void>       promise_tmp;
   ara::diag::CancellationHandler cancellationHandler_moved { promise_tmp.get_future(), ara::diag::internal::s_privateApi };

   cancellationHandler_moved = std::move( cancellationHandler );

   ASSERT_TRUE( cancellationHandler_moved.IsCanceled() );

   // following are verified deleted '=' operator, we can confirm at compiling

   // Test for copy '=' operator
   //   ara::diag::CancellationHandler cancellationHandler_copied {};
   //   cancellationHandler_copied = cancellationHandler;
   // Result of compliling error
   //   error: use of deleted function 'ara::diag::CancellationHandler& ara::diag::CancellationHandler::operator=(ara::diag::CancellationHandler&)'
}

///@verbatim embed:rst:leading-slashe
///.. test_spec:: CancellationHandler_UT::CancellationHandler_IsCanceled
///    :id: TS_UT_CancellationHandler_UT_CancellationHandler_IsCanceled
///    :status: accepted
///    :tests: SWS_DM_00614
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that IsCancel method of CancellationHandler class can be used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the IsCancel method of CancellationHandler.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that IsCanceled return whether canceled or not.
///
///    Test Steps
///    ----------
///
///    1. Verify that IsCanceled is called with not canceled (internaly future is not Ready)
///        **Expected Result:**
///        IsCanceled return FALSE.
///    2. Verify that IsCanceled is called with not canceled ( internaly future is Ready )
///        **Expected Result:**
///        IsCanceled return TRUE.
///@endverbatim
TEST_F( CancellationHandler_UT, CancellationHandler_IsCanceled )
{
   ara::core::Promise<void>       promise;
   ara::diag::CancellationHandler cancellation_handler { promise.get_future(), ara::diag::internal::s_privateApi };
   ara::diag::CancellationHandler cancellationHandler { std::move( cancellation_handler ) };

   ASSERT_FALSE( cancellationHandler.IsCanceled() );

   promise.set_value();

   ASSERT_TRUE( cancellationHandler.IsCanceled() );
}

///@verbatim embed:rst:leading-slashe
///.. test_spec:: CancellationHandler_UT::CancellationHandler_SetNotifier
///    :id: TS_UT_CancellationHandler_UT_CancellationHandler_SetNotifier
///    :status: accepted
///    :tests: SWS_DM_00615
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that SetNotifier method of CancellationHandler class can be used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the SetNotifier method of CancellationHandler.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that SetNotifier can be used ( only can call ).
///
///    Test Steps
///    ----------
///
///    1. Verify that SetNotifier is called
///        **Expected Result:**
///       Callback action is called.
///@endverbatim
TEST_F( CancellationHandler_UT, CancellationHandler_SetNotifier )
{
   ara::core::Promise<void>       promise;
   ara::diag::CancellationHandler cancellation_handler { promise.get_future(), ara::diag::internal::s_privateApi };
   ara::diag::CancellationHandler cancellationHandler { std::move( cancellation_handler ) };

   EXPECT_CALL( *this, cancelFunction() ).Times( 1 );
   promise.set_value();

   cancellationHandler.SetNotifier( std::bind( &CancellationHandler_UT::cancelFunction, this ) );
}
