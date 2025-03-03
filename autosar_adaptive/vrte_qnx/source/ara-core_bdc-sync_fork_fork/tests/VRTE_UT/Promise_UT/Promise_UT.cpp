//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <chrono>

#include "ara/core/core_error_domain.h"
#include "ara/core/future_error_domain.h"
#include "ara/core/error_code.h"
#include "ara/core/result.h"
#include "ara/core/optional.h"
#include "ara/core/utility.h"
#include "ara/core/variant.h"

#include "ara/core/internal/result_storage.h"
#include "ara/core/internal/state.h"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/future.h"

#define private public
#include "ara/core/promise.h"
#undef private

using namespace ::testing;

const char* broken_promise_message = "broken promise";
const char* future_already_retrieved_message = "future already retrieved";
const char* promise_already_satisfied_message = "promise already satisfied";
const char* no_state_message = "no state associated with this future";

/// @brief Unit/Component/Binary Tests of Promise class
///
/// @page PromiseUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: APromise
///     :id: TS_UT_TS_CT_TS_BT_PROMISE
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_PROMISE
///     :tests: SWS_CORE_00343, SWS_CORE_00351, SWS_CORE_00345, SWS_CORE_00346, SWS_CORE_00353, SWS_CORE_00354, SWS_CORE_00352, SWS_CORE_00344, SWS_CORE_00340, SWS_CORE_00341,
///             SWS_CORE_00342, SWS_CORE_00350, SWS_CORE_00349, SWS_CORE_00356, SWS_CORE_00355, SWS_CORE_00356, SWS_CORE_06345, SWS_CORE_06343, SWS_CORE_06351, SWS_CORE_06353,
///             SWS_CORE_06354, SWS_CORE_06352, SWS_CORE_06344, SWS_CORE_06340, SWS_CORE_06341, SWS_CORE_06342, SWS_CORE_06350, SWS_CORE_06349, SWS_CORE_06355, SWS_CORE_06356,
///             SWS_CORE_00421, SWS_CORE_00443, SWS_CORE_06355, SWS_CORE_10800, SC_ARA_CORE_CONCURRENCY, SB_CORETYPES, PUB_CORE_PROMISE_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary, test_fault_inj
///
///      **Test Goal:**
///
///          Verify the behaviour of the Promise data-type implementation. All members and methods of the class are tested.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: PromiseUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

class APromise : public Test {
   public:
    ara::core::Promise<int> p1_instance;
    ara::core::Future<int> f1_instance = p1_instance.get_future();

    ara::core::Promise<int> p2_instance;
    ara::core::Future<int> f2_instance;
};

class APromiseVoid : public Test {
   public:
    ara::core::Promise<void, ara::core::ErrorCode> p1_instance;
    ara::core::Future<void, ara::core::ErrorCode> f1_instance = p1_instance.get_future();

    ara::core::Promise<void, ara::core::ErrorCode> p2_instance;
    ara::core::Future<void, ara::core::ErrorCode> f2_instance;
};

namespace core_promise_ut {

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of Promise move assignment operator.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::operator=(Promise&& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, PromiseMoveAssignment)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00343`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================================================
///   1        Create p1 and p2 Promise objects.                 get_future() returns a Future object that
///            p1 Promise uses get_future() in order to          is associated to p1 Promise's shared state.
///            return a Future object.                           This object is assigned to f1 Future.
///   2        Check if f1 Future object has value by            is_read() returns FALSE, because the p1
///            using the is_ready() function.                    Promise did not set a value to its shared
///                                                              state and f1 Future is associated to p1 Promise's 
///                                                              shared state.
///   3        Store "12" value in the shared state of p1        "12" value is stored in the shared state of p1
///            Promise by using set_value().                     Promise and makes the state ready.
///   4        Assign p1 Promise to p2 Promise by                Move the resources from p1 Promise         
///            using std::move().                                to p2 Promise.
///   5        Check if f1 Future has value by                   is_ready() returns TRUE, because the
///            using the is_ready() function.                    p2 Promise set "12" value to its shared state
///                                                              and f1 Future is associated to p2 Promise's
///                                                              shared state after Step 4.
///   6        Check if f1 is associated to a shared state       get() returns "12" value, because p2 Promise set
///            where its value is equal to "12" value            "12" value to its shared state and the state turned
///            using get().                                      to ready after Step 4. p2 promise shared state is
///                                                              associated with f1 Future.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, PromiseMoveAssignment) {
    const int value = 12;
    ara::core::Promise<int> p1;
    ara::core::Promise<int> p2;
    ara::core::Future<int> f1 = p1.get_future();

    EXPECT_FALSE(f1.is_ready());

    p1.set_value(value);
    p2 = std::move(p1);

    // this line is added to fulfill coverage requirements for self assignment
    p2 = std::move(p2);

    EXPECT_TRUE(f1.is_ready());
    EXPECT_EQ(value, f1.get());
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Promise class does not support copy assignment using the std::is_copy_assignable type-trait check.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::operator=(Promise const&) = delete
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, PromiseCopyAssignment)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, :need:`SWS_CORE_00351`
///
/// @endverbatim
/// @}
TEST_F(APromise, PromiseCopyAssignment) {
    EXPECT_FALSE((std::is_copy_assignable<ara::core::Promise<int>>::value));
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of Promise class set_value() API with value copy.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::set_value(T const& value)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, PromiseSetValue_Copy)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00345`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================================================
///   1        Create a thread that includes p1 Promise
///            instance.
///   2        Store "17" value in the shared state of p1        "17" value is stored in the shared state of p1
///            Promise by using set_value().                     Promise and makes the state ready.
///   3        Check if f1 Future is associated to a shared      get() returns "17" value, because p1 Promise set
///            state and if its value is equal to "17" value     "17" value to its shared state and the state is
///            using get().                                      turned to ready.
///   4        Store "17" value in the shared state of p2        "17" value is stored in the shared state of p2
///            Promise by using set_value().                     Promise and makes the state ready.
///   5        p2 Promise uses the get_future() in order to      get_future() returns a Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 Future.
///   6        Check if f2 is associated to a shared state       get() returns "17" value, because p2 Promise set
///            where its value is equal to "17" value            "17" value to its shared state and the state turned
///            using get().                                      to ready. p2 promise shared state is associated to
///                                                              f2 Future.
///   7        Call join the thread                              Thread is not executed before the set_value()
///                                                              function returns.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, PromiseSetValue_Copy) {
    int value = 17;

    std::thread t1([&]() { p1_instance.set_value(value); });

    EXPECT_EQ(17, f1_instance.get());

    p2_instance.set_value(value);
    f2_instance = p2_instance.get_future();
    EXPECT_EQ(17, f2_instance.get());

    t1.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of Promise class set_value() API with value move semantics.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::set_value(T&& value)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, PromiseSetValue_Move)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00346`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================================================
///   1        Create a thread that includes p1 Promise
///            instance.
///   2        Store "17" value in the shared state of p1        Move the resources from "17" value to p1 Promise.
///            Promise by using set_value() and std::move().     "17" value is stored in the shared state of p1
///                                                              Promise and makes the state ready.
///   3        Check if f1 Future is associated to a shared      get() returns "17" value, because p1 Promise set
///            state and if its value is equal to "17" value     "17" value to its shared state and the state was
///            using get().                                      turned to ready (Step 2).
///   4        Create a thread that includes p2 Promise
///            instance.
///   5        Store "17" value in the shared state of p2        Move the resources from "17" value to p2 Promise.
///            Promise by using set_value() and std::move().     "17" value is stored in the shared state of p2
///                                                              Promise and makes the state ready.
///   6        p2 Promise uses the get_future() in order to      get_future() returns a Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 Future.
///   7        Check if f2 is associated to a shared state       get() returns "17" value, because p2 Promise set    
///            where its value is equal to "17" value            "17" value to its shared state and the state was  
///            using get().                                      turned to ready (Step 5).
///                                                              p2 promise shared state is associated to
///                                                              f2 Future (Step 6).
///   8        Call join on the threads                          Thread is not executed before the set_value()
///                                                              functions returns.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, PromiseSetValue_Move) {
    int value = 17;

    std::thread t1([&]() { p1_instance.set_value(std::move(value)); });
    EXPECT_EQ(17, f1_instance.get());

    std::thread t2([&]() { p2_instance.set_value(std::move(value)); });
    f2_instance = p2_instance.get_future();
    EXPECT_EQ(17, f2_instance.get());

    t1.join();
    t2.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of void-specialized Promise class set_value() API with value copy.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::set_value()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, PromiseSetValue)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06345`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================================================
///   1        Store an empty value in the shared state of p1    The empty value is stored in the shared state of p1
///            Promise instance by using set_value().            Promise instance and makes the state ready.
///   2        Check if f1 Future object has value by            is_read() returns TRUE, because the p1     
///            using the is_ready() function.                    Promise shared state is ready (Step 1).  
///                                                              f1 Future is associated to p1 Promise's 
///                                                              shared state.
///   3        Store an empty value in the shared state of p2    The empty value is stored in the shared state of p2
///            Promise instance by using set_value().            Promise and makes the state ready.
///   4        p2 Promise uses the get_future() in order to      get_future() returns a Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 Future.
///   5        Check if f2 Future object has a value by          is_read() returns TRUE, because the p2
///            using the is_ready() function.                    Promise shared state is ready (Step 3).
///                                                              f2 Future is associated to p2 Promise's
///                                                              shared state.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, PromiseSetValue) {
    p1_instance.set_value();
    EXPECT_EQ(true, f1_instance.is_ready());

    p2_instance.set_value();
    f2_instance = p2_instance.get_future();
    EXPECT_EQ(true, f2_instance.is_ready());
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``SetError()`` API with the error value moved into the Promise.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::SetError(E&& error)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, PromiseSetError_Move)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06353` and :need:`SWS_CORE_10800`
///
/// ========= ================================================== ====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ====================================================
///   1        Define the "ec" ara::core::ErrorCode.             "ec" Errorcode includes 13 as the error code and 19    
///                                                              as the description of the error code.
///   2        Create a thread that includes p1 Promise
///            instance.
///   3        Assign "ec" Error Code into the p1 Promise        Move the resources from "ec" to p1 Promise instance.
///            instance by using std::move().
///   4        Store the ErrorCode into the shared state of      The defined ErrorCode is stored in the shared state
///            p1 Promise instance by using SetError().          of p1 Promise instance and makes the state ready.
///   5        Get the value that is associated to               GetResult() returns an ErrorCode, because p1 Promise
///            f1's future shared state by using                 set an ErrorCode value to its shared state and the
///            GetResult().                                      state is turned to ready. (Step 4)
///   6        Check if f1 Future is associated to the shared    Error().Value() is equal to 13 and
///            state of p1 Promise by using .Error().Value()     Error().SupportData() is equal to 19.
///            and Error().SupportData()
///   7        Assign the Error Code into the p2 Promise         Move the resources from "ec" to p2 Promise instance.
///            instance by using std::move().
///   8        Store the ErrorCode into the shared state of p2   The defined ErrorCode is stored in the shared state
///            Promise instance by using SetError().             of p2 Promise instance and makes the state ready.
///   9        p2 Promise uses the get_future() in order to      get_future() returns a Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 Future.
///   10       Get the value that is associated to               GetResult() returns an ErrorCode, because p2 Promise
///            f2's shared state by using GetResult().           set an ErrorCode value to its shared state and the
///                                                              state was turned to ready. (Step 8)
///   11       Check if f2 Future is associated to shared        Error().Value() is equal to 13 and
///            state of p2 Promise by using .Error().Value()     Error().SupportData() is equal to 19.
///            and Error().SupportData()
///   12       Call join on the thread                           Thread is not executed before the SetError() 
///                                                              function returns.
/// ========= ================================================== ====================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, PromiseSetError_Move) {
    auto ec = ara::core::ErrorCode(13, ara::core::GetCoreErrorDomain(), 19);

    std::thread t1([&]() { p1_instance.SetError(std::move(ec)); });
    // for SWS_CORE_10800
    ara::core::Result<int> r1 = f1_instance.GetResult();
    EXPECT_EQ(13, r1.Error().Value());
    EXPECT_EQ(19, r1.Error().SupportData());

    p2_instance.SetError(std::move(ec));
    f2_instance = p2_instance.get_future();
    // for SWS_CORE_10800
    ara::core::Result<int> r2 = f2_instance.GetResult();
    EXPECT_EQ(13, r2.Error().Value());
    EXPECT_EQ(19, r2.Error().SupportData());

    t1.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``SetError()`` API with the error value copied into the Promise.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::SetError(E const& error)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, PromiseSetError_Copy)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00354` and :need:`SWS_CORE_10800`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================
///   1        Define the "ec" ara::core::ErrorCode.             Errorcode includes 13 as the error code and 19 
///                                                              as the description of the error code.
///   2        Create a thread that includes p1 Promise
///            instance.
///   3        Copy the "ec" Error Code into the p1   
///            Promise instance parameter.
///   4        Store the ErrorCode into the shared state of p1   The defined ErrorCode is stored in the shared state                                                         
///            Promise instance by using SetError().             of p1 Promise instance and makes the state ready.
///   5        Get the value that is associated to               GetResult() returns an ErrorCode, because p1 Promise     
///            a f1's shared state by using GetResult().         set an ErrorCode value to its shared state and the    
///                                                              state was turned to ready. (Step 4)
///   6        Check if f1 Future is associated to the shared    Error().Value() is equal to 13 and  
///            state of p1 Promise by using .Error().Value()     Error().SupportData() is equal to 19.                             
///            and Error().SupportData()
///   7        Create a thread that includes p2 Promise
///            instance.
///   8        Copy the "ec" Error Code into the p2
///            Promise instance's parameter.
///   9        Store the ErrorCode into the shared state of p2   The defined ErrorCode is stored in the shared state
///            Promise instance by using SetError().             of p2 Promise instance and makes the state ready.
///   10       p2 Promise uses the get_future() in order to      get_future() returns a Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 Future.
///   11       Get the value that is associated to               GetResult() returns an ErrorCode, because p2 Promise
///            a f2's shared state by using GetResult().         set an ErrorCode value to its shared state and the
///                                                              state was turned to ready. (Step 9)
///   12       Check if f2 Future is associated to the shared    Error().Value() is equal to 13 and
///            state of p2 Promise by using .Error().Value()     Error().SupportData() is equal to 19.
///            and Error().SupportData()
///   13       Call join on the threads                          Thread is not executed before the SetError()
///                                                              functions return.
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, PromiseSetError_Copy) {
    auto ec = ara::core::ErrorCode(13, ara::core::GetCoreErrorDomain(), 19);

    std::thread t1([&]() { p1_instance.SetError(ec); });

    auto r1 = f1_instance.GetResult();
    EXPECT_EQ(13, r1.Error().Value());
    EXPECT_EQ(19, r1.Error().SupportData());

    std::thread t2([&]() { p2_instance.SetError(ec); });

    f2_instance = p2_instance.get_future();
    auto r2 = f2_instance.GetResult();
    EXPECT_EQ(13, r2.Error().Value());
    EXPECT_EQ(19, r2.Error().SupportData());

    t1.join();
    t2.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of move assignement operator for void-specialized Promise class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::operator=(Promise&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, PromiseMoveAssignmentVoid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_06343`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================
///   1        Create p1 and p2 Promise objects.                 get_future() returns a Future object that
///            p1 Promise uses get_future() in order to          is associated to p1 Promise's shared state.
///            return f1 Future object.                          This is assigned to f1 Future.
///   2        Check if f1 Future object has value by            is_read() returns FALSE, because the p1
///            using the is_ready() function.                    Promise did not set a value to its shared
///                                                              state and f1 Future is associated to p1 Promise's
///                                                              shared state.
///   3        Store empty value in the shared state of p1       empty value is stored in the shared state of p1
///            Promise by using set_value().                     Promise and makes the state ready.
///   4        Assign p1 Promise to p2 Promise by                Move the resources from p1 Promise
///            using std::move().                                to p2 Promise.
///   5        Check if f1 Future has value by                   is_ready() returns TRUE, because the
///            using the is_ready() function.                    shared state of p2 Promise was turned to ready
///                                                              (Step 3 & 4) and f1 Future is associated
///                                                              to p2 Promise's shared state (Step 1 & 4).
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, PromiseMoveAssignmentVoid) {
    ara::core::Promise<void> p1;
    ara::core::Promise<void> p2;
    ara::core::Future<void> f1 = p1.get_future();

    EXPECT_FALSE(f1.is_ready());
    p1.set_value();

    p2 = std::move(p1);

    // this line is added to fulfill coverage requirements for self assignment
    p2 = std::move(p2);

    EXPECT_TRUE(f1.is_ready());
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the copy assignment operator for void-specialized Promise class is disabled with a type-trait check.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::operator=(Promise const&)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, PromiseCopyAssignmentVoid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_06351`
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, PromiseCopyAssignmentVoid) {
    EXPECT_FALSE((std::is_copy_assignable<ara::core::Promise<void, ara::core::ErrorCode>>::value));
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of void-specialized Promise class ``SetError()`` API with the error value moved into the Promise.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::SetError(E&& err)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, PromiseSetError_Move)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06353` and :need:`SWS_CORE_10800`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================
///   1        Define the "ec" ara::core::ErrorCode.             Errorcode includes 13 as the error code and 19 
///                                                              as the description of the error code.
///   2        Create a thread that includes p1 Promise
///            instance.
///   3        Assign the Error Code into the p1 Promise         Move the resources from "ec" to p1 Promise instance.
///            instance by using std::move().
///   4        Store the ErrorCode into the shared state of p1   The defined ErrorCode is stored in the shared state                                                         
///            Promise instance by using SetError().             of p1 Promise instance and makes the state ready.
///   5        Get the value that is associated to               GetResult() returns an ErrorCode, because p1 Promise     
///            f1 Future shared state by using                   set an ErrorCode value to its shared state and the    
///            GetResult().                                      state was turned to ready. (Step 4)
///   6        Check if f1 Future is associated to the shared    Error().Value() is equal to 13 and  
///            state of p1 Promise by using .Error().Value()     Error().SupportData() is equal to 19.                             
///            and Error().SupportData()
///   7        Create a thread that includes p2 Promise
///            instance.
///   8        Assign the Error Code into the p2 Promise         Move the resources from "ec" to p2 Promise instance.
///            instance by using std::move().
///   9        Store the ErrorCode into the shared state of p2   The defined ErrorCode is stored in the shared state                                                         
///            Promise instance by using SetError().             of p2 Promise instance and makes the state ready.
///   10       p2 Promise uses the get_future() in order to      get_future() returns a Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 Future.
///   11       Get the value that is associated to               GetResult() returns an ErrorCode, because p2 Promise     
///            f2  Future shared state by using GetResult().     set an ErrorCode value to its shared state and the    
///                                                              state was turned to ready. (Step 9)
///   12       Check if f2 Future is associated to shared        Error().Value() is equal to 13 and
///            state of p2 Promise by using .Error().Value()     Error().SupportData() is equal to 19.
///            and Error().SupportData()
///   13       Call join on the threads                          Thread is not executed before the SetError()
///                                                              functions return.
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, PromiseSetError_Move) {
    auto ec = ara::core::ErrorCode(13, ara::core::GetCoreErrorDomain(), 19);

    std::thread t1([&]() { p1_instance.SetError(std::move(ec)); });
    ara::core::Result<void, ara::core::ErrorCode> r1 = f1_instance.GetResult();
    EXPECT_EQ(13, r1.Error().Value());
    EXPECT_EQ(19, r1.Error().SupportData());

    std::thread t2([&]() { p2_instance.SetError(std::move(ec)); });

    f2_instance = p2_instance.get_future();
    ara::core::Result<void, ara::core::ErrorCode> r2 = f2_instance.GetResult();
    EXPECT_EQ(13, r2.Error().Value());
    EXPECT_EQ(19, r2.Error().SupportData());

    t1.join();
    t2.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of void-specialized Promise class ``SetError()`` API with the error value copied into the promise.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::SetError(E const& err)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, PromiseSetError_Copy)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06354` and :need:`SWS_CORE_10800`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================
///   1        Define the "ec" ara::core::ErrorCode.             Errorcode includes 13 as the error code and 19
///                                                              as the description of the error code.
///   2        Create a thread that includes p1 Promise
///            instance's parameter.
///   3        Store an ErrorCode into the shared state of p1    The defined ErrorCode is stored in the shared state
///            Promise instance by using SetError().             of p1 Promise instance and makes the state ready.
///   4        Get the value that is associated to               GetResult() returns an ErrorCode, because p1 Promise     
///            a shared state by using GetResult().              set an ErrorCode value to its shared state and the    
///                                                              state was turned to ready. (Step 3)
///   5        Check if f1 Future is associated to shared        Error().Value() is equal to 13 and
///            state of p1 Promise by using .Error().Value()     Error().SupportData() is equal to 19.
///            and Error().SupportData()
///   6        Copy the Error Code into the p2 Promise
///            instance's parameter.
///   7        Store an ErrorCode into the shared state of p2    The defined ErrorCode is stored in the shared state
///            Promise instance by using SetError().             of p2 Promise instance and makes the state ready.
///   8        p2 Promise uses the get_future() in order to      get_future() returns a Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 Future.
///   9        Get the value that is associated to               GetResult() returns an ErrorCode, because p2 Promise
///            a shared state by using GetResult().              set an ErrorCode value to its shared state and the
///                                                              state was turned to ready. (Step 7)
///   10       Check if f2 Future is associated to shared        Error().Value() is equal to 13 and
///            state of p2 Promise by using .Error().Value()     Error().SupportData() is equal to 19.
///            and Error().SupportData()
///   11       Call join on the thread                           Thread is not executed before the SetError()
///                                                              function of p1 Promise returns.
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, PromiseSetError_Copy) {
    auto ec = ara::core::ErrorCode(13, ara::core::GetCoreErrorDomain(), 19);

    std::thread t1([&]() { p1_instance.SetError(ec); });

    auto r1 = f1_instance.GetResult();
    EXPECT_EQ(13, r1.Error().Value());
    EXPECT_EQ(19, r1.Error().SupportData());

    p2_instance.SetError(ec);
    f2_instance = p2_instance.get_future();
    auto r2 = f2_instance.GetResult();
    EXPECT_EQ(13, r2.Error().Value());
    EXPECT_EQ(19, r2.Error().SupportData());

    t1.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of Swap method for Promise class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::swap(Promise& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, Swap)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00352`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================
///   1        p2 Promise uses the get_future() in order to      get_future() returns a Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 Future.
///   2        Swap p1 Promise instance with p2 Promise          Exchanges the shared state of p1 Promise
///            instance by using swap()                          with p2 Promise. f2 Future points to the shared
///                                                              state of p1 Promise after swap().
///   3        Create a thread that includes p1 Promise
///            instance.
///   4        Store "1" value in the shared state of p1         "1" value is stored in the shared state of p1
///            Promise by using set_value().                     Promise and makes the state ready.
///   6        Create a thread that includes p2 Promise
///            instance. 
///   7        Store "2" value in the shared state of p2         "2" value is stored in the shared state of p2
///            Promise by using set_value().                     Promise and makes the state ready.
///   8        Check if f1 is associated to a shared state       get() returns "2" value, because p2 Promise set
///            where its value is equal to "2" value             "2" value to its shared state and
///            using get().                                      the state turned to ready.
///                                                              p2 promise shared state is associated to
///                                                              f1 Future.  (Step 1, 2 & 7)
///   9        Check if f2 is associated to a shared state       get() returns "1" value, because p1 Promise set
///            where its value is equal to "1" value             "1" value to its shared state after and
///            using get().                                      the state turned to ready.
///                                                              p1 promise shared state is associated to
///                                                              f2 Future. (Step 1, 2 & 4)
///   10       Call join on the threads                          Thread is not executed before the set_value()
///                                                              functions return.
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, Swap) {
    f2_instance = p2_instance.get_future();
    p1_instance.swap(p2_instance);

    auto t1 = std::thread([&] { p1_instance.set_value(1); });

    auto t2 = std::thread([&] { p2_instance.set_value(2); });

    EXPECT_EQ(2, f1_instance.get());
    EXPECT_EQ(1, f2_instance.get());

    t1.join();
    t2.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of Swap method for void-specialized Promise class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::swap(Promise& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, SwapVoid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06352`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================
///   1        p2 Promise uses the get_future() in order to      get_future() returns a Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 Future.
///   2        Create t1 thread that includes p1 Promise
///            instance.
///   3        Store an empty value in the shared state          The empty value is stored in the shared state of     
///            of p1 Promise by using set_value().               p1 Promise and makes the state ready.
///   4        Call join on the thread.                          Thread is not executed before the set_value()
///                                                              function returns.
///   5        Swap p1 Promise instance with p2 Promise          Exchanges the shared state of p1 Promise
///            instance by using swap() .                        with p2 Promise.
///   6        Check if p1 Promise does not throw an             p1 Promise does not throw an exception, because it
///            exception when set_value() is called.             does not have value after swap (Step 4 & 6)
///   7        Check if p2 Promise throws an exception           p2 Promise throws an exception, because its value
///            when set_values() is called.                      was initialized on t1 thread after swap (Step 4 & 6)
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, SwapVoid) {
    f2_instance = p2_instance.get_future();

    auto t1 = std::thread([&] { p1_instance.set_value(); });

    t1.join();

    p1_instance.swap(p2_instance);
    EXPECT_NO_THROW(p1_instance.set_value());
    EXPECT_THROW(p2_instance.set_value(), std::exception);
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of Promise class get_future() API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::get_future()                 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, PromiseGetFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00344`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================        
///   1        Create a thread that includes p2 Promise
///            instance.
///   2        p2 Promise uses the get_future() in order to      get_future() returns a Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 Future.
///   3        Store "17" value in the shared state of p1        "17" value is stored in the shared state of p1    
///            Promise by using set_value().                     Promise and makes the state ready.
///   4        Call join on the thread                           Thread is not executed before the set_value() 
///                                                              function returns.
///   5        Check if f2 is associated to a shared state       get() returns "17" value, because p2 Promise set
///            where its value is equal to "17" value            "17" value to its shared state and the state is
///            using get().                                      turned to ready. p2 promise shared state is
///                                                              associated to f2 Future. (Step 2 & 3)
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, PromiseGetFuture) {
    std::thread t([&]() {
        f2_instance = p2_instance.get_future();
        p2_instance.set_value(17);
    });

    t.join();

    EXPECT_EQ(17, f2_instance.get());
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///  **Test Case:** Verify the behavior of get_future() API when the future is already retrieved.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::get_future()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, GetFuture_ThrowsFutAlreadyRetrievedException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface based and Fault Injection test for :need:`SWS_CORE_00344`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================        
///   1        promise uses the get_future() in order to         get_future() returns a Future object that
///            return the Future object.                         that is associated to promise shared state.
///   2        promise uses again the get_future() in            It throws an exception,
///            order to return the Future object.                because future object should be retrieved
///                                                              only once. The error code is
///                                                              future_already_retrieved.
///   3        Store the explanation of the exception
///            by calling fe.what()
///   4        Check that the explanation of the exception       Exception returns "future already retrieved"
///            returns the correct value.                        explanation.
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, GetFuture_ThrowsFutAlreadyRetrievedException) {
    std::string fut_exception_msg = "some random message";
    ara::core::Promise<int> promise;

    try {
        promise.get_future();
        promise.get_future();
    } catch (const ara::core::FutureException& fe) {
        fut_exception_msg = fe.what();
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(future_already_retrieved_message, fut_exception_msg);
}


/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///  **Test Case:** Verify the behavior of get_future() API for the void template specialization when the future is already retrieved.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::get_future()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, GetFuture_ThrowsFutAlreadyRetrievedExceptionVoid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface based and Fault Injection test for :need:`SWS_CORE_06344`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================        
///   1        promise uses the get_future() in order to         get_future() returns a Future object that
///            return the Future object.                         that is associated to promise shared state.
///   2        promise uses again the get_future() in            It throws an exception, 
///            order to return the Future object.                because future object should be retrieved
///                                                              only once. The error code is
///                                                              future_already_retrieved.
///   3        Store the explanation of the exception
///            by calling fe.what()
///   4        Check that the explanation of the exception       Exception returns "future already retrieved"
///            returns the correct value.                        explanation.
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, GetFuture_ThrowsFutAlreadyRetrievedExceptionVoid) {
    std::string fut_exception_msg = "some random message";
    ara::core::Promise<void> promise;

    try {
        promise.get_future();
        promise.get_future();
    } catch (const ara::core::FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(future_already_retrieved_message, fut_exception_msg);
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of get_future() API when there is no shared state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::get_future()                
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, GetFuture_ThrowsNoStateException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface based and Fault Injection test for :need:`SWS_CORE_00344`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================
///   1        Define a Promise without shared state by
///            initializing Promise with nullptr.
///   2        promise uses the get_future() in                  It throws an exception, because the Promise does not
///            order to return the Future object.                contain the shared state. The error code is no_state.
///   3        Check that the explanation of exception           Returns "no state associated with this future"
///            (using what()) returns the correct string.        explanation.
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, GetFuture_ThrowsNoStateException) {
    ara::core::Promise<int> promise;

    // promise will have no shared state
    promise.extra_state_ = nullptr;

    EXPECT_THROW(
        {
            try {
                promise.get_future();
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of void-specialized Promise class get_future() API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::get_future()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, PromiseGetFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06344`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================        
///   1        Create a thread that includes p2 Promise
///            instance.
///   2        In the thread, p2 Promise uses the                get_future() returns a Future object that
///            get_future() in order to return the               that is associated to p2 Promise's shared state.
///            f2 Future object.                                 This is assigned to f2 instance Future.
///   3        In the thread, store empty value in the           empty value is stored in the shared state of p2
///            shared state of p2 Promise by                     Promise and makes the state ready.
///            using set_value().
///   4        Call join on the thread                           Thread is not executed before the set_value()
///                                                              function returns.
///   5        Check if f2 Future has value by                   is_ready() returns TRUE, because the
///            using the is_ready() function.                    shared state of p2 Promise was set to empty
///                                                              value and f2 Future is associated
///                                                              to p2 Promise's shared state. (Step 3)
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, PromiseGetFuture) {
    std::thread t([&]() {
        f2_instance = p2_instance.get_future();
        p2_instance.set_value();
    });

    t.join();

    EXPECT_EQ(true, f2_instance.is_ready());
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of Promise class default constructor.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::Promise()        
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, DefaultCtor)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00341`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================
///   1        p2 Promise uses the get_future() in order to      get_future() returns a Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 instance Future.
///   2        Create a thread that includes p2 Promise
///            instance.
///   3        In the thread, store "1" value in the shared      "1" value is stored in the shared state of p2
///            state of p2 Promise by using set_value().         Promise and makes the state ready.
///   4        If the shared state is not ready blocks the
///            the thread by using wait()
///   5        Check if f2 Future is associated to a             get() returns "1" value, because p2 Promise set
///            shared state where its value is equal             "1" value to its shared state and
///            to "1" value using get().                         the state turned to ready.
///                                                              p2 promise shared state is associated to
///                                                              f2 Future.  (Step 1 & 3)
///   6        Call join on the thread                           Thread is executed after the set_value()
///                                                              and wait() function return.
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, DefaultCtor) {
    f2_instance = p2_instance.get_future();

    auto t1 = std::thread([&] { p2_instance.set_value(1); });

    f2_instance.wait();
    EXPECT_EQ(1, f2_instance.get());

    t1.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of Promise class move constructor.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::Promise(Promise&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, MoveCtor)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00342`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================
///   1        p2 Promise uses the get_future() in order to      get_future() returns a Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 instance Future.
///   2        Check if f2 Future has value by                   is_ready() returns FALSE, because the
///            using the is_ready() function.                    p2 Promise did not assign value to its
///                                                              shared state. Consequently, its state is not ready
///   3        Create thread for assign value to p1 and
///            p2 Promises.
///   4        Store an "1" value in the shared state of p1      "1" value is stored in the shared state of p1
///            Promise by using set_value().                     Promise and makes the state ready.
///   5        Assign p1 Promise to p2 Promise                   Move resources from p1 to p2 Promise instance.
///   6        f2 Future waits until its shared                  Shared state of f2 Future is defined in thread call.
///            state is ready by using wait()
///   7        Check if f2 Future has value by                   is_ready() returns TRUE, because the                           
///            using the is_ready() function.                    shared state of p2 Promise was set to "1"     
///                                                              value and f2 Future is associated  
///                                                              to p2 Promise's shared state.(Step 1, 4 & 5)
///   8        Call join on the thread                           Thread is executed after assigning value to p2  
///                                                              instance.
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, MoveCtor) {
    f2_instance = p2_instance.get_future();
    EXPECT_EQ(false, f2_instance.is_ready());

    auto t1 = std::thread([&] {
        p1_instance.set_value(1);
        p2_instance = {std::move(p1_instance)};
    });

    f2_instance.wait();
    EXPECT_EQ(true, f2_instance.is_ready());

    t1.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Promise class copy constructor is deleted with a type-trait check.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::Promise(Promise const&)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, CopyCtor)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00350`
///
/// @endverbatim
/// @}
TEST_F(APromise, CopyCtor) {
    EXPECT_EQ(false, std::is_copy_constructible<ara::core::Promise<int>>::value);
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of Promise class destructor when the shared state is ready.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::~Promise()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, destructor_WithSharedStateIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00349`
///
/// ========= ================================================== ======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ======================================================
///   1        Define a Promise inside a block that calls        get_future() returns a Future object that
///            the get_future() in order to                      that is associated to Promise's shared state.
///            return a Future object.                           This is assigned to a Future instance.
///   2        Store "17" value in the shared state of p1        "17" value is stored in the shared state of    
///            Promise by using set_value().                     Promise and makes the state ready.
///   3        Outside the block, check if Future is             get() returns "17" value, because Promise set
///            associated to a shared state where its            "17" value to its shared state and
///            value is equal to "17" value using get().         the state turned to ready. (Step 2)
///                                                              Promise shared state is associated to the
///                                                              Future instance (Step 1) and it is maintained,
///                                                              because Promise is destroyed after the state
///                                                              is turned to ready.
/// ========= ================================================== ======================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, destructor_WithSharedStateIsReady) {
    ara::core::Future<int> future;
    {
        ara::core::Promise<int> promise;
        future = promise.get_future();

        promise.set_value(17);

        // If the promise object is destroyed when the shared state is ready,
        // the promise object releases the shared state.
    }

    // If we provide a value to ara::core::Promise and make the shared state ready before destroying it,
    // the associated ara::core::Future will be able to retrive the value.
    EXPECT_EQ(17, future.get());
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of Promise class destructor when the shared state is not ready.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::~Promise()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, destructor_WithSharedStateIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Fault injection based test, for :need:`SWS_CORE_00349`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================================================
///   1        Define a Promise inside a block that uses         get_future() returns a Future object that
///            the get_future() in order to                      that is associated to Promise's shared state.
///            return a Future object.                           This is assigned to a Future instance.
///   2        Outside the block, check if Future throws         GetResult().Error() returns broken_promise,
///            an error, by using GetResult().Error().           because Promise does set value to its shared state
///                                                              before it was destroyed and the Future instance
///                                                              points to its shared state.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, destructor_WithSharedStateIsNotReady) {
    ara::core::Future<int> future;
    {
        ara::core::Promise<int> promise;
        future = promise.get_future();

        // If the promise object is destroyed when the shared state is not ready,
        // the promise object will abandon the shared state.
    }

    // If the shared state is not ready, promise will store an exception object of type ara::core::FutureException
    // with an error condition ara::core::future_errc::broken_promise, makes the shared state ready and releases it
    EXPECT_EQ(ara::core::future_errc::broken_promise, future.GetResult().Error());
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///  **Test Case:** Verify behavior of void-specialized Promise class default constructor.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::Promise() 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, DefaultCtorVoid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_06341`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================================================
///   1        p2 Promise uses the get_future() in order to      get_future() returns f2 Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 instance Future.
///   2        Check if f2 Future has value by                   is_ready() returns FALSE, because the
///            using the is_ready() function.                    shared state of p2 Promise does not have value.
///                                                              Consequently, its state is not ready.
///   3        Create a thread and store an empty value          empty value is stored in the shared state of p2
///            in the shared state of p1                         Promise and makes the state ready.
///            Promise by using set_value().
///   4        If the shared state is not ready blocks the
///            the thread by using wait()
///   5        Check if f2 Future has value by                   is_ready() returns TRUE, because the
///            using is_ready() function.                        shared state of p2 Promise was set to empty
///                                                              value (Step 3) and f2 Future is associated
///                                                              to p2 Promise's shared state. (Step 1)
///   6        Call join on the thread                           Threads is executed after the set_value() 
///                                                              and wait() functions return.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, DefaultCtorVoid) {
    f2_instance = p2_instance.get_future();
    EXPECT_EQ(false, f2_instance.is_ready());

    auto t1 = std::thread([&] { p2_instance.set_value(); });

    f2_instance.wait();
    EXPECT_EQ(true, f2_instance.is_ready());

    t1.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of void-specialized Promise class move constructor.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::Promise(Promise&& other) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, MoveCtorVoid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_06342`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================================================
///   1        p2 Promise uses the get_future() in order to      get_future() returns f2 Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 instance Future.
///   2        Check if f2 Future has value by                   is_ready() returns FALSE, because the                           
///            using the is_ready() function.                    shared state of p2 Promise does not have value.
///   3        Create a thread and store empty value             empty value is stored in the shared state of p2    
///            in the shared state of p1                         Promise and makes the state ready.                                                             
///            Promise by using set_value().
///   4        Assign p1 Promise to p2 Promise                   Move resources of p1 Promise
///            with std::move()                                  to p2 Promise.
///   5        If the shared state is not ready block the   
///            the thread by using wait()
///   6        Check if f2 Future has value by                   is_ready() returns TRUE, because the                           
///            using the is_ready() function.                    shared state of p2 Promise was set to empty     
///                                                              value and f2 Future is associated  
///                                                              to p1 Promise's shared state. (Step 1, 3 & 4)
///   7        Call join on the thread                           Threads is executed after the set_value() 
///                                                              and wait() functions return.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, MoveCtorVoid) {
    f2_instance = p2_instance.get_future();
    EXPECT_EQ(false, f2_instance.is_ready());

    auto t1 = std::thread([&] {
        p1_instance.set_value();
        p2_instance = {std::move(p1_instance)};
    });

    f2_instance.wait();
    EXPECT_EQ(true, f2_instance.is_ready());

    t1.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the copy constructor of void-specialized Promise class is deleted with a type-trait check.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::Promise(Promise const&)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, CopyCtorVoid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_06350`
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, CopyCtorVoid) {
    EXPECT_EQ(false, (std::is_copy_constructible<ara::core::Promise<void, ara::core::ErrorCode>>::value));
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of void-specialized Promise class destructor when the shared state is ready.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::~Promise() 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, destructor_WithSharedStateIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_06349`
///
/// ========= ================================================== =====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =====================================================
///   1        Define a Promise inside a block
///   2        Promise uses the get_future() in order to         get_future() returns Future object that
///            return the Future object in the block.            that is associated to Promise's shared state.
///                                                              This is assigned to instance Future.
///   3        Store empty value in the shared state of          empty value is stored in the shared state of p2
///            Promise by using set_value() in the block.        Promise and makes the state ready.
///   4        Outside the block, check if Future points         GetResult().HasValue() returns TRUE, because Promise
///            to a shared state that has value by using         has an empty value to its shared state and the
///            GetResult().HasValue().                           state was turned to ready.
///                                                              Promise's shared state is associated to
///                                                              Future and it is maintained, because Promise is  
///                                                              destroyed after the state was turned to ready. 
///                                                              (Step 2 & 3)
/// ========= ================================================== =====================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, destructor_WithSharedStateIsReady) {
    ara::core::Future<void> future;
    {
        ara::core::Promise<void> promise;
        future = promise.get_future();
        promise.set_value();

        // If the promise object is destroyed when the shared state is ready,
        // the promise object releases the shared state.
    }

    // If we provide a value to ara::core::Promise and make the shared state ready before destroying it,
    // the associated ara::core::Future will be able to retrive the value.
    EXPECT_TRUE(future.GetResult().HasValue());
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of void-specialized Promise class destructor when the shared state is not ready.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::~Promise()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, destructor_WithSharedStateIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Fault injection based test, for :need:`SWS_CORE_06349`
///
/// ========= ================================================== =====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =====================================================
///   1        Define a Promise inside a scoped code block
///   2        Promise uses the get_future() in order to         get_future() returns Future object that
///            return the Future object inside the block.        that is associated to Promise's shared state.
///                                                              This is assigned to the Future instance.
///   3        Outside the block, check if Future                GetResult().Error() returns broken_promise,      
///            throws an error, by using GetResult().Error().    because Promise set value to its shared state                                               
///                                                              before it was destroyed and the Future points to
///                                                              to the shared state.
/// ========= ================================================== =====================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, destructor_WithSharedStateIsNotReady) {
    ara::core::Future<void> future;
    {
        ara::core::Promise<void> promise;
        future = promise.get_future();

        // If the promise object is destroyed when the shared state is not ready,
        // the promise object abandons the shared state.
    }

    // if the shared state is not ready, stores an exception object of type ara::core::FutureException
    // with an error condition ara::core::future_errc::broken_promise, makes the shared state ready and releases it
    EXPECT_EQ(ara::core::future_errc::broken_promise, future.GetResult().Error());
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of Promise class when set_exception() API is invoked on a Promise instance and the Future is retrieved via get().
///
/// *Class under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::set_exception(std::exception_ptr p)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, setException_throws_logicError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================== =======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =======================================================
///   1        Store an exception in the shared state            "logic_error" exception is stored in the shared     
///            of p2_instance Promise by using                   state of p2_instance Promise and the state                                                              
///            set_exception().                                  is turned to ready.
///   2        p2_instance Promise uses the get_future()         get_future() returns a Future object that
///            in order to return the f2_instance                that is associated to p2_instance Promise's 
///            Future object.                                    shared state. This is assigned to  f2_instance Future.
///   3        Check if f2_instance Future is associated         get() throws an exception, because p2_instance     
///            to a shared state that has value by               Promise set an exception to its shared state 
///            using get().                                      (Step 1). p2_instance Promise's shared state is 
///                                                              associated to the f2_instance Future. (Step 2)                                                                                 
/// ========= ================================================== =======================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, setException_throws_logicError) {
    p2_instance.set_exception(std::make_exception_ptr(std::logic_error("logic_error")));
    f2_instance = p2_instance.get_future();
    EXPECT_THROW(f2_instance.get(), std::exception);
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of Promise class when SetError() API is invoked on a Promise instance and the Future is retrieved via get().
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::SetError(E&& error)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, setError_throws_logicError) 
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00353`
///
/// ========= ================================================== =====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =====================================================
///   1        Define "ec" ErrorCode.                            "ec" ErrorCode has value equal to 13, textual
///                                                              representation returned by GetCoreErrorDomain()
///                                                              and vendor-specific error data equal to 19.
///   2        Assign the ErrorCode into the shared state of     Resources of "ec" ErrorCode are moved to the                                                           
///            p2_instance Promise instance by using             shared state of p2_instance Promise and the  
///            SetError().                                       state is turned to ready.
///   3        p2_instance Promise uses the get_future()         get_future() returns a Future object that
///            in order to return the f2_instance                is associated to p2_instance Promise's shared
///            Future object.                                    state. This is assigned to f2_instance Future.
///   4        Check if f2_instance Future is associated         get() throws an exception, because p2_instance     
///            to a shared state that has value by               Promise set an error code to its shared state 
///            using get().                                      (Step 1). p2_instance Promise's shared state is 
///                                                              associated to the f2_instance Future. (Step 2)
/// ========= ================================================== =====================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, setError_throws_logicError) {
    auto ec = ara::core::ErrorCode(13, ara::core::GetCoreErrorDomain(), 19);
    p2_instance.SetError(std::move(ec));
    f2_instance = p2_instance.get_future();
    EXPECT_THROW(f2_instance.get(), std::exception);
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of void-specialized Promise class, when set_exception() API is invoked on a Promise and its Future is retrieved via get().
///
/// *Class under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::set_exception(std::exception_ptr p)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, setException_throws_logicError)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface based test.
///
/// ========= ================================================== =====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =====================================================
///   1        Store an exception in the shared state            "logic_error" exception is stored in the shared     
///            of p2_instance Promise by using                   state of p2_instance Promise and the state                                                              
///            set_exception().                                  is turned to ready.
///   2        p2_instance Promise uses the get_future()         get_future() returns a Future object that
///            in order to return the f2_instance                that is associated to p2_instance Promise's 
///            Future object.                                    shared state. This is assigned to 
///                                                              f2_instance Future.
///   3        Check if f2_instance Future is associated         get() throws an exception, because p2_instance     
///            to a shared state that has value by               Promise set an exception to its shared state 
///            using get().                                      (Step 1). p2_instance Promise's shared state is 
///                                                              associated to the f2_instance Future. (Step 2)                                                                                 
/// ========= ================================================== =====================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, setException_throws_logicError) {
    p2_instance.set_exception(std::make_exception_ptr(std::logic_error("logic_error")));
    f2_instance = p2_instance.get_future();
    EXPECT_THROW(f2_instance.get(), std::exception);
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify behavior of void-specialized Promise class, when SetError() API is invoked on a Promise and its Future is retrieved via get().
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::SetError(E&& error)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, setError_throws_logicError)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06353`
///
/// ========= ================================================== =====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =====================================================
///   1        Define "ec" ErrorCode.                            "ec" ErrorCode has value equal to 13, textual     
///                                                              representation returned by GetCoreErrorDomain                                                              
///                                                              and vendor-specific error data equal to 19.
///   2        Assign the ErrorCode into the shared state of     Resources of "ec" ErrorCode are moved to the                                                           
///            p2_instance Promise instance by using             shared state of p2_instance Promise and the  
///            SetError().                                       state is turned to ready.
///   3        p2_instance Promise uses the get_future()         get_future() returns a Future object that
///            in order to return the f2_instance                is associated to p2_instance Promise's shared
///            Future object.                                    state. This is assigned to f2_instance Future.
///   4        Check if f2_instance Future is associated         get() throws an exception, because p2_instance     
///            to a shared state that has value by               Promise set an error code to its shared state 
///            using get().                                      (Step 1). p2_instance Promise's shared state is 
///                                                              associated to the f2_instance Future. (Step 2)
/// ========= ================================================== =====================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, setError_throws_logicError) {
    auto ec = ara::core::ErrorCode(13, ara::core::GetCoreErrorDomain(), 19);
    p2_instance.SetError(std::move(ec));
    f2_instance = p2_instance.get_future();
    EXPECT_THROW(f2_instance.get(), std::exception);
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a Result data-type object can be copied into the shared state of a Promise using SetResult() API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::SetResult(const Result<T, E> &result)       
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, SetResult_CopyResult)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00355`
///
/// ========= ================================================== =====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =====================================================
///   1        Define two Result variables:int value and error   Both int and error code have the same value
///            code                                              that is "42".
///   2        p2 Promise uses the get_future() in order to      get_future() returns f2 Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 instance Future.
///   3        Create thread t1 for executing SetResult()
///   4        Store Result (with int value) in the shared       "42" value is stored in the shared state of p1
///            state of p1 Promise by using                      Promise and makes the state ready.
///            SetResult().
///   5        Create thread t2 for executing SetResult()
///   6        Store Result (with error code) in the shared      "42" error code is stored in the shared state of p2
///            state of p2 Promise by using                      Promise and makes the state ready.
///            SetResult().
///   7        Get Result that is associated to                  GetResult() returns a Result with "42" value,
///            the shared state of f1 Future                     because p1 Promise set a value to its shared state
///            by using GetResult().                             and the state is turned to ready. (Step 3)
///   8        Get Result that is associated to                  GetResult() returns a Result with "42" ErrorCode,
///            shared state of f2 Future                         because p2 Promise set an ErrorCode value to
///            by using GetResult().                             its shared state and the state is
///                                                              turned to ready. (Step 2 & 5)
///   9        Call join on the threads                          Blocks until SetResult() function calls return.
/// ========= ================================================== =====================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, SetResult_CopyResult) {
    ara::core::Result<int> const r1{42};
    ara::core::Result<int> const r2{ara::core::ErrorCode(0, ara::core::GetFutureErrorDomain(), 42)};
    f2_instance = p2_instance.get_future();

    std::thread t1([&]() { p1_instance.SetResult(r1); });
    std::thread t2([&]() { p2_instance.SetResult(r2); });

    EXPECT_EQ(r1, f1_instance.GetResult());
    EXPECT_EQ(r2, f2_instance.GetResult());

    t1.join();
    t2.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a Result data-type object can be moved into the shared state of a Promise using SetResult() API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::SetResult(Result<T, E> &&result) 
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, SetResult_MoveResult)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00356`
///
/// ========= ================================================== =====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =====================================================           
///   1        p2 Promise uses the get_future() in order to      get_future() returns f2 Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 instance Future.
///   2        Create thread t1 for executing SetResult()
///   3        Create Result obj with "42" value by using        "42" value is stored in the shared state of p1    
///            FromValue(). Store Result in the shared           Promise and makes the state ready.                                                                                                                                                                                                        
///            state of p1 Promise by using SetResult().
///   4        Create thread t2 for executing SetResult()
///   5        Create Result obj with "42" error code            "42" error code is stored in the shared state of p2     
///            by using FromError(). Store Result                Promise and makes the state ready.                                                                                                                                                                                                   
///            in the shared state of p2 Promise  
///            by using SetResult().
///   6        Get value that is associated to                   Value() returns "42" value, because p1 Promise     
///            the shared state of p1 Promise                    set a value to its shared state and the    
///            by using GetResult().Value().                     state is turned to ready. (Step 3)
///   7        Get ErrorCode value that is associated to         Error() returns an ErrorCode, because p2 Promise     
///            the shared state of p2 Promise                    set an ErrorCode value to its shared state and the    
///            by using GetResult().Error().                     state is turned to ready. (Step 1 & 5)
///   8        Call join on the threads                          Blocks until SetResult() function calls return. 
/// ========= ================================================== =====================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, SetResult_MoveResult) {
    auto ec = ara::core::ErrorCode(0, ara::core::GetFutureErrorDomain(), 42);
    f2_instance = p2_instance.get_future();

    std::thread t1([&]() { p1_instance.SetResult(ara::core::Result<int>::FromValue(42)); });
    std::thread t2([&]() { p2_instance.SetResult(ara::core::Result<int>::FromError(ec)); });

    EXPECT_EQ(42, f1_instance.GetResult().Value());
    EXPECT_EQ(ec, f2_instance.GetResult().Error());

    t1.join();
    t2.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a void Result data-type object can be copied into the shared state of a void Promise using SetResult() API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::SetResult(const Result<void, E> &result)         
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, SetResult_CopyResult)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06355`
///
/// ========= ================================================== =====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =====================================================           
///   1        Define 2 Result variables: empty and error code.  Result with error code has value = 42.
///   2        p2 Promise uses the get_future() in order to      get_future() returns f2 Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 instance Future.
///   3        Create thread t1 for executing SetResult()
///   4        Store Result (with empty value) in the shared     empty value is stored in the shared state of p1    
///            state of p1 Promise by using                      Promise and makes the state ready.                                                                                                                                                                                                        
///            SetResult().
///   5        Create thread t2 for executing SetResult()
///   6        Store Result (with error code) in the shared      "42" error code is stored in the shared state of    
///            state of p2 Promise by using                      p2 Promise and makes the state ready.                                                                                                                                                                                                        
///            SetResult().
///   7        Check if f1 Future has value                      HasValue() returns TRUE, because p1 Promise
///            that is associated to a shared state              set a value to its shared state and the
///            by using HasValue().                              state is turned to ready. f1 future points
///                                                              to this state. (Step 4)
///   8        Get ErrorCode value that is associated to         Error().Value() returns an ErrorCode, because p2
///            the shared state of p2                            Promise set an ErrorCode value to its shared state
///            by using GetResult().Error().Value().             and the state is turned to ready. (Step 1, 2 & 6)
///   9        Call join on the threads                          Blocks until SetResult() function calls return.
/// ========= ================================================== =====================================================
///
/// @endverbatim
/// @}

TEST_F(APromiseVoid, SetResult_CopyResult) {
    ara::core::Result<void> const r1;
    ara::core::Result<void> const r2{ara::core::ErrorCode(0, ara::core::GetFutureErrorDomain(), 42)};
    f2_instance = p2_instance.get_future();

    std::thread t1([&]() { p1_instance.SetResult(r1); });
    std::thread t2([&]() { p2_instance.SetResult(r2); });

    EXPECT_TRUE(f1_instance.GetResult().HasValue());
    EXPECT_EQ(r2.Error().Value(), f2_instance.GetResult().Error().Value());

    t1.join();
    t2.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a void Result data-type object can be moved into the shared state of a void Promise using SetResult() API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::SetResult(Result<void, E> &&result)          
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, SetResult_MoveResult)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06356`
///
/// ========= ================================================== =======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =======================================================
///   1        p2 Promise uses the get_future() in order to      get_future() returns f2 Future object that
///            return the f2 Future object.                      that is associated to p2 Promise's shared state.
///                                                              This is assigned to f2 instance Future.
///   2        Create thread t1 for executing SetResult()
///   3        Create Result obj with empty value by using       empty value is stored in the shared state of p1
///            FromValue(). Store Result in the shared           Promise and makes the state ready.
///            state of p1 Promise by using 
///            SetResult().
///   4        Create thread t2 for executing SetResult()
///   5        Create Result obj with "42" error code            "42" error code is stored in the shared state of
///            by using FromError(). Store Result                p2 Promise and makes the state ready.
///            in the shared state of p2 Promise  
///            by using SetResult().
///   6        Check if f1 Future has value                      HasValue() returns TRUE, because p1 Promise     
///            that is associated to a shared state              set a value to its shared state and the    
///            by using HasValue().                              state is turned to ready. f1 future points 
///                                                              to this state.
///   7        Get ErrorCode value that is associated to         GetResult() returns an ErrorCode, because p2 Promise     
///            the shared state of p2 by using GetResult().      set an ErrorCode value to its shared state and the    
///                                                              state turned to ready. (Step 1 & 5)
///   8        Call join on the threads                          Blocks until SetResult() function calls return
/// ========= ================================================== =======================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, SetResult_MoveResult) {
    auto ec = ara::core::ErrorCode(0, ara::core::GetFutureErrorDomain(), 42);
    f2_instance = p2_instance.get_future();

    std::thread t1([&]() { p1_instance.SetResult(ara::core::Result<void>::FromValue()); });
    std::thread t2([&]() { p2_instance.SetResult(ara::core::Result<void>::FromError(ec)); });

    EXPECT_TRUE(f1_instance.GetResult().HasValue());
    EXPECT_EQ(ec, f2_instance.GetResult().Error());

    t1.join();
    t2.join();
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_future() throws a no valid state exception, when a Promise instance does not have a valid shared state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::get_future()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, SetResult_ThrowsNoStateException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Fault Injection test, for :need:`SWS_CORE_00421`, :need:`SWS_CORE_00443` and :need:`SWS_CORE_00344`
///
/// ========= ================================================== =====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =====================================================        
///   1        Define promise1 Promise without shared state       
///            by initializing ``extra_state_`` of Promise
///            with nullptr.
///   2        promise1 uses the get_future() in                 It throws an exception, 
///            order to return the Future object.                because the promise1 Promise does not contain the 
///                                                              shared state. The error code is no_state.
///   3        Check that the explanation of the                 Returns "no state associated with this future"
///            exception (found by what()) returns               explanation
///            the correct value.
///   4        Repeat Step 1,2 & 3 for promise2                  promise2 Promise throws the same exception 
///            Promise.                                          with promise1 Promise.
/// ========= ================================================== =====================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, SetResult_ThrowsNoStateException) {
    ara::core::Promise<int> promise1;
    ara::core::Promise<int> promise2;

    // promise will have no shared state
    promise1.extra_state_ = nullptr;

    EXPECT_THROW(
        {
            try {
                promise1.get_future();
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);

    // promise will have no shared state
    promise2.extra_state_ = nullptr;

    EXPECT_THROW(
        {
            try {
                promise2.get_future();
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_future() throws a no valid state exception, when a void Promise instance does not have a valid shared state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::get_future();            
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, SetResult_ThrowsNoStateException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Fault Injection test, for :need:`SWS_CORE_00421`, :need:`SWS_CORE_00443` and :need:`SWS_CORE_06344`
///
/// ========= ================================================== =====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =====================================================
///   1        Define promise1 Promise without shared state       
///            by initializing ``extra_state_`` of Promise
///            with nullptr.
///   2        promise1 uses the get_future() in                 It throws an exception, 
///            order to return the Future object.                because the promise1 Promise does not contain the 
///                                                              shared state. The error code is no_state.
///   3        Check that the explanation of the                 Returns "no state associated with this future"
///            exception (found by what()) returns               explanation
///            the correct value.
///   4        Repeat Step 1,2 & 3 for promise2                  promise2 Promise throws the same exception 
///            Promise.                                          with promise1 Promise.
/// ========= ================================================== =====================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, SetResult_ThrowsNoStateException) {
    ara::core::Promise<void> promise1;
    ara::core::Promise<void> promise2;

    // promise will have no shared state
    promise1.extra_state_ = nullptr;

    EXPECT_THROW(
        {
            try {
                promise1.get_future();
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);

    // promise will have no shared state
    promise2.extra_state_ = nullptr;

    EXPECT_THROW(
        {
            try {
                promise2.get_future();
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_future() throws a promise already satisfied exception, when a Promise has already been set via SetResult() API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise::SetResult(const Result<T, E> &result);
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromise, SetResult_ThrowsPromiseAlreadySatisfiedException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface and Fault injection test for :need:`SWS_CORE_00421`, :need:`SWS_CORE_00443` and :need:`SWS_CORE_00355`
///
/// ========= ================================================== =======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =======================================================
///   1        Store "42" value in the shared state              "42" value is stored in the shared state of promise1    
///            of promise1 Promise by using SetResult().         Promise and makes the state ready.
///   2        Store "42" value in the shared state              SetResult() returns an exception.   
///            of promise1 Promise by using SetResult().
///   3        Check if promise1 Promise throws an               Verifies that the second call of SetResult() throws
///            exception when SetResult() is called.             promise_already_satisfied exception, because 
///                                                              user tries to store value for the second time 
///                                                              on the shared state of promise1 Promise.
///   4        Create Result obj with 12 value by using          "12" value is stored in the shared state of promise2
///            FromValue(). Store Result in the shared           Promise and makes the state ready.
///            state of promise2 Promise by using
///            SetResult().
///   5        Create Result obj with 23 value by using          SetResult() returns an exception.     
///            FromValue(). Store Result in the shared                                                                                                                                                                                                                  
///            state of promise2 Promise by using 
///            SetResult().
///   6        Check if promise2 Promise throws an               Verifies that SetResult() throws
///            the exception when SetResult() is                 promise_already_satisfied exception, because user 
///            called.                                           tries to store value for the second time 
///                                                              on the shared state of promise2 Promise.
/// ========= ================================================== =======================================================
///
/// @endverbatim
/// @}
TEST_F(APromise, SetResult_ThrowsPromiseAlreadySatisfiedException) {
    ara::core::Result<int> const result{42};
    ara::core::Promise<int> promise1;
    ara::core::Promise<int> promise2;

    EXPECT_THROW(
        {
            try {
                promise1.SetResult(result);
                promise1.SetResult(result);
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(promise_already_satisfied_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);

    EXPECT_THROW(
        {
            try {
                promise2.SetResult(ara::core::Result<int>::FromValue(12));
                promise2.SetResult(ara::core::Result<int>::FromValue(23));
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(promise_already_satisfied_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

/// @page PromiseUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_future() throws a promise already satisfied exception, when a void Promise has already been set via SetResult() API.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Promise< void, E >::SetResult(const Result<void, E> &result)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_promise_ut::TEST_F(APromiseVoid, SetResult_ThrowsPromiseAlreadySatisfiedException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface and Fault injection test for :need:`SWS_CORE_00421`, :need:`SWS_CORE_00443` and :need:`SWS_CORE_06355`
///
/// ========= ================================================== =======================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =======================================================     
///   1        Store an empty value in the shared state          empty value is stored in the shared state of promise1    
///            of promise1 Promise by using SetResult().         Promise and makes the state ready.
///   2        Store an empty value in the shared state          SetResult() returns an exception.   
///            of promise1 Promise by using SetResult().
///   3        Check if promise1 Promise throws an               Verifies that the second call of SetResult() throws  
///            exception when SetResults() is called.            promise_already_satisfied exception, because 
///                                                              user tries to store value for the second time 
///                                                              on the shared state of promise1 Promise.
///   4        Create Result obj with an empty value by          empty value is stored in the shared state of promise2    
///            using FromValue(). Store Result in the            Promise and makes the state ready.                                                                                                                                                                                                        
///            shared state of promise2 Promise by using 
///            SetResult().
///   5        Create Result obj with an empty value by          SetResult() returns an exception.     
///            using FromValue(). Store Result in the                                                                                                                                                                                                                   
///            shared state of promise2 Promise by using 
///            SetResult().
///   6        Check if promise2 Promise throws an               Verifies that the second call of SetResult() throws      
///            the exception when SetResult() is                 promise_already_satisfied exception, because user 
///            called.                                           tries to store value for the second time 
///                                                              on the shared state of promise2 Promise.
/// ========= ================================================== =======================================================
///
/// @endverbatim
/// @}
TEST_F(APromiseVoid, SetResult_ThrowsPromiseAlreadySatisfiedException) {
    ara::core::Result<void> const result;
    ara::core::Promise<void> promise1;
    ara::core::Promise<void> promise2;

    EXPECT_THROW(
        {
            try {
                promise1.SetResult(result);
                promise1.SetResult(result);
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(promise_already_satisfied_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);

    EXPECT_THROW(
        {
            try {
                promise2.SetResult(ara::core::Result<void>::FromValue());
                promise2.SetResult(ara::core::Result<void>::FromValue());
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(promise_already_satisfied_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

} // namespace core_promise_ut
