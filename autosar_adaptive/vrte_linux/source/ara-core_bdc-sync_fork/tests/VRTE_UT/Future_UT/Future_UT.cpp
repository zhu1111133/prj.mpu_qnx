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
#include <sstream>
#include <thread>
#include "ara/core/abort.h"
#include "ara/core/core_error_domain.h"
#include "ara/core/error_code.h"
#include "ara/core/exception.h"
#include "ara/core/future_error_domain.h"
#include "ara/core/internal/result_storage.h"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include "ara/core/utility.h"
#include "ara/core/variant.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/future.h"
#include "ara/core/internal/state.h"
#include "ara/core/promise.h"

using namespace ::testing;

const char* broken_promise_message = "broken promise";
const char* future_already_retrieved_message = "future already retrieved";
const char* promise_already_satisfied_message = "promise already satisfied";
const char* no_state_message = "no state associated with this future";

/// @brief Unit Test of class Future
///
/// @defgroup Future_Unit_Test Future Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: AFuturePromise
///     :id: TS_UNIT_FUTURE
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_FUTURE
///     :tests: SWS_CORE_00412, SWS_CORE_00361, SWS_CORE_00321, SWS_CORE_00322, SWS_CORE_00323, SWS_CORE_00334, SWS_CORE_00335, SWS_CORE_00333, SWS_CORE_06221, SWS_CORE_06222, SWS_CORE_06223, SWS_CORE_06234,
///             SWS_CORE_06233, SWS_CORE_00325, SWS_CORE_06225, SWS_CORE_00328, SWS_CORE_06228, SWS_CORE_00329, SWS_CORE_06229, SWS_CORE_00330, SWS_CORE_06230, SWS_CORE_00327, SWS_CORE_06227, SWS_CORE_00332,
///             SWS_CORE_06232, SWS_CORE_00326, SWS_CORE_06226, SWS_CORE_00336, SWS_CORE_06236, SWS_CORE_00331, SWS_CORE_06231, SWS_CORE_06235, SC_ARA_CORE_Future, SC_ARA_CORE_FutureException
///
///     **Test Scope**
///
///     Verify the behaviour of Future. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: Future_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

class AFuturePromise : public Test {
   public:
    void set_promise(ara::core::Promise<int>&& promise_obj, int value, int sleep_time) {
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        promise_obj.set_value(value);
    }

    ara::core::Promise<int> p1_instance;
    ara::core::Future<int> f1_instance = p1_instance.get_future();

    ara::core::Promise<int> p2_instance;
    ara::core::Future<int> f2_instance = p2_instance.get_future();

    std::thread t1;
    std::thread t2;
};

class AFutureException : public Test {
   public:
    ara::core::Promise<int> p1_instance;
    ara::core::Future<int> f1_instance = p1_instance.get_future();
    std::thread t1;
    std::thread t2;

    std::string fut_exception_msg = "some random message";

    void set_exception(ara::core::Promise<int, ara::core::ErrorCode>&& promise_obj, const std::error_code& err_code) {
        try {
#ifdef __QNX__
            throw std::future_error(err_code);
#else   // linux
            std::__throw_future_error(err_code.value());
#endif  // __QNX__
        } catch (const std::exception& e) {
            try {
                promise_obj.set_exception(std::current_exception());
            } catch (...) {
            }  // set_exception() may throw too
        }
    }

    void raise_exception(ara::core::Future<int, ara::core::ErrorCode>&& future_obj) {
        try {
            future_obj.get();
        } catch (const ara::core::Exception& e) {
            fut_exception_msg = e.what();
        }
    }
};

class AFuturePromiseVoid : public Test {
   public:
    void set_promise(ara::core::Promise<void, ara::core::ErrorCode>&& promise_obj, int sleep_time) {
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
        promise_obj.set_value();
    }

    ara::core::Promise<void, ara::core::ErrorCode> p1_instance;
    ara::core::Future<void, ara::core::ErrorCode> f1_instance = p1_instance.get_future();

    ara::core::Promise<void, ara::core::ErrorCode> p2_instance;
    ara::core::Future<void, ara::core::ErrorCode> f2_instance = p2_instance.get_future();

    std::thread t1;
    std::thread t2;
};

class AFutureVoidException : public Test {
   public:
    ara::core::Promise<void> p1_instance;
    ara::core::Future<void> f1_instance = p1_instance.get_future();
    std::thread t1;
    std::thread t2;

    std::string fut_exception_msg = "some random message";

    void set_exception(ara::core::Promise<void, ara::core::ErrorCode>&& promise_obj, const std::error_code& err_code) {
        try {
#ifdef __QNX__
            throw std::future_error(err_code);
#else   // linux
            std::__throw_future_error(err_code.value());
#endif  // __QNX__
        } catch (std::exception& e) {
            try {
                promise_obj.set_exception(std::current_exception());
            } catch (...) {
            }  // set_exception() may throw too
        }
    }

    void raise_exception(ara::core::Future<void, ara::core::ErrorCode>&& future_obj) {
        try {
            future_obj.get();
        } catch (const ara::core::Exception& e) {
            fut_exception_msg = e.what();
        }
    }
};

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if a Future object is written into output stream.
///
/// @endverbatim

TEST_F(AFuturePromise, Overload_Operator) {
    std::ostringstream promise_stream;
    auto ec = ara::core::ErrorCode(41, ara::core::GetCoreErrorDomain(), 42);
    auto fe = ara::core::FutureException(ec);

    promise_stream << fe;
    std::string test_str = "FutureException: Core:41:42 (Unknown error)";
    std::string name = promise_stream.str();

    EXPECT_EQ(test_str, name);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify ara::core::future_status enum values.
///
/// @endverbatim

TEST_F(AFuturePromise, enumTest) {
    ASSERT_EQ(1, static_cast<int>(ara::core::future_status::kReady));
    ASSERT_EQ(2, static_cast<int>(ara::core::future_status::kTimeout));
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the basic operations on default constructed Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, DefaultCtor) {
    ara::core::Future<int> f;
    EXPECT_EQ(false, f.valid());

    ara::core::Future<int> f2{std::move(f)};
    EXPECT_EQ(false, f2.valid());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of shared state constructed Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, SharedStateCtor) {
    ara::core::Promise<int> p;
    ara::core::Future<int> f{p.get_future()};

    EXPECT_EQ(true, f.valid());

    ara::core::Promise<int> p2;
    p2.set_value(22);
    ara::core::Future<int> f2{p2.get_future()};

    EXPECT_EQ(true, f2.valid());
    EXPECT_EQ(22, f2.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the basic operations on move constructed Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, MoveCtor) {
    ara::core::Promise<std::string> p;
    p.set_value("move");

    ara::core::Future<std::string> f{p.get_future()};
    EXPECT_EQ(true, f.valid());

    ara::core::Future<std::string> f2{std::move(f)};

    EXPECT_EQ(false, f.valid());
    EXPECT_EQ(true, f2.valid());
    EXPECT_EQ("move", f2.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the copy constructor of Future class is disabled.
///
/// @endverbatim

TEST_F(AFuturePromise, CopyCtor) {
    EXPECT_FALSE(std::is_copy_constructible<ara::core::Future<int>>::value);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the Assignment operator of Future class is disabled.
///
/// @endverbatim

TEST_F(AFuturePromise, AssignmentOperator) {
    EXPECT_FALSE(std::is_copy_assignable<ara::core::Future<int>>::value);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Future class Destructor.
///
/// @endverbatim

struct DtorTest {
    ~DtorTest() {
        dtor_was_called = true;
    }
    static bool dtor_was_called;
};

bool DtorTest::dtor_was_called = false;

TEST_F(AFuturePromise, destructor_ReleaseSharedState) {
    {
        ara::core::Promise<DtorTest>* promise_ptr;
        ara::core::Future<DtorTest> future;

        promise_ptr = new ara::core::Promise<DtorTest>();
        future = promise_ptr->get_future();

        // At this point both future and promise are referring to same shared state
        EXPECT_TRUE(future.valid());

        promise_ptr->set_value(DtorTest());
        DtorTest::dtor_was_called = false;

        // If we provide a value to ara::core::Promise and make the shared state ready before destroying it,
        // the associated ara::core::Future will be able to retrive the value
        delete promise_ptr;

        // only future has the shared state now, promise releases its shared state

        // ensures that future is valid, it has the shared state even
        // after the associated promise is destroyed
        EXPECT_TRUE(future.valid());
        EXPECT_FALSE(DtorTest::dtor_was_called = false);

        // when the future object is destroyed, it releases any associated shared state
    }

    // both future and promise releases the shared state
    // future is invalid when it has no shared state
    EXPECT_TRUE(DtorTest::dtor_was_called);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the basic operations on default-constructed void specialized Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, CtorV) {
    ara::core::Future<void, ara::core::ErrorCode> fVoid;
    EXPECT_EQ(false, fVoid.valid());

    ara::core::Promise<void, ara::core::ErrorCode> pError;
    pError.set_value();
    ara::core::Future<void, ara::core::ErrorCode> fError{pError.get_future()};

    EXPECT_EQ(true, fError.valid());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the basic operations on move-constructed void specialized Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, MoveCtorV) {
    EXPECT_TRUE((std::is_move_constructible<ara::core::Future<void, ara::core::ErrorCode>>::value));
    ara::core::Future<void, ara::core::ErrorCode> fVoid;
    ara::core::Future<void, ara::core::ErrorCode> fVoid2(std::move(fVoid));
    EXPECT_EQ(false, fVoid2.valid());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the copy constructor of void specialized Future is disabled.
///
/// @endverbatim

TEST_F(AFuturePromise, CopyCtorV) {
    EXPECT_FALSE((std::is_copy_constructible<ara::core::Future<void, ara::core::ErrorCode>>::value));
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Future class Destructor.
///
/// @endverbatim

TEST_F(AFuturePromise, destructor_ReleaseSharedState_ForVoidFuture) {
    {
        ara::core::Promise<void>* promise_ptr;
        ara::core::Future<void> future;

        promise_ptr = new ara::core::Promise<void>();
        future = promise_ptr->get_future();

        // At this point both future and promise are referring to same shared state
        EXPECT_TRUE(future.valid());

        promise_ptr->set_value();

        // If we provide a value to ara::core::Promise and make the shared state ready before destroying it,
        // the associated ara::core::Future will be able to retrive the value
        delete promise_ptr;

        // only future has the shared state now, promise releases its shared state

        // ensures that future is valid, it has the shared state even
        // after the associated promise is destroyed
        EXPECT_TRUE(future.valid());
    }

    // when the future object is destroyed, it releases any associated shared state
    // both future and promise releases the shared state
    // future is invalid when it has no shared state
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Future class's move assignment operator.
///
/// @endverbatim

TEST_F(AFuturePromise, FutureMoveAssignment) {
    p1_instance.set_value(10);

    ara::core::Future<int> f;
    f = std::move(f1_instance);
    f = std::move(f);  // this line is added to fulfill coverage requirements

    EXPECT_EQ(10, f.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Future class's move assignment operator.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, FutureMoveAssignmentVoid) {
    p1_instance.set_value();

    ara::core::Future<void, ara::core::ErrorCode> f;
    f = std::move(f1_instance);
    f = std::move(f);  // this line is added to fulfill coverage requirements

    EXPECT_EQ(true, f.is_ready());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that a Future instance waits for a value to become available.
///
/// @endverbatim

TEST_F(AFuturePromise, FutureWait) {
    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 37, 50);
    t2 = std::thread(&AFuturePromise::set_promise, this, std::move(p2_instance), 43, 150);

    EXPECT_EQ(false, f1_instance.is_ready());
    EXPECT_EQ(false, f2_instance.is_ready());

    f1_instance.wait();

    EXPECT_EQ(true, f1_instance.is_ready());
    EXPECT_EQ(false, f2_instance.is_ready());

    f2_instance.wait();

    EXPECT_EQ(true, f2_instance.is_ready());
    EXPECT_EQ(37, f1_instance.get());
    EXPECT_EQ(43, f2_instance.get());

    t1.join();
    t2.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of wait() when future is invalid
///
/// @endverbatim

TEST_F(AFuturePromise, wait_WithInvalidFuture) {
    std::string fut_exception_msg = "some random message";
    ara::core::Future<int> invalid_future;

    EXPECT_THROW(
        {
            try {
                invalid_future.wait();
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that a void specialized Future instance waits for a value to become available.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, FutureWaitVoid) {
    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 50);
    t2 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p2_instance), 150);

    EXPECT_EQ(false, f1_instance.is_ready());
    EXPECT_EQ(false, f2_instance.is_ready());

    f1_instance.wait();

    EXPECT_EQ(true, f1_instance.is_ready());
    EXPECT_EQ(false, f2_instance.is_ready());

    f2_instance.wait();

    EXPECT_EQ(true, f2_instance.is_ready());

    t1.join();
    t2.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of wait() when void specialized future is invalid
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, wait_WithInvalidFuture) {
    ara::core::Future<void> invalid_future;

    EXPECT_THROW(
        {
            try {
                invalid_future.wait();
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Waits for the given period, or until a value is available.
///      | Verify the status of Future.wait_for().
///
/// @endverbatim

TEST_F(AFuturePromise, FutureWaitFor) {
    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 37, 50);
    t2 = std::thread(&AFuturePromise::set_promise, this, std::move(p2_instance), 4, 200);

    EXPECT_EQ(ara::core::future_status::kReady, f1_instance.wait_for(std::chrono::milliseconds(100)));
    EXPECT_EQ(ara::core::future_status::kTimeout, f2_instance.wait_for(std::chrono::microseconds(10)));
    EXPECT_EQ(37, f1_instance.get());
    EXPECT_EQ(4, f2_instance.get());

    t1.join();
    t2.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of wait_for() when future is invalid
///
/// @endverbatim

TEST_F(AFuturePromise, wait_for_WithInvalidFuture) {
    ara::core::Future<int> invalid_future;

    EXPECT_THROW(
        {
            try {
                invalid_future.wait_for(std::chrono::milliseconds(10));
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Waits for the given period, or until a value is available.
///      | Verify the status of void specialized Future.wait_for().
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, FutureWaitForVoid) {
    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 50);
    t2 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p2_instance), 200);

    EXPECT_EQ(ara::core::future_status::kReady, f1_instance.wait_for(std::chrono::milliseconds(100)));
    EXPECT_EQ(ara::core::future_status::kTimeout, f2_instance.wait_for(std::chrono::microseconds(10)));

    t1.join();
    t2.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of wait_for() when void specialized future is invalid
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, wait_for_WithInvalidFuture) {
    ara::core::Future<void> invalid_future;

    EXPECT_THROW(
        {
            try {
                invalid_future.wait_for(std::chrono::milliseconds(10));
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Waits until the given time, or until a value is available.
///      | Verify the status of Future.wait_until().
///
/// @endverbatim

TEST_F(AFuturePromise, FutureWaitUntil) {
    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 37, 50);
    t2 = std::thread(&AFuturePromise::set_promise, this, std::move(p2_instance), 43, 200);

    EXPECT_EQ(false, f1_instance.is_ready());
    EXPECT_EQ(false, f2_instance.is_ready());

    std::chrono::system_clock::time_point duration_passed =
        std::chrono::system_clock::now() + std::chrono::milliseconds(100);

    EXPECT_EQ(ara::core::future_status::kReady, f1_instance.wait_until(duration_passed));
    EXPECT_EQ(ara::core::future_status::kTimeout, f2_instance.wait_until(duration_passed));
    EXPECT_EQ(37, f1_instance.get());
    EXPECT_EQ(43, f2_instance.get());

    t1.join();
    t2.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of wait_until() when future is invalid
///
/// @endverbatim

TEST_F(AFuturePromise, wait_until_WithInvalidFuture) {
    ara::core::Future<int> invalid_future;
    std::chrono::system_clock::time_point duration_passed =
        std::chrono::system_clock::now() + std::chrono::milliseconds(10);

    EXPECT_THROW(
        {
            try {
                invalid_future.wait_until(duration_passed);
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Waits until the given time, or until a value is available.
///      | Verify the status of void specialized Future.wait_until().
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, FutureWaitUntilVoid) {
    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 50);
    t2 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p2_instance), 200);

    EXPECT_EQ(false, f1_instance.is_ready());
    EXPECT_EQ(false, f2_instance.is_ready());

    std::chrono::system_clock::time_point duration_passed =
        std::chrono::system_clock::now() + std::chrono::milliseconds(100);

    EXPECT_EQ(ara::core::future_status::kReady, f1_instance.wait_until(duration_passed));
    EXPECT_EQ(ara::core::future_status::kTimeout, f2_instance.wait_until(duration_passed));

    t1.join();
    t2.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of wait_until() when void specialized future is invalid
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, wait_until_WithInvalidFuture) {
    ara::core::Future<void> invalid_future;
    std::chrono::system_clock::time_point duration_passed =
        std::chrono::system_clock::now() + std::chrono::milliseconds(10);

    EXPECT_THROW(
        {
            try {
                invalid_future.wait_until(duration_passed);
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the Future instance is valid.
///
/// @endverbatim

TEST_F(AFuturePromise, FutureValid) {
    EXPECT_EQ(true, f1_instance.valid());

    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 1, 50);

    EXPECT_EQ(true, f1_instance.valid());

    f1_instance.wait();
    f1_instance.get();

    EXPECT_EQ(false, f1_instance.valid());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the void specialized Future instance is valid.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, FutureValidVoid) {
    EXPECT_EQ(true, f1_instance.valid());

    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 50);

    EXPECT_EQ(true, f1_instance.valid());

    f1_instance.wait();
    f1_instance.get();

    EXPECT_EQ(false, f1_instance.valid());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of is_ready() when future is valid
///
/// @endverbatim

TEST_F(AFuturePromise, FutureIsReady) {
    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 2, 100);

    EXPECT_EQ(false, f1_instance.is_ready());

    f1_instance.wait();

    EXPECT_EQ(true, f1_instance.is_ready());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of is_ready() when future is invalid
///
/// @endverbatim

TEST_F(AFuturePromise, is_ready_WithInvalidFuture) {
    ara::core::Future<int> invalid_future;
    bool is_invalid_future_ready = invalid_future.is_ready();
    EXPECT_FALSE(is_invalid_future_ready);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of is_ready() when void specialized future is valid
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, FutureIsReadyVoid) {
    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 100);

    EXPECT_EQ(false, f1_instance.is_ready());

    f1_instance.wait();

    EXPECT_EQ(true, f1_instance.is_ready());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of is_ready() when void specialized future is invalid
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, is_ready_WithInvalidFuture) {
    ara::core::Future<void> invalid_future;
    bool is_invalid_future_ready = invalid_future.is_ready();
    EXPECT_FALSE(is_invalid_future_ready);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the value returned by Future.get() is equal to the value set by it's corresponding Promise.
///
/// @endverbatim

TEST_F(AFuturePromise, FutureGetResult) {
    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 10, 0);
    EXPECT_EQ(f1_instance.get(), 10);

    t2 = std::thread(&AFuturePromise::set_promise, this, std::move(p2_instance), 20, 0);
    EXPECT_EQ(f2_instance.get(), 20);

    t1.join();
    t2.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Future.get() when Future is invalid
///
/// @endverbatim

TEST_F(AFutureException, get_WithInvalidFuture) {
    ara::core::Future<int> invalid_future;

    EXPECT_THROW(
        {
            try {
                invalid_future.get();
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Future.get().
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, FutureVoidGetResult) {
    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 0);
    EXPECT_EQ(f1_instance.valid(), true);
    f1_instance.get();

    t2 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p2_instance), 0);
    EXPECT_EQ(f2_instance.valid(), true);
    f2_instance.get();

    t1.join();
    t2.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of void specialized Future.get() when Future is invalid.
///
/// @endverbatim

TEST_F(AFutureVoidException, get_WithInvalidFuture) {
    ara::core::Future<void> invalid_future;

    EXPECT_THROW(
        {
            try {
                invalid_future.get();
            } catch (const ara::core::FutureException& fe) {
                EXPECT_EQ(no_state_message, fe.what());
                throw;
            }
        },
        ara::core::FutureException);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the Result returned by Future.GetResult() is equal to the one set by it's corresponding Promise.
///
/// @endverbatim

TEST_F(AFuturePromise, Future_Nodiscard_GetResult) {
    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 10, 0);
    EXPECT_EQ(f1_instance.GetResult().Value(), 10);

    p2_instance.SetError(ara::core::CoreErrc::kInvalidMetaModelPath);
    EXPECT_EQ(f2_instance.GetResult().Error(), ara::core::CoreErrc::kInvalidMetaModelPath);

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the Result returned by Future.GetResult() is equal to the one set by it's corresponding Promise.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, Future_Nodiscard_VoidGetResult) {
    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 0);
    EXPECT_EQ(f1_instance.valid(), true);
    f1_instance.GetResult().Value();

    p2_instance.SetError(ara::core::CoreErrc::kInvalidMetaModelPath);
    EXPECT_EQ(f2_instance.GetResult().Error(), ara::core::CoreErrc::kInvalidMetaModelPath);

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the exception thrown by Future.get() is ara::core::future_errc::broken_promise.
///
/// @endverbatim

TEST_F(AFutureException, GetResult_BrokenPromise_Exception) {
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance), std::future_errc::broken_promise);
    t2 = std::thread(&AFutureException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(broken_promise_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the exception thrown by Future.get() is ara::core::future_errc::future_already_retrieved.
///
/// @endverbatim

TEST_F(AFutureException, GetResult_FutAlreadyRetrieved_Exception) {
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance),
                     std::future_errc::future_already_retrieved);
    t2 = std::thread(&AFutureException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(future_already_retrieved_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the exception thrown by Future.get() is ara::core::future_errc::promise_already_satisfied.
///
/// @endverbatim

TEST_F(AFutureException, GetResult_PromiseSatisfied_Exception) {
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance),
                     std::future_errc::promise_already_satisfied);
    t2 = std::thread(&AFutureException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(promise_already_satisfied_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the exception thrown by Future.get() is ara::core::future_errc::no_state.
///
/// @endverbatim

TEST_F(AFutureException, GetResult_NoState_Exception) {
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance), std::future_errc::no_state);
    t2 = std::thread(&AFutureException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(no_state_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the exception thrown by Future.get() is ara::core::CoreErrc::kInvalidArgument.
///
/// @endverbatim

TEST_F(AFutureException, GetResult_InvalidArg_Exception) {
    std::error_code ec = std::make_error_code(std::errc::invalid_argument);
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance), ec);
    t2 = std::thread(&AFutureException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(ec.message(), fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the exception thrown by Future.get() is of type std::exception.
///
/// @endverbatim

TEST_F(AFutureException, GetResult_STD_Exception) {
    try {
        throw std::invalid_argument("some std::execption");
    } catch (...) {
        p1_instance.set_exception(std::current_exception());
    }

    EXPECT_EQ(ara::core::future_errc::broken_promise, f1_instance.GetResult().Error());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the exception thrown by Future.get() is ara::core::future_errc::broken_promise.
///
/// @endverbatim

TEST_F(AFutureVoidException, GetResult_BrokenPromise_Exception) {
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance),
                     std::future_errc::broken_promise);
    t2 = std::thread(&AFutureVoidException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(broken_promise_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the exception thrown by Future.get() is ara::core::future_errc::future_already_retrieved.
///
/// @endverbatim

TEST_F(AFutureVoidException, GetResult_FutAlreadyRetrieved_Exception) {
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance),
                     std::future_errc::future_already_retrieved);
    t2 = std::thread(&AFutureVoidException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(future_already_retrieved_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the exception thrown by Future.get() is ara::core::future_errc::promise_already_satisfied.
///
/// @endverbatim

TEST_F(AFutureVoidException, GetResult_PromiseSatisfied_Exception) {
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance),
                     std::future_errc::promise_already_satisfied);
    t2 = std::thread(&AFutureVoidException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(promise_already_satisfied_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the exception thrown by Future.get() is ara::core::future_errc::no_state.
///
/// @endverbatim

TEST_F(AFutureVoidException, GetResult_NoState_Exception) {
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance), std::future_errc::no_state);
    t2 = std::thread(&AFutureVoidException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(no_state_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the exception thrown by Future.get() is ara::core::CoreErrc::kInvalidArgument.
///
/// @endverbatim

TEST_F(AFutureVoidException, GetResult_InvalidArg_Exception) {
    std::error_code ec = std::make_error_code(std::errc::invalid_argument);
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance), ec);
    t2 = std::thread(&AFutureVoidException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(ec.message(), fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the exception thrown by Future.get() is is of type std::exception.
///
/// @endverbatim

TEST_F(AFutureVoidException, GetResult_STD_Exception) {
    try {
        throw std::invalid_argument("some std::execption");
    } catch (...) {
        p1_instance.set_exception(std::current_exception());
    }

    EXPECT_EQ(ara::core::future_errc::broken_promise, f1_instance.GetResult().Error());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return a Future instance which contains an integer value.
///      | then() will return a Future instance which holds integer.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsFuture_WithFutureIsNotReady) {
    std::string msg = "Where Am I?";

    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 12, 30);

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        msg = "then() is executed";
        return f;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(12, result_future.get());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation throws a std::future_errc::no_state error.
///      | The continuation will return a Future instance which contains a future no_state error.
///      | then() will return a Future instance which holds future no_state error.
///
/// @endverbatim

TEST_F(AFutureException, then_CallbackReturnsFuture_WithFutureHasException) {
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance), std::future_errc::no_state);
    t1.join();

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) { return f; });

    EXPECT_EQ(true, result_future.is_ready());
    EXPECT_EQ(true, result_future.valid());

    try {
        result_future.get();
    } catch (const ara::core::FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(no_state_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return a void specialization of Future instance.
///      | then() will return a void specialization of Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsFutureVoid_WithFutureIsNotReady) {
    std::string msg = "Where Am I?";
    int result = 0;

    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 12, 30);

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        msg = "then() is executed";
        ara::core::Promise<void> p_;
        ara::core::Future<void> f_ = p_.get_future();
        p_.set_value();
        result = f.get();
        return f_;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(12, result);

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when the continuation throws a future error.
///      | The continuation will return a void specialization of Future instance which contains a future error.
///      | then() will return a void specialization of Future instance which holds future error.
///
/// @endverbatim

TEST_F(AFutureException, then_CallbackReturnsFutureVoid_WithFutureVoidHasException) {
    p1_instance.set_value(12);

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        f.wait();
        ara::core::Promise<void> p_;
        ara::core::Future<void> f_ = p_.get_future();
        std::error_code err_code = std::make_error_code(std::future_errc::no_state);
        try {
#ifdef __QNX__
            throw std::future_error(err_code);
#else   // linux
            std::__throw_future_error(err_code.value());
#endif  // __QNX__
        } catch (std::exception& e) {
            try {
                p_.set_exception(std::current_exception());
            } catch (...) {
            }  // set_exception() may throw too
        }
        return f_;
    });

    result_future.wait();

    EXPECT_EQ(true, result_future.is_ready());
    EXPECT_EQ(true, result_future.valid());

    try {
        result_future.get();
    } catch (const ara::core::FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(no_state_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is ready.
///      | The continuation will return a Future instance which contains an integer value.
///      | then() will return a Future instance which holds an integer.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsFuture_WithFutureIsReady) {
    std::string msg = "Where Am I?";

    p1_instance.set_value(12);

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        msg = "then() is executed";
        return f;
    });

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(12, result_future.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation throws a std::future_errc::broken_promise error.
///      | The continuation will return a Future instance which contains a future broken_promise error.
///      | then() will return a Future instance which holds future broken_promise error.
///
/// @endverbatim

TEST_F(AFutureException, then_CallbackReturnsFuture_WithBrokenPromiseException) {
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance), std::future_errc::broken_promise);
    t1.join();

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) { return f; });

    EXPECT_EQ(true, result_future.is_ready());
    EXPECT_EQ(true, result_future.valid());

    try {
        result_future.get();
    } catch (const ara::core::FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(broken_promise_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation throws a std::future_errc::future_already_retrieved error.
///      | The continuation will return a Future instance which contains a future future_already_retrieved error.
///      | then() will return a Future instance which holds future future_already_retrieved error.
///
/// @endverbatim

TEST_F(AFutureException, then_CallbackReturnsFuture_WithFutureAlreadyRetrievedException) {
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance),
                     std::future_errc::future_already_retrieved);
    t1.join();

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) { return f; });

    EXPECT_EQ(true, result_future.is_ready());
    EXPECT_EQ(true, result_future.valid());

    try {
        result_future.get();
    } catch (const ara::core::FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(future_already_retrieved_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of then() when continuation throws std::future_errc::promise_already_satisfied error.
///      | The continuation will return a Future instance which contains a future promise_already_satisfied error.
///      | then() will return a Future instance which holds future promise_already_satisfied error.
///
/// @endverbatim

TEST_F(AFutureException, then_CallbackReturnsFuture_WithPromiseAlreadySatisfiedException) {
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance),
                     std::future_errc::promise_already_satisfied);
    t1.join();

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) { return f; });

    EXPECT_EQ(true, result_future.is_ready());
    EXPECT_EQ(true, result_future.valid());

    try {
        result_future.get();
    } catch (const ara::core::FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(promise_already_satisfied_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation throws a non-future error.
///      | The continuation will return a Future instance which contains a future unknown_error.
///      | then() will return a Future instance which holds future unknown_error.
///
/// @endverbatim

TEST_F(AFutureException, then_CallbackReturnsFuture_WithInvalidArgumentException) {
    std::error_code ec = std::make_error_code(std::errc::invalid_argument);
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance), ec);
    t1.join();

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) { return f; });

    EXPECT_EQ(true, result_future.is_ready());
    EXPECT_EQ(true, result_future.valid());

    try {
        result_future.get();
    } catch (const ara::core::Exception& e) {
        fut_exception_msg = e.what();
    }

    EXPECT_EQ(ec.message(), fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation returns an invalid future.
///      | then() will return a Future instance which holds broken_promise error.
///
/// @endverbatim

TEST_F(AFutureException, then_CallbackReturnsInValidFuture) {
    ara::core::Promise<int> p1;
    auto f1 = p1.get_future();
    p1.set_value(12);

    auto result_future1 = f1.then([&](ara::core::Future<int> f) {
        f.wait();
        ara::core::Promise<int> p_;
        p_.set_value(1);
        auto f_ = p_.get_future();
        f_.get();
        return f_;
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future1.GetResult().Error());

    ara::core::Promise<int> p2;
    auto f2 = p2.get_future();
    p2.set_value(12);

    auto result_future2 = f2.then([&](ara::core::Future<int> f) {
        f.wait();
        ara::core::Promise<void> p_;
        p_.set_value();
        auto f_ = p_.get_future();
        f_.get();
        return f_;
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future2.GetResult().Error());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return a Result instance which contains an integer value.
///      | then() will return a Future instance which holds an integer.
///
/// @endverbatim

TEST_F(AFuturePromise, then_callbackReturnsResult_WithFutureIsNotReady) {
    std::string msg = "Where Am I?";

    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 12, 30);
    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        ara::core::Result<int, ara::core::ErrorCode> r{f.get() + 8};
        msg = "then() is executed";
        return r;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(20, result_future.get());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return a Result instance which holds an ara::core::ErrorCode.
///      | then() will return a Future instance which holds Result's ara::core::ErrorCode.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsResult_WithResultHasError) {
    std::string msg = "Where Am I?";

    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 12, 30);
    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        ara::core::Result<int, ara::core::ErrorCode> r{
            ara::core::ErrorCode(f.get(), ara::core::GetCoreErrorDomain(), 76)};
        msg = "then() is executed";
        return r;
    });

    EXPECT_EQ("Where Am I?", msg);
    EXPECT_EQ(true, result_future.valid());

    auto r = result_future.GetResult();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(12, r.Error().Value());
    EXPECT_EQ(76, r.Error().SupportData());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return a void specialization of Result instance.
///      | then() will return a void specialization of Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsResultVoid_WithFutureIsNotReady) {
    std::string msg = "Where Am I?";
    int result = 0;

    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 8, 20);
    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        ara::core::Result<void, ara::core::ErrorCode> r;
        msg = "then() is executed";
        result = f.get();
        return r;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(8, result);

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return a void specialization of Result instance which holds an ara::core::ErrorCode.
///      | then() will return a void specialization of Future instance which holds Result's ara::core::ErrorCode.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsResultVoid_WithResultHasError) {
    std::string msg = "Where Am I?";
    int result = 0;

    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 8, 20);
    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        ara::core::Result<void, ara::core::ErrorCode> r;
        ara::core::CoreErrc Errc(ara::core::CoreErrc::kInvalidArgument);
        r.EmplaceError(Errc);
        msg = "then() is executed";
        result = f.get();
        return r;
    });

    EXPECT_EQ("Where Am I?", msg);

    auto r = result_future.GetResult();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(8, result);
    EXPECT_EQ(ara::core::CoreErrc::kInvalidArgument, r.Error());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is ready.
///      | The continuation will return a Result instance which contains an integer value.
///      | then() will return a Future instance which holds an integer.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsResult_WithFutureIsReady) {
    std::string msg = "Where Am I?";

    p1_instance.set_value(12);

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        ara::core::Result<int, ara::core::ErrorCode> r{f.get() + 8};
        msg = "then() is executed";
        return r;
    });

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(20, result_future.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is ready.
///      | The continuation will return a Result instance which holds an ara::core::ErrorCode.
///      | then() will return a Future instance which holds Result's ara::core::ErrorCode.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsResultError_WithFutureIsReady) {
    std::string msg = "Where Am I?";

    p1_instance.set_value(12);

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        ara::core::Result<int, ara::core::ErrorCode> r{
            ara::core::ErrorCode(f.get(), ara::core::GetCoreErrorDomain(), 76)};
        msg = "then() is executed";
        return r;
    });

    EXPECT_EQ(true, result_future.valid());

    auto r = result_future.GetResult();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(12, r.Error().Value());
    EXPECT_EQ(76, r.Error().SupportData());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return an integer value.
///      | then() will return a Future instance which holds an integer.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsInteger_WithFutureIsNotReady) {
    std::string msg = "Where Am I?";

    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 12, 30);
    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        msg = "then() is executed";
        return f.get() + 8;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(20, result_future.get());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is ready.
///      | The continuation will return an integer value.
///      | then() will return a Future instance which holds an integer.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsInteger_WithFutureIsReady) {
    std::string msg = "Where Am I?";

    p1_instance.set_value(12);

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        msg = "then() is executed";
        return f.get() + 8;
    });

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(20, result_future.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return an std::string.
///      | then() will return a Future instance which holds an string.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsString) {
    ara::core::Promise<std::string> p;
    ara::core::Future<std::string> f = p.get_future();

    std::string value = "Hello";
    std::string msg = "Where Am I?";

    t1 = std::thread([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        p.set_value(value);
    });

    auto result_future = f.then([&](ara::core::Future<std::string> f_) {
        msg = "then() is executed";
        return f_.get() + " World!";
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ("Hello World!", result_future.get());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation is called by a Future of integer type and returns an string.
///      | then() will return a Future instance which holds an string.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsString_WithFutureOfIntType) {
    ara::core::Promise<int> p;
    ara::core::Future<int> f = p.get_future();

    std::string value = "Hello";
    std::string msg = "Where Am I?";

    t1 = std::thread([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        p.set_value(12);
    });

    auto result_future = f.then([&](ara::core::Future<int> f_) {
        msg = "then() is executed";
        auto x = f_.get();
        if (x == 12) {
            value = "Hello World!";
        } else {
            value = "This is bad";
        }
        return value;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ("Hello World!", result_future.get());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return nothing - void.
///      | then() will return a void specialization of Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsNothing_WithFutureIsNotReady) {
    std::string msg = "Where Am I?";
    int result = 0;

    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 12, 30);
    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        msg = "then() is executed";
        result = f.get() + 8;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(20, result);

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is ready.
///      | The continuation will return nothing - void.
///      | then() will return a void specialization of Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsNothing_WithFutureIsReady) {
    std::string msg = "Where Am I?";
    int result = 0;

    p1_instance.set_value(12);
    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        msg = "then() is executed";
        result = f.get() + 8;
    });

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(20, result);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when called immediately by another then() method.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsInteger_WithChainOfThenExecutions) {
    std::string msg = "Where Am I?";

    p1_instance.set_value(12);

    auto result_future = f1_instance
                             .then([&](ara::core::Future<int> f) {
                                 msg = "then() is executed 1 time";
                                 return f.get() + 8;
                             })
                             .then([&](ara::core::Future<int> f) {
                                 std::this_thread::sleep_for(std::chrono::milliseconds(10));
                                 msg = "then() is executed 2 times";
                                 return f.get() + 8;
                             })
                             .then([&](ara::core::Future<int> f) {
                                 msg = "then() is executed 3 times";
                                 return f.get() + 8;
                             });

    result_future.wait();

    EXPECT_EQ("then() is executed 3 times", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(36, result_future.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when Promise is satisfied by SetError().
///      | The continuation is called by a Future instance and returns a Future instance
///      | which contains error code set by corresponding Promise.SetError().
///      | then() will return a Future instance which holds errorcode set by Promise.SetError().
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsFuture_WithFutureHasError) {
    p1_instance.SetError(ara::core::CoreErrc::kInvalidMetaModelPath);

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) { return f; });

    EXPECT_EQ(ara::core::CoreErrc::kInvalidMetaModelPath, result_future.GetResult().Error());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation throws an exception.
///      | then() will return a Future instance which holds the exceptional result.
///
/// @endverbatim

TEST_F(AFutureException, then_CallbackThrowsException) {
    const int future_promise_count = 12;
    ara::core::Promise<int> promise[12];
    ara::core::Future<int> future[12];

    for (int i = 0; i < future_promise_count; i++) {
        promise[i].set_value(12);
        future[i] = promise[i].get_future();
    }

    // tests handle_future_error()
    auto result_future_0 = future[0].then([&](ara::core::Future<int> f) {
        f.wait();
        throw std::future_error(std::future_errc::future_already_retrieved);
        return f;
    });

    EXPECT_EQ(ara::core::future_errc::future_already_retrieved, result_future_0.GetResult().Error());

    // tests handle_execption()
    auto result_future_1 = future[1].then([&](ara::core::Future<int> f) {
        f.wait();
        throw std::invalid_argument("some std::exception");
        return f;
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_1.GetResult().Error());

    auto result_future_2 = future[2].then([&](ara::core::Future<int> f) {
        f.wait();
        throw std::future_error(std::future_errc::promise_already_satisfied);
        return ara::core::Result<int>::FromValue(17);
    });

    EXPECT_EQ(ara::core::future_errc::promise_already_satisfied, result_future_2.GetResult().Error());

    auto result_future_3 = future[3].then([&](ara::core::Future<int> f) {
        f.wait();
        throw std::invalid_argument("some std::exception");
        return ara::core::Result<int>::FromValue(17);
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_3.GetResult().Error());

    auto result_future_4 = future[4].then([&](ara::core::Future<int> f) {
        f.wait();
        throw std::future_error(std::future_errc::no_state);
        return 19;
    });

    EXPECT_EQ(ara::core::future_errc::no_state, result_future_4.GetResult().Error());

    auto result_future_5 = future[5].then([&](ara::core::Future<int> f) {
        f.wait();
        throw std::invalid_argument("some std::exception");
        return 19;
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_5.GetResult().Error());

    auto result_future_6 = future[6].then([&](ara::core::Future<int> f) {
        f.wait();
        throw std::future_error(std::future_errc::no_state);
    });

    EXPECT_EQ(ara::core::future_errc::no_state, result_future_6.GetResult().Error());

    auto result_future_7 = future[7].then([&](ara::core::Future<int> f) {
        f.wait();
        throw std::invalid_argument("some std::exception");
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_7.GetResult().Error());

    auto result_future_8 = future[8].then([&](ara::core::Future<int> f) {
        f.wait();
        ara::core::Promise<void> p;
        p.set_value();
        throw std::future_error(static_cast<std::future_errc>(12));
        return p.get_future();
    });

    EXPECT_EQ(ara::core::CoreErrc::kInvalidArgument, result_future_8.GetResult().Error());

    auto result_future_9 = future[9].then([&](ara::core::Future<int> f) {
        f.wait();
        ara::core::Promise<void> p;
        p.set_value();
        throw std::invalid_argument("some std::exception");
        return p.get_future();
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_9.GetResult().Error());

    auto result_future_10 = future[10].then([&](ara::core::Future<int> f) {
        f.wait();
        throw std::future_error(std::future_errc::broken_promise);
        return ara::core::Result<void>::FromValue();
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_10.GetResult().Error());

    auto result_future_11 = future[11].then([&](ara::core::Future<int> f) {
        f.wait();
        throw std::invalid_argument("some std::exception");
        return ara::core::Result<void>::FromValue();
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_11.GetResult().Error());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation is called by a void specialization of Future and returns a Future instance which contains an
///      | integer value.
///		 | then() will return a Future instance which holds an integer.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsFuture_WithFutureVoidIsNotReady) {
    std::string msg = "Where Am I?";

    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 30);

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        msg = "then() is executed";
        f.wait();
        ara::core::Promise<int> p_;
        ara::core::Future<int> f_ = p_.get_future();
        p_.set_value(12);
        return f_;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(12, result_future.get());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation throws a std::future_errc::no_state error.
///      | The continuation is called by a void specialization of Future and returns a Future instance which contains a
///      | future no_state error.
///		 | then() will return a Future instance which holds a future no_state error.
///
/// @endverbatim

TEST_F(AFutureVoidException, then_CallbackReturnsFuture_WithFutureHasException) {
    p1_instance.set_value();

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        ara::core::Promise<int> p_;
        ara::core::Future<int> f_ = p_.get_future();
        std::error_code err_code = std::make_error_code(std::future_errc::no_state);
        try {
#ifdef __QNX__
            throw std::future_error(err_code);
#else   // linux
            std::__throw_future_error(err_code.value());
#endif  // __QNX__
        } catch (std::exception& e) {
            try {
                p_.set_exception(std::current_exception());
            } catch (...) {
            }  // set_exception() may throw too
        }
        return f_;
    });

    result_future.wait();

    EXPECT_EQ(true, result_future.is_ready());
    EXPECT_EQ(true, result_future.valid());

    try {
        result_future.get();
    } catch (const ara::core::FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(no_state_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return a void specialization of Future instance.
///      | then() will return a void specialization of Future instance.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsFutureVoid_WithFutureVoidIsNotReady) {
    std::string msg = "Where Am I?";
    int result = 0;

    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 30);

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        msg = "then() is executed";
        result = 12;
        return f;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(12, result);

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when the continuation throws a future error.
///      | The continuation will return a void specialization of Future instance which contains a future error.
///      | then() will return a void specialization of Future instance which holds future error.
///
/// @endverbatim

TEST_F(AFutureVoidException, then_CallbackReturnsFutureVoid_WithFutureVoidHasException) {
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance), std::future_errc::no_state);
    t1.join();

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) { return f; });

    EXPECT_EQ(true, result_future.is_ready());
    EXPECT_EQ(true, result_future.valid());

    try {
        result_future.get();
    } catch (const ara::core::FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(no_state_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is ready.
///      | The continuation will return a Future instance which contains an integer value.
///      | then() will return a Future instance which holds an integer.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsFuture_WithFutureVoidIsReady) {
    std::string msg = "Where Am I?";

    p1_instance.set_value();

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        msg = "then() is executed";
        f.wait();
        ara::core::Promise<int> p_;
        ara::core::Future<int> f_ = p_.get_future();
        p_.set_value(12);
        return f_;
    });

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(12, result_future.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation throws a std::future_errc::broken_promise error.
///      | The continuation will return a void specialization of Future instance which contains a future broken_promise
///      | error.
///		 | then() will return a void specialization of Future instance which holds a future broken_promise error.
///
/// @endverbatim

TEST_F(AFutureVoidException, then_CallbackReturnsFutureVoid_WithBrokenPromiseException) {
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance),
                     std::future_errc::broken_promise);
    t1.join();

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) { return f; });

    EXPECT_EQ(true, result_future.is_ready());
    EXPECT_EQ(true, result_future.valid());

    try {
        result_future.get();
    } catch (const ara::core::FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(broken_promise_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation throws a std::future_errc::future_already_retrieved error.
///      | The continuation will return a void specialization of Future instance which contains a future
///      future_already_retrieved error. | then() will return a Future void specialization of instance which holds
///      future future_already_retrieved error.
///
/// @endverbatim

TEST_F(AFutureVoidException, then_CallbackReturnsFutureVoid_WithFutureAlreadyRetrievedException) {
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance),
                     std::future_errc::future_already_retrieved);
    t1.join();

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) { return f; });

    EXPECT_EQ(true, result_future.is_ready());
    EXPECT_EQ(true, result_future.valid());

    try {
        result_future.get();
    } catch (const ara::core::FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(future_already_retrieved_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of then() when continuation throws std::future_errc::promise_already_satisfied error.
///      | The continuation will return a void specialization of Future instance which contains a future
///      promise_already_satisfied error. | then() returns void specialization of Future instance which holds future
///      promise_already_satisfied error.
///
/// @endverbatim

TEST_F(AFutureVoidException, then_CallbackReturnsFutureVoid_WithPromiseAlreadySatisfiedException) {
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance),
                     std::future_errc::promise_already_satisfied);
    t1.join();

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) { return f; });

    EXPECT_EQ(true, result_future.is_ready());
    EXPECT_EQ(true, result_future.valid());

    try {
        result_future.get();
    } catch (const ara::core::FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(promise_already_satisfied_message, fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation throws a non-future error.
///      | The continuation will return a void specialization of Future instance which contains a future unknown_error.
///      | then() will return a void specialization of Future instance which holds future unknown_error.
///
/// @endverbatim

TEST_F(AFutureVoidException, then_CallbackReturnsFutureVoid_WithInvalidArgumentException) {
    std::error_code ec = std::make_error_code(std::errc::invalid_argument);
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance), ec);
    t1.join();

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) { return f; });

    EXPECT_EQ(true, result_future.is_ready());
    EXPECT_EQ(true, result_future.valid());

    try {
        result_future.get();
    } catch (const ara::core::Exception& e) {
        fut_exception_msg = e.what();
    }

    EXPECT_EQ(ec.message(), fut_exception_msg);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation returns an invalid future.
///      | then() will return a void specialization of Future instance which holds broken_promise error.
///
/// @endverbatim

TEST_F(AFutureVoidException, then_CallbackReturnsInValidFutureVoid) {
    ara::core::Promise<void> p1;
    auto f1 = p1.get_future();
    p1.set_value();

    auto result_future1 = f1.then([&](ara::core::Future<void> f) {
        f.wait();
        ara::core::Promise<int> p_;
        p_.set_value(1);
        auto f_ = p_.get_future();
        f_.get();
        return f_;
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future1.GetResult().Error());

    ara::core::Promise<void> p2;
    auto f2 = p2.get_future();
    p2.set_value();

    auto result_future2 = f2.then([&](ara::core::Future<void> f) {
        f.wait();
        ara::core::Promise<void> p_;
        p_.set_value();
        auto f_ = p_.get_future();
        f_.get();
        return f_;
    });
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return a Result instance which contains an integer value.
///      | then() will return a Future instance which holds an integer.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_callbackReturnsResult_WithFutureVoidIsNotReady) {
    std::string msg = "Where Am I?";

    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 30);
    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        ara::core::Result<int, ara::core::ErrorCode> r{8};
        msg = "then() is executed";
        return r;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(8, result_future.get());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return a Result instance which holds an ara::core::ErrorCode.
///      | then() will return a Future instance which holds Result's ara::core::ErrorCode.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsResult_WithResultHasError) {
    std::string msg = "Where Am I?";

    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 30);
    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        ara::core::Result<int, ara::core::ErrorCode> r{ara::core::ErrorCode(12, ara::core::GetCoreErrorDomain(), 76)};
        msg = "then() is executed";
        return r;
    });

    EXPECT_EQ("Where Am I?", msg);
    EXPECT_EQ(true, result_future.valid());

    auto r = result_future.GetResult();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(12, r.Error().Value());
    EXPECT_EQ(76, r.Error().SupportData());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return a void specialization of Result instance.
///      | then() will return a void specialization of Future instance.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsResultVoid_WithFutureIsNotReady) {
    std::string msg = "Where Am I?";
    int result = 0;

    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 30);
    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        ara::core::Result<void, ara::core::ErrorCode> r;
        msg = "then() is executed";
        result = 8;
        return r;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(8, result);

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return a void specialization of Result instance which holds an ara::core::ErrorCode.
///      | then() will return a void specialization of Future instance which holds Result's ara::core::ErrorCode.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsResultVoid_WithResultHasError) {
    std::string msg = "Where Am I?";
    int result = 0;

    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 30);
    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        ara::core::Result<void, ara::core::ErrorCode> r;
        ara::core::CoreErrc Errc(ara::core::CoreErrc::kInvalidArgument);
        r.EmplaceError(Errc);
        msg = "then() is executed";
        result = 8;
        return r;
    });

    EXPECT_EQ("Where Am I?", msg);

    auto r = result_future.GetResult();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(8, result);
    EXPECT_EQ(ara::core::CoreErrc::kInvalidArgument, r.Error());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is ready.
///      | The continuation will return a Result instance which contains an integer value.
///      | then() will return a Future instance which holds an integer.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsResult_WithFutureVoidIsReady) {
    std::string msg = "Where Am I?";

    p1_instance.set_value();

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        ara::core::Result<int, ara::core::ErrorCode> r{8};
        msg = "then() is executed";
        return r;
    });

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(8, result_future.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is ready.
///      | The continuation will return a Result instance which holds an ara::core::ErrorCode.
///      | then() will return a Future instance which holds Result's ara::core::ErrorCode.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsResultError_WithFutureVoidIsReady) {
    std::string msg = "Where Am I?";

    p1_instance.set_value();

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        ara::core::Result<int, ara::core::ErrorCode> r{ara::core::ErrorCode(12, ara::core::GetCoreErrorDomain(), 76)};
        msg = "then() is executed";
        return r;
    });

    EXPECT_EQ(true, result_future.valid());

    auto r = result_future.GetResult();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(12, r.Error().Value());
    EXPECT_EQ(76, r.Error().SupportData());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return an integer value.
///      | then() will return a Future instance which holds an integer.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsInteger_WithFutureVoidIsNotReady) {
    std::string msg = "Where Am I?";

    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 30);
    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        msg = "then() is executed";
        return 8;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(8, result_future.get());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is ready.
///      | The continuation will return an integer value.
///      | then() will return a Future instance which holds an integer.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsInteger_WithFutureVoidIsReady) {
    std::string msg = "Where Am I?";

    p1_instance.set_value();

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        msg = "then() is executed";
        return 8;
    });

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(8, result_future.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return an std::string.
///      | then() will return a Future instance which holds an string.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsString) {
    ara::core::Promise<void> p;
    ara::core::Future<void> f = p.get_future();

    std::string msg = "Where Am I?";
    std::string value = "some random string";

    t1 = std::thread([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        p.set_value();
    });

    auto result_future = f.then([&](ara::core::Future<void> f_) {
        f_.wait();
        msg = "then() is executed";
        value = "Hello World!";
        return value;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ("Hello World!", result_future.get());

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is not ready.
///      | The continuation will return nothing - void.
///      | then() will return a void specialization of Future instance.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsNothing_WithFutureVoidIsNotReady) {
    std::string msg = "Where Am I?";
    int result = 0;

    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 30);
    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        msg = "then() is executed";
        result = 8;
    });

    EXPECT_EQ("Where Am I?", msg);

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(8, result);

    t1.join();
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that continuation passed to then() is executed and doesn't block when Future is ready.
///      | The continuation will return nothing - void.
///      | then() will return a void specialization of Future instance.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsNothing_WithFutureVoidIsReady) {
    std::string msg = "Where Am I?";
    int result = 0;

    p1_instance.set_value();
    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        msg = "then() is executed";
        result = 8;
    });

    result_future.wait();

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(8, result);
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when called immediately by another then() method.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsInteger_WithChainOfThenExecutions) {
    std::string msg = "Where Am I?";

    p1_instance.set_value();

    auto result_future = f1_instance
                             .then([&](ara::core::Future<void> f) {
                                 f.wait();
                                 msg = "then() is executed 1 time";
                                 return 8;
                             })
                             .then([&](ara::core::Future<int> f) {
                                 std::this_thread::sleep_for(std::chrono::milliseconds(10));
                                 msg = "then() is executed 2 times";
                                 return f.get() + 8;
                             })
                             .then([&](ara::core::Future<int> f) {
                                 msg = "then() is executed 3 times";
                                 return f.get() + 8;
                             });

    result_future.wait();

    EXPECT_EQ("then() is executed 3 times", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(24, result_future.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when Promise is satisfied by SetError().
///      | The continuation is called by void specialization of Future instance and returns a void specialization of
///      Future instance which contains error code set by corresponding Promise.SetError()
///      | then() will return a Future instance which holds errorcode set by Promise.SetError().
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsFutureVoid_WithFutureVoidHasError) {
    p1_instance.SetError(ara::core::CoreErrc::kInvalidMetaModelPath);

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) { return f; });

    EXPECT_EQ(ara::core::CoreErrc::kInvalidMetaModelPath, result_future.GetResult().Error());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation throws an exception
///      | then() will return a void specialization of Future instance which holds the exceptional result.
///
/// @endverbatim

TEST_F(AFutureVoidException, then_CallbackThrowsException) {
    const int future_promise_count = 12;
    ara::core::Promise<void> promise[12];
    ara::core::Future<void> future[12];

    for (int i = 0; i < future_promise_count; i++) {
        promise[i].set_value();
        future[i] = promise[i].get_future();
    }

    // tests handle_future_error()
    auto result_future_0 = future[0].then([&](ara::core::Future<void> f) {
        f.wait();
        throw std::future_error(std::future_errc::future_already_retrieved);
        return f;
    });

    EXPECT_EQ(ara::core::future_errc::future_already_retrieved, result_future_0.GetResult().Error());

    // tests handle_execption()
    auto result_future_1 = future[1].then([&](ara::core::Future<void> f) {
        f.wait();
        throw std::invalid_argument("some std::exception");
        return f;
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_1.GetResult().Error());

    auto result_future_2 = future[2].then([&](ara::core::Future<void> f) {
        f.wait();
        throw std::future_error(std::future_errc::promise_already_satisfied);
        return ara::core::Result<int>::FromValue(17);
    });

    EXPECT_EQ(ara::core::future_errc::promise_already_satisfied, result_future_2.GetResult().Error());

    auto result_future_3 = future[3].then([&](ara::core::Future<void> f) {
        f.wait();
        throw std::invalid_argument("some std::exception");
        return ara::core::Result<int>::FromValue(17);
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_3.GetResult().Error());

    auto result_future_4 = future[4].then([&](ara::core::Future<void> f) {
        f.wait();
        throw std::future_error(std::future_errc::no_state);
        return 19;
    });

    EXPECT_EQ(ara::core::future_errc::no_state, result_future_4.GetResult().Error());

    auto result_future_5 = future[5].then([&](ara::core::Future<void> f) {
        f.wait();
        throw std::invalid_argument("some std::exception");
        return 19;
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_5.GetResult().Error());

    auto result_future_6 = future[6].then([&](ara::core::Future<void> f) {
        f.wait();
        throw std::future_error(std::future_errc::no_state);
    });

    EXPECT_EQ(ara::core::future_errc::no_state, result_future_6.GetResult().Error());

    auto result_future_7 = future[7].then([&](ara::core::Future<void> f) {
        f.wait();
        throw std::invalid_argument("some std::exception");
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_7.GetResult().Error());

    auto result_future_8 = future[8].then([&](ara::core::Future<void> f) {
        f.wait();
        ara::core::Promise<int> p;
        p.set_value(12);
        throw std::future_error(static_cast<std::future_errc>(12));
        return p.get_future();
    });

    EXPECT_EQ(ara::core::CoreErrc::kInvalidArgument, result_future_8.GetResult().Error());

    auto result_future_9 = future[9].then([&](ara::core::Future<void> f) {
        f.wait();
        ara::core::Promise<int> p;
        p.set_value(12);
        throw std::invalid_argument("some std::exception");
        return p.get_future();
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_9.GetResult().Error());

    auto result_future_10 = future[10].then([&](ara::core::Future<void> f) {
        f.wait();
        throw std::future_error(std::future_errc::broken_promise);
        return ara::core::Result<void>::FromValue();
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_10.GetResult().Error());

    auto result_future_11 = future[11].then([&](ara::core::Future<void> f) {
        f.wait();
        throw std::invalid_argument("some std::exception");
        return ara::core::Result<void>::FromValue();
    });

    EXPECT_EQ(ara::core::future_errc::broken_promise, result_future_11.GetResult().Error());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the copy assignment operator of void specialized Future is disabled.
///
/// @endverbatim

TEST_F(AFuturePromise, FutureVoid_CopyAssignmentForbidden) {
    EXPECT_FALSE((std::is_copy_assignable<ara::core::Future<void, ara::core::ErrorCode>>::value));
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation returns a future which is not ready (unset future)
///      | The calling future is ready and then() will return an unset Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsUnsetFuture_WithFutureIsReady) {
    std::string msg = "Where Am I?";

    p1_instance.set_value(12);

    ara::core::Promise<std::string> outer_promise;
    auto lambda_returns_future = [&]() {
        ara::core::Promise<std::string> promise;
        ara::core::Future<std::string> future = promise.get_future();
        outer_promise = std::move(promise);
        return future;
    };

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        f.wait();
        msg = "then() is executed";
        return lambda_returns_future();
    });

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(false, result_future.is_ready());

    outer_promise.set_value("hello world!");
    EXPECT_EQ("hello world!", result_future.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation returns a future which is not ready (unset future)
///      | The calling future is not ready and then() will return an unset Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsUnsetFuture_WithFutureIsNotReady) {
    std::string msg = "Where Am I?";

    ara::core::Promise<int> outer_promise;
    auto lambda_returns_future = [&]() {
        ara::core::Promise<int> promise;
        ara::core::Future<int> future = promise.get_future();
        outer_promise = std::move(promise);
        return future;
    };

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        f.wait();
        msg = "then() is executed";
        return lambda_returns_future();
    });

    EXPECT_EQ("Where Am I?", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(false, result_future.is_ready());

    p1_instance.set_value(12);
    EXPECT_EQ("then() is executed", msg);

    outer_promise.set_value(17);
    EXPECT_EQ(17, result_future.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation returns a void specialization of
///      | future which is not ready (unset future).
///		 | The calling future is ready and then()
///      | will return a void specialization of an unset Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsUnsetFutureVoid_WithFutureIsReady) {
    std::string msg = "Where Am I?";

    p1_instance.set_value(12);

    ara::core::Promise<void> outer_promise;
    auto lambda_returns_future = [&]() {
        ara::core::Promise<void> promise;
        ara::core::Future<void> future = promise.get_future();
        outer_promise = std::move(promise);
        return future;
    };

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        f.wait();
        msg = "then() is executed";
        return lambda_returns_future();
    });

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(false, result_future.is_ready());

    outer_promise.set_value();
    EXPECT_EQ(true, result_future.is_ready());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation returns a void specialization of
///      | future which is not ready (unset future).
///		 | The calling future is not ready and then()
///      | will return a void specialization of an unset Future instance.
///
/// @endverbatim

TEST_F(AFuturePromise, then_CallbackReturnsUnsetFutureVoid_WithFutureIsNotReady) {
    std::string msg = "Where Am I?";

    ara::core::Promise<void> outer_promise;
    auto lambda_returns_future = [&]() {
        ara::core::Promise<void> promise;
        ara::core::Future<void> future = promise.get_future();
        outer_promise = std::move(promise);
        return future;
    };

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) {
        f.wait();
        msg = "then() is executed";
        return lambda_returns_future();
    });

    EXPECT_EQ("Where Am I?", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(false, result_future.is_ready());

    p1_instance.set_value(12);
    EXPECT_EQ("then() is executed", msg);

    outer_promise.set_value();
    EXPECT_EQ(true, result_future.is_ready());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation returns a future which is not ready (unset future)
///      | The calling future is ready and then() will return an unset Future instance.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsUnsetFuture_WithFutureVoidIsReady) {
    std::string msg = "Where Am I?";

    p1_instance.set_value();

    ara::core::Promise<int> outer_promise;
    auto lambda_returns_future = [&]() {
        ara::core::Promise<int> promise;
        ara::core::Future<int> future = promise.get_future();
        outer_promise = std::move(promise);
        return future;
    };

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        msg = "then() is executed";
        return lambda_returns_future();
    });

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(false, result_future.is_ready());

    outer_promise.set_value(17);
    EXPECT_EQ(17, result_future.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation returns a future which is not ready (unset future)
///      | The calling future is not ready and then() will return an unset Future instance.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsUnsetFuture_WithFutureVoidIsNotReady) {
    std::string msg = "Where Am I?";

    ara::core::Promise<int> outer_promise;
    auto lambda_returns_future = [&]() {
        ara::core::Promise<int> promise;
        ara::core::Future<int> future = promise.get_future();
        outer_promise = std::move(promise);
        return future;
    };

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        msg = "then() is executed";
        return lambda_returns_future();
    });

    EXPECT_EQ("Where Am I?", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(false, result_future.is_ready());

    p1_instance.set_value();
    EXPECT_EQ("then() is executed", msg);

    outer_promise.set_value(17);
    EXPECT_EQ(17, result_future.get());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation returns a void specialization of
///      | future which is not ready (unset future).
///		 | The calling future is ready and then()
///      | will return a void specialization of an unset Future instance.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsUnsetFutureVoid_WithFutureVoidIsReady) {
    std::string msg = "Where Am I?";

    p1_instance.set_value();

    ara::core::Promise<void> outer_promise;
    auto lambda_returns_future = [&]() {
        ara::core::Promise<void> promise;
        ara::core::Future<void> future = promise.get_future();
        outer_promise = std::move(promise);
        return future;
    };

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        msg = "then() is executed";
        return lambda_returns_future();
    });

    EXPECT_EQ("then() is executed", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(false, result_future.is_ready());

    outer_promise.set_value();
    EXPECT_EQ(true, result_future.is_ready());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() when continuation returns a void specialization of
///		 | future which is not ready (unset future).
///		 | The calling future is ready and then()
///      | will return a void specialization of an unset Future instance.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_CallbackReturnsUnsetFutureVoid_WithFutureVoidIsNotReady) {
    std::string msg = "Where Am I?";

    ara::core::Promise<void> outer_promise;
    auto lambda_returns_future = [&]() {
        ara::core::Promise<void> promise;
        ara::core::Future<void> future = promise.get_future();
        outer_promise = std::move(promise);
        return future;
    };

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) {
        f.wait();
        msg = "then() is executed";
        return lambda_returns_future();
    });

    EXPECT_EQ("Where Am I?", msg);
    EXPECT_EQ(true, result_future.valid());
    EXPECT_EQ(false, result_future.is_ready());

    p1_instance.set_value();
    EXPECT_EQ("then() is executed", msg);

    outer_promise.set_value();
    EXPECT_EQ(true, result_future.is_ready());
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that then() calls Abort when accessed with invalid future.
///
/// @endverbatim

TEST_F(AFuturePromise, then_WithInvalidFuture) {
    ara::core::Future<int> invalid_future;
    int value = 12;

    EXPECT_DEATH({ invalid_future.then([&](ara::core::Future<int> f) { return f; }); }, "accessed with invalid Future");

    EXPECT_DEATH(
        {
            invalid_future.then([&](ara::core::Future<int> f) {
                f.wait();
                value = 1;
            });
        },
        "accessed with invalid Future");

    EXPECT_DEATH(
        {
            invalid_future.then([&](ara::core::Future<int> f) {
                (void)f;
                return value;
            });
        },
        "accessed with invalid Future");

    EXPECT_DEATH(
        {
            invalid_future.then([&](ara::core::Future<int> f) {
                (void)f;
                return ara::core::Result<int>::FromValue(value);
            });
        },
        "accessed with invalid Future");
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that then() calls Abort when accessed with invalid future.
///
/// @endverbatim

TEST_F(AFuturePromiseVoid, then_WithInvalidFuture) {
    ara::core::Future<void> invalid_future;
    int value = 12;

    EXPECT_DEATH({ invalid_future.then([&](ara::core::Future<void> f) { return f; }); },
                 "accessed with invalid Future");

    EXPECT_DEATH(
        {
            invalid_future.then([&](ara::core::Future<void> f) {
                f.wait();
                value = 1;
            });
        },
        "accessed with invalid Future");

    EXPECT_DEATH(
        {
            invalid_future.then([&](ara::core::Future<void> f) {
                (void)f;
                return value;
            });
        },
        "accessed with invalid Future");

    EXPECT_DEATH(
        {
            invalid_future.then([&](ara::core::Future<void> f) {
                (void)f;
                return ara::core::Result<int>::FromValue(value);
            });
        },
        "accessed with invalid Future");
}

static constexpr bool ENABLE_OUT = false;
class DebugStream {};

template <typename T>
DebugStream& operator<<(DebugStream& ds, T value) {
    if (ENABLE_OUT) {
        std::cout << value;
    }
    return ds;
}

class FutureConcurrency : public ::testing::Test {
   public:
    ~FutureConcurrency() {
        if (thread) {
            thread->join();
        }
    }

    void RunTestWithoutContinuationSingleThreaded() {
        db << "RunTestWithoutContinuationSingleThreaded...\n";
        first_promise_ptr = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr;
        auto future = first_promise.get_future();
        first_promise.set_value(42);

        db << "Checking for readiness & value...\n";
        auto status = future.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db << "Getting result...\n";
            EXPECT_EQ(future.GetResult().Value(), 42);
        }
    }

    void RunTestWithoutContinuation() {
        db << "RunTestWithoutContinuation...\n";
        first_promise_ptr = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr;
        auto future = first_promise.get_future();

        thread = std::make_unique<std::thread>([&]() {
            db << "Setting promise...\n";
            first_promise.set_value(42);
        });

        db << "Checking for readiness & value...\n";
        auto status = future.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db << "Getting result...\n";
            EXPECT_EQ(future.GetResult().Value(), 42);
        }
        thread->join();
        thread.reset();
    }

    void RunTest() {
        db << "RunTest...\n";
        first_promise_ptr = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr;
        auto future = first_promise.get_future();

        thread = std::make_unique<std::thread>([&]() {
            db << "Setting promise...\n";
            first_promise.set_value(42);
        });

        db << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db << "In continuation...\n";
            return future.GetResult();
        });

        db << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread->join();
        thread.reset();
    }

    void RunTestPromiseOnStack() {
        db << "RunTestPromiseOnStack...\n";
        ara::core::Promise<int> first_promise;
        auto future = first_promise.get_future();

        thread = std::make_unique<std::thread>([&]() {
            db << "Setting promise...\n";
            first_promise.set_value(42);
        });

        db << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db << "In continuation...\n";
            return future.GetResult();
        });

        db << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread->join();
        thread.reset();
    }

    void RunTestDeleteAfterSetValue() {
        db << "RunTestDeleteAfterSetValue...\n";
        first_promise_ptr = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr;
        auto future = first_promise.get_future();

        thread = std::make_unique<std::thread>([&]() {
            db << "Setting promise...\n";
            first_promise.set_value(42);
            first_promise_ptr.reset();
        });

        db << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db << "In continuation...\n";
            return future.GetResult();
        });

        db << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread->join();
        thread.reset();
    }

    void RunTestDeleteAfterSetValueGetInContinuation() {
        db << "RunTestDeleteAfterSetValueGetInContinuation...\n";
        first_promise_ptr = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr;
        auto future = first_promise.get_future();

        thread = std::make_unique<std::thread>([&]() {
            db << "Setting promise...\n";
            first_promise.set_value(42);
            first_promise_ptr.reset();
        });

        db << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db << "In continuation...\n";
            return future.get();
        });

        db << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread->join();
        thread.reset();
    }

    void RunTestWithMoveConstructor() {
        db << "RunTestWithMoveConstructor...\n";
        first_promise_ptr = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr;
        auto future = first_promise.get_future();

        thread = std::make_unique<std::thread>([&]() {
            db << "Setting promise...\n";
            ara::core::Promise<int> second_promise{std::move(first_promise)};
            second_promise.set_value(42);
        });

        db << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db << "In continuation...\n";
            return future.GetResult();
        });

        db << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread->join();
        thread.reset();
    }

    void RunTestWithMoveConstructorWithoutContinuation() {
        db << "RunTestWithMoveConstructorWithoutContinuation...\n";
        first_promise_ptr = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr;
        auto future = first_promise.get_future();

        thread = std::make_unique<std::thread>([&]() {
            db << "Setting promise...\n";
            ara::core::Promise<int> second_promise{std::move(first_promise)};
            second_promise.set_value(42);
        });

        db << "Checking for readiness & value...\n";
        auto status = future.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db << "Getting result...\n";
            EXPECT_EQ(future.GetResult().Value(), 42);
        }
        thread->join();
        thread.reset();
    }

    void RunTestWithMoveAssignment() {
        db << "RunTestWithMoveAssignment...\n";
        first_promise_ptr = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr;
        auto future = first_promise.get_future();

        thread = std::make_unique<std::thread>([&]() {
            db << "Setting promise...\n";
            ara::core::Promise<int> second_promise = std::move(first_promise);
            second_promise.set_value(42);
        });

        db << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db << "In continuation...\n";
            return future.GetResult();
        });

        db << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread->join();
        thread.reset();
    }

    void RunTestCallbackReturnsFuture() {
        db << "RunTest...\n";
        first_promise_ptr = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr;
        auto future = first_promise.get_future();

        thread = std::make_unique<std::thread>([&]() {
            db << "Setting promise...\n";
            first_promise.set_value(42);
        });

        db << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db << "In continuation...\n";
            return future;
        });

        db << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread->join();
        thread.reset();
    }

    std::unique_ptr<std::thread> thread;
    std::unique_ptr<ara::core::Promise<int>> first_promise_ptr;

    const size_t iterations = 50000;
    DebugStream db;
};

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Future without any continuation set in
///      | single threaded context.
///
/// @endverbatim

TEST_F(FutureConcurrency, RunTestWithoutContinuationSingleThreaded) {
    for (size_t i = 0; i < iterations; i++) {
        db << "Iteration " << i << ":\n";
        RunTestWithoutContinuationSingleThreaded();
    }
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Future without any continuation set in
///      | multi threaded context.
///
/// @endverbatim

TEST_F(FutureConcurrency, RunTestWithoutContinuation) {
    for (size_t i = 0; i < iterations; i++) {
        db << "Iteration " << i << ":\n";
        RunTestWithoutContinuation();
    }
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() in multithreaded context.
///
/// @endverbatim

TEST_F(FutureConcurrency, then_RunTest) {
    for (size_t i = 0; i < iterations; i++) {
        db << "Iteration " << i << ":\n";
        RunTest();
    }
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Future.then() in multithreaded context
///      | when corresponding Promise created on stack
///
/// @endverbatim

TEST_F(FutureConcurrency, then_RunTestPromiseOnStack) {
    for (size_t i = 0; i < iterations; i++) {
        db << "Iteration " << i << ":\n";
        RunTestPromiseOnStack();
    }
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Future.then() in multithreaded context
///      | when Promise is deleted after its Future is satisfied
///
/// @endverbatim

TEST_F(FutureConcurrency, then_RunTestDeleteAfterSetValue) {
    for (size_t i = 0; i < iterations; i++) {
        db << "Iteration " << i << ":\n";
        RunTestDeleteAfterSetValue();
    }
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Future.then() in multithreaded context
///      | with Promise is deleted after its Future is satisfied
///      | and with get() is called inside the continuation passed to then()
///
/// @endverbatim

TEST_F(FutureConcurrency, then_RunTestDeleteAfterSetValueGetInContinuation) {
    for (size_t i = 0; i < iterations; i++) {
        db << "Iteration " << i << ":\n";
        RunTestDeleteAfterSetValueGetInContinuation();
    }
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Future.then() in multithreaded context
///      | with Promise is moved before Future is satisfied.
///
/// @endverbatim

TEST_F(FutureConcurrency, then_RunTestWithMoveConstructor) {
    for (size_t i = 0; i < iterations; i++) {
        db << "Iteration " << i << ":\n";
        RunTestWithMoveConstructor();
    }
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of Future in multithreaded context
///      | with Promise is moved before Future is satisfied.
///
/// @endverbatim

TEST_F(FutureConcurrency, RunTestWithMoveConstructorWithoutContinuation) {
    for (size_t i = 0; i < iterations; i++) {
        db << "Iteration " << i << ":\n";
        RunTestWithMoveConstructorWithoutContinuation();
    }
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() in multithreaded context
///      | with Promise is moved before Future is satisfied.
///
/// @endverbatim

TEST_F(FutureConcurrency, then_RunTestWithMoveAssignment) {
    for (size_t i = 0; i < iterations; i++) {
        db << "Iteration " << i << ":\n";
        RunTestWithMoveAssignment();
    }
}

/// @addtogroup Future_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of then() in multithreaded context
///      | with callback returning another valid future.
///
/// @endverbatim

TEST_F(FutureConcurrency, then_RunTestCallbackReturnsFuture) {
    for (size_t i = 0; i < iterations; i++) {
        db << "Iteration " << i << ":\n";
        RunTestCallbackReturnsFuture();
    }
}
