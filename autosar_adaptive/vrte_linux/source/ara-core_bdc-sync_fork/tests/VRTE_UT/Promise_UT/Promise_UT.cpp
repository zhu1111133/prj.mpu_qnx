/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <chrono>

#include "ara/core/core_error_domain.h"
#include "ara/core/error_code.h"
#include "ara/core/future_error_domain.h"
#include "ara/core/internal/result_storage.h"
#include "ara/core/internal/state.h"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include "ara/core/utility.h"
#include "ara/core/variant.h"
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

/// @brief Unit Test of class Promise
///
/// @defgroup Promise_Unit_Test Promise Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: APromise
///     :id: TS_UNIT_PROMISE
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_PROMISE
///     :tests: SWS_CORE_00343, SWS_CORE_00351, SWS_CORE_00345, SWS_CORE_00346, SWS_CORE_00353, SWS_CORE_00354,
///     SWS_CORE_00352, SWS_CORE_00344, SWS_CORE_00340, SWS_CORE_00341,
///             SWS_CORE_00342, SWS_CORE_00350, SWS_CORE_00349, SWS_CORE_00356, SWS_CORE_00355, SWS_CORE_00356,
///             SWS_CORE_06345, SWS_CORE_06343, SWS_CORE_06351, SWS_CORE_06353, SWS_CORE_06354, SWS_CORE_06352,
///             SWS_CORE_06344, SWS_CORE_06340, SWS_CORE_06341, SWS_CORE_06342, SWS_CORE_06350, SWS_CORE_06349,
///             SWS_CORE_06355, SWS_CORE_06356, SC_ARA_CORE_Promise
///
///     **Test Scope**
///
///     | Verify the behavior of Promise class. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: Promise_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise move assignment operator.
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class copy assignment operator.
///
/// @endverbatim

TEST_F(APromise, PromiseCopyAssignment) {
    EXPECT_FALSE((std::is_copy_assignable<ara::core::Promise<int>>::value));
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class SetValue() API with value copy.
///
/// @endverbatim

TEST_F(APromise, PromiseSetValue_Copy) {
    int value = 17;

    std::thread t1([&]() { p1_instance.set_value(value); });

    EXPECT_EQ(17, f1_instance.get());

    p2_instance.set_value(value);
    f2_instance = p2_instance.get_future();
    EXPECT_EQ(17, f2_instance.get());

    t1.join();
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class SetValue() API with move semantics.
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class SetValue() API with value copy.
///
/// @endverbatim

TEST_F(APromiseVoid, PromiseSetValue) {
    p1_instance.set_value();
    EXPECT_EQ(true, f1_instance.is_ready());

    p2_instance.set_value();
    f2_instance = p2_instance.get_future();
    EXPECT_EQ(true, f2_instance.is_ready());
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class SetError() API with move semantics.
///
/// @endverbatim

TEST_F(APromise, PromiseSetError_Move) {
    auto ec = ara::core::ErrorCode(13, ara::core::GetCoreErrorDomain(), 19);

    std::thread t1([&]() { p1_instance.SetError(std::move(ec)); });

    auto r1 = f1_instance.GetResult();
    EXPECT_EQ(13, r1.Error().Value());
    EXPECT_EQ(19, r1.Error().SupportData());

    p2_instance.SetError(std::move(ec));
    f2_instance = p2_instance.get_future();
    auto r2 = f2_instance.GetResult();
    EXPECT_EQ(13, r2.Error().Value());
    EXPECT_EQ(19, r2.Error().SupportData());

    t1.join();
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class SetError() API with error value copy.
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of move assignement for void specialized Promise class.
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of copy assignement for void specialized Promise class.
///
/// @endverbatim

TEST_F(APromiseVoid, PromiseCopyAssignmentVoid) {
    EXPECT_FALSE((std::is_copy_assignable<ara::core::Promise<void, ara::core::ErrorCode>>::value));
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class SetError() API with error value moved.
///
/// @endverbatim

TEST_F(APromiseVoid, PromiseSetError_Move) {
    auto ec = ara::core::ErrorCode(13, ara::core::GetCoreErrorDomain(), 19);

    std::thread t1([&]() { p1_instance.SetError(std::move(ec)); });

    auto r1 = f1_instance.GetResult();
    EXPECT_EQ(13, r1.Error().Value());
    EXPECT_EQ(19, r1.Error().SupportData());

    std::thread t2([&]() { p2_instance.SetError(std::move(ec)); });

    f2_instance = p2_instance.get_future();
    auto r2 = f2_instance.GetResult();
    EXPECT_EQ(13, r2.Error().Value());
    EXPECT_EQ(19, r2.Error().SupportData());

    t1.join();
    t2.join();
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class SetError() API with error value copied.
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Swap method for Promise class.
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Swap method for void specialized Promise class.
///
/// @endverbatim

TEST_F(APromiseVoid, SwapVoid) {
    f2_instance = p2_instance.get_future();

    auto t1 = std::thread([&] { p1_instance.set_value(); });

    t1.join();

    p1_instance.swap(p2_instance);
    EXPECT_NO_THROW(p1_instance.set_value());
    EXPECT_THROW(p2_instance.set_value(), std::exception);
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class GetFuture() API.
///
/// @endverbatim

TEST_F(APromise, PromiseGetFuture) {
    std::thread t([&]() {
        f2_instance = p2_instance.get_future();
        p2_instance.set_value(17);
    });

    t.join();

    EXPECT_EQ(17, f2_instance.get());
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of get_future() API when the future is already retrieved.
///
/// @endverbatim

TEST_F(APromise, GetFuture_ThrowsFutAlreadyRetrievedException) {
    std::string fut_exception_msg = "some random message";
    ara::core::Promise<int> promise;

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of get_future() API when there is no shared state.
///
/// @endverbatim

TEST_F(APromise, GetFuture_ThrowsNoStateException) {
    std::string fut_exception_msg = "some random message";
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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of void specialized Promise class GetFuture() API.
///
/// @endverbatim

TEST_F(APromiseVoid, PromiseGetFuture) {
    std::thread t([&]() {
        f2_instance = p2_instance.get_future();
        p2_instance.set_value();
    });

    t.join();

    EXPECT_EQ(true, f2_instance.is_ready());
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of void Promise get_future() when the future is already retrieved
///
/// @endverbatim

TEST_F(APromiseVoid, GetFuture_ThrowsFutAlreadyRetrievedException) {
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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of void Promise get_future() when there is no shared state
///
/// @endverbatim

TEST_F(APromiseVoid, GetFuture_ThrowsNoStateException) {
    std::string fut_exception_msg = "some random message";
    ara::core::Promise<void> promise;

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class default constructor.
///
/// @endverbatim

TEST_F(APromise, DefaultCtor) {
    f2_instance = p2_instance.get_future();

    auto t1 = std::thread([&] { p2_instance.set_value(1); });

    f2_instance.wait();
    EXPECT_EQ(1, f2_instance.get());

    t1.join();
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class move constructor.
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class copy constructor.
///
/// @endverbatim

TEST_F(APromise, CopyCtor) {
    EXPECT_EQ(false, std::is_copy_constructible<ara::core::Promise<int>>::value);
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Promise class destructor when the shared state is ready.
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Promise class destructor when the shared state is not ready.
///
/// @endverbatim

TEST_F(APromise, destructor_WithSharedStateIsNotReady) {
    ara::core::Future<int> future;
    {
        ara::core::Promise<int> promise;
        future = promise.get_future();

        // If the promise object is destroyed when the shared state is not ready,
        // the promise object abandons the shared state.
    }

    // if the shared state is not ready, promise will stores an exception object of type ara::core::FutureException
    // with an error condition ara::core::future_errc::broken_promise, makes the shared state ready and releases it
    EXPECT_EQ(ara::core::future_errc::broken_promise, future.GetResult().Error());
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of void specialized Promise class default constructor.
///
/// @endverbatim

TEST_F(APromiseVoid, DefaultCtorVoid) {
    f2_instance = p2_instance.get_future();
    EXPECT_EQ(false, f2_instance.is_ready());

    auto t1 = std::thread([&] { p2_instance.set_value(); });

    f2_instance.wait();
    EXPECT_EQ(true, f2_instance.is_ready());

    t1.join();
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of void specialized Promise class move constructor.
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of void specialized Promise class copy constructor.
///
/// @endverbatim

TEST_F(APromiseVoid, CopyCtorVoid) {
    EXPECT_EQ(false, (std::is_copy_constructible<ara::core::Promise<void, ara::core::ErrorCode>>::value));
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Promise class destructor when the shared state is ready.
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Promise class destructor when the shared state is not ready.
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class when set_exception is triggered.
///
/// @endverbatim

/**
 * Exception rises when using get(). promise sets an exception. Promise and Future are of type int
 */
TEST_F(APromise, setException_logic_error) {
    p2_instance.set_exception(std::make_exception_ptr(std::logic_error("logic_error")));
    f2_instance = p2_instance.get_future();
    EXPECT_THROW(f2_instance.get(), std::exception);
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of Promise class when SetError() API is invoked.
///
/// @endverbatim

/**
 * Exception rises when using get(). Promise sets an error. Promise and Future are of type int
 */
TEST_F(APromise, setErr_logic_error) {
    auto ec = ara::core::ErrorCode(13, ara::core::GetCoreErrorDomain(), 19);
    p2_instance.SetError(std::move(ec));
    f2_instance = p2_instance.get_future();
    EXPECT_THROW(f2_instance.get(), std::exception);
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of void specialized Promise class when set_exception is triggered.
///
/// @endverbatim

/**
 * Exception rises when using get(). promise sets an exception. Promise and Future are of type void
 */
TEST_F(APromiseVoid, setException_logic_error) {
    p2_instance.set_exception(std::make_exception_ptr(std::logic_error("logic_error")));
    f2_instance = p2_instance.get_future();
    EXPECT_THROW(f2_instance.get(), std::exception);
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of void specialized Promise class when SetError() API is invoked.
///
/// @endverbatim

/**
 * Exception rises when using get(). Promise sets an error. Promise and Future are of type void
 */
TEST_F(APromiseVoid, setErr_logic_error) {
    auto ec = ara::core::ErrorCode(13, ara::core::GetCoreErrorDomain(), 19);
    p2_instance.SetError(std::move(ec));
    f2_instance = p2_instance.get_future();
    EXPECT_THROW(f2_instance.get(), std::exception);
}

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the Result object can be copied into the shared state using Promise::SetResult
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the Result object can be moved into the shared state using Promise::SetResult
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the void specialization of Result object can be copied into the
///      | shared state using Promise::SetResult
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the void specialization of Result object can be moved into the
///      | shared state using Promise::SetResult
///
/// @endverbatim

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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of SetResult() when there is no shared state
///
/// @endverbatim

TEST_F(APromise, SetResult_ThrowsNoStateException) {
    ara::core::Result<int> const result{42};
    std::string fut_exception_msg1 = "some random message";
    std::string fut_exception_msg2 = "some random message";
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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of SetResult() for void specialized Promise, when there is no shared state
///
/// @endverbatim

TEST_F(APromiseVoid, SetResult_ThrowsNoStateException) {
    ara::core::Result<void> const result;
    std::string fut_exception_msg1 = "some random message";
    std::string fut_exception_msg2 = "some random message";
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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of SetResult() when the promise is already satisfied
///
/// @endverbatim

TEST_F(APromise, SetResult_ThrowsPromiseAlreadySatisfiedException) {
    ara::core::Result<int> const result{42};
    std::string fut_exception_msg1 = "some random message";
    std::string fut_exception_msg2 = "some random message";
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

/// @addtogroup Promise_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of SetResult() for void specialized Promise, when the promise
///      | is already satisfied.
///
/// @endverbatim

TEST_F(APromiseVoid, SetResult_ThrowsPromiseAlreadySatisfiedException) {
    ara::core::Result<void> const result;
    std::string fut_exception_msg1 = "some random message";
    std::string fut_exception_msg2 = "some random message";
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
