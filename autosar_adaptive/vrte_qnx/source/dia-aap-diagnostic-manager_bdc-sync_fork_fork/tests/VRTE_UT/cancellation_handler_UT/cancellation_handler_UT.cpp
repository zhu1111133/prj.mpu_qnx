//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <ara/diag/cancellation_handler.h>

#include <ara/diag/internal/PrivateApi.h>

using ::testing::_;
using ::testing::Test;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CancellationHandler_UT
///    :id: CancellationHandler_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * CancellationHandler::CancellationHandler( ara::core::Future<void> f_future, const ara::diag::internal::PrivateApi& )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameters, it just initializes a member, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * bool CancellationHandler::IsCanceled() const
///         * Input: m_future.valid()[bool]
///            * true: CancellationHandler_IsCanceled
///            * false: CancellationHandler_IsCanceled_future_isNotValid
///         * Input: futureStatus[bool]
///            * kReady: CancellationHandler_IsCanceled_futureStatus_is_Ready
///            * kTimeout: CancellationHandler_IsCanceled_futureStatus_is_not_Ready
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * void CancellationHandler::SetNotifier( std::function<void (void)> notifier )
///         * Input: m_future.valid()[bool]
///            * true: CancellationHandler_SetNotifier
///            * false: CancellationHandler_SetNotifier_future_isNotValid
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///@endverbatim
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

/// Check that IsCanceled() returns true when the futureStatus is kReady.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( CancellationHandler_UT, CancellationHandler_IsCanceled_futureStatus_is_Ready )
{
   ara::core::Promise<void>       promise {};
   ara::diag::CancellationHandler cancellation_handler { promise.get_future(), ara::diag::internal::s_privateApi };

   promise.set_value();

   EXPECT_TRUE( cancellation_handler.IsCanceled() );
}

/// Check that IsCanceled() returns false when the futureStatus is not kReady.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( CancellationHandler_UT, CancellationHandler_IsCanceled_futureStatus_is_not_Ready )
{
   ara::core::Promise<void>       promise {};
   ara::diag::CancellationHandler cancellation_handler { promise.get_future(), ara::diag::internal::s_privateApi };

   EXPECT_FALSE( cancellation_handler.IsCanceled() );
}

/// Check that IsCanceled() returns true when the future is not valid.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( CancellationHandler_UT, CancellationHandler_IsCanceled_future_isNotValid )
{
   ara::diag::CancellationHandler cancellation_handler { ara::core::Future<void> {}, ara::diag::internal::s_privateApi };

   EXPECT_TRUE( cancellation_handler.IsCanceled() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CancellationHandler_UT::CancellationHandler_IsCanceled
///    :id: TS_UT_CancellationHandler_UT_CancellationHandler_IsCanceled
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00608, SWS_DM_00614, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that IsCanceled() method of CancellationHandler class can be used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the IsCanceled() method of CancellationHandler.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that IsCanceled() returns whether the processing should be canceled or not.
///
///    Test Steps
///    ----------
///
///    1. Call IsCanceled() when the internal future is not Ready.
///        **Expected Result:**
///        IsCanceled() returns FALSE.
///    2. Call IsCanceled() when the internal future is Ready.
///        **Expected Result:**
///        IsCanceled() returns TRUE.
///
///@endverbatim
TEST_F( CancellationHandler_UT, CancellationHandler_IsCanceled )
{
   ara::core::Promise<void>       promise {};
   ara::diag::CancellationHandler cancellation_handler { promise.get_future(), ara::diag::internal::s_privateApi };
   ara::diag::CancellationHandler cancellationHandler { std::move( cancellation_handler ) };

   EXPECT_FALSE( cancellationHandler.IsCanceled() );

   promise.set_value();

   EXPECT_TRUE( cancellationHandler.IsCanceled() );
}

/// Test of SetNotifier() when m_future is not valid.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( CancellationHandler_UT, CancellationHandler_SetNotifier_future_isNotValid )
{
   ara::diag::CancellationHandler cancellation_handler { ara::core::Future<void> {}, ara::diag::internal::s_privateApi };

   EXPECT_CALL( *this, cancelFunction() ).Times( 0 );

   cancellation_handler.SetNotifier( std::bind( &CancellationHandler_UT::cancelFunction, this ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CancellationHandler_UT::CancellationHandler_SetNotifier
///    :id: TS_UT_CancellationHandler_UT_CancellationHandler_SetNotifier
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00608, SWS_DM_00615, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that SetNotifier() method of CancellationHandler class can be used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the SetNotifier() method of CancellationHandler.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that SetNotifier() can be used to register a notifier function.
///
///    Test Steps
///    ----------
///
///    1. Call SetNotifier() with a valid notifier function.
///        **Expected Result:**
///        Callback action is called when the internal future becomes ready.
///
///@endverbatim
TEST_F( CancellationHandler_UT, CancellationHandler_SetNotifier )
{
   ara::core::Promise<void>       promise {};
   ara::diag::CancellationHandler cancellation_handler { promise.get_future(), ara::diag::internal::s_privateApi };
   ara::diag::CancellationHandler cancellationHandler { std::move( cancellation_handler ) };

   EXPECT_CALL( *this, cancelFunction() ).Times( 1 );
   promise.set_value();

   cancellationHandler.SetNotifier( std::bind( &CancellationHandler_UT::cancelFunction, this ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CancellationHandler_UT::CancellationHandler_DefaultConstructor
///    :id: TS_UT_CancellationHandler_UT_CancellationHandler_DefaultConstructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00608, SWS_DM_00609, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that CancellationHandler class is not default constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_default_constructible with CancellationHandler as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the class is not default constructible.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_default_constructible with CancellationHandler as template type.
///    2. Verify that the function returns false.
///
///@endverbatim
TEST_F( CancellationHandler_UT, CancellationHandler_DefaultConstructor )
{
   EXPECT_FALSE( std::is_default_constructible<ara::diag::CancellationHandler>::value );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CancellationHandler_UT::CancellationHandler_MoveConstructor
///    :id: TS_UT_CancellationHandler_UT_CancellationHandler_MoveConstructor
///    :status: accepted
///    :tags: test_req_based, test_interface
///    :tests: SWS_DM_00608, SWS_DM_00610, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that CancellationHandler is move constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_move_constructible with CancellationHandler as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_move_constructible with CancellationHandler as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST_F( CancellationHandler_UT, CancellationHandler_MoveConstructor )
{
   EXPECT_TRUE( std::is_move_constructible<ara::diag::CancellationHandler>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CancellationHandler_UT::CancellationHandler_CopyConstructor
///    :id: TS_UT_CancellationHandler_UT_CancellationHandler_CopyConstructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00608, SWS_DM_00611, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the CancellationHandler class's copy constructor cannot be used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Attempt to use the copy constructor of CancellationHandler.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the copy constructor is not usable.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_copy_constructible with CancellationHandler as template type.
///    2. Verify that the function returns false.
///
///@endverbatim
TEST_F( CancellationHandler_UT, CancellationHandler_CopyConstructor )
{
   EXPECT_FALSE( std::is_copy_constructible<ara::diag::CancellationHandler>::value );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CancellationHandler_UT::CancellationHandler_MoveAssignment
///    :id: TS_UT_CancellationHandler_UT_CancellationHandler_MoveAssignment
///    :status: accepted
///    :tags: test_req_based, test_interface
///    :tests: SWS_DM_00608, SWS_DM_00612, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that CancellationHandler is move assignable.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_move_assignable with CancellationHandler as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_move_assignable with CancellationHandler as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST_F( CancellationHandler_UT, CancellationHandler_MoveAssignment )
{
   EXPECT_TRUE( std::is_move_assignable<ara::diag::CancellationHandler>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CancellationHandler_UT::CancellationHandler_CopyAssignment
///    :id: TS_UT_CancellationHandler_UT_CancellationHandler_CopyAssignment
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00608, SWS_DM_00613, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the CancellationHandler class's copy assignment operator cannot be used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Attempt to use the copy assignment operator of CancellationHandler.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the copy assignment operator is not usable.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_copy_assignable with CancellationHandler as template type.
///    2. Verify that the function returns false.
///
///@endverbatim
TEST_F( CancellationHandler_UT, CancellationHandler_CopyAssignment )
{
   EXPECT_FALSE( std::is_copy_assignable<ara::diag::CancellationHandler>::value );
}
