//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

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

#define private public
#include "ara/core/future.h"
#include "ara/core/internal/state.h"
#include "ara/core/promise.h"
#undef private

using namespace ::testing;

const char* broken_promise_message = "broken promise";
const char* future_already_retrieved_message = "future already retrieved";
const char* promise_already_satisfied_message = "promise already satisfied";
const char* no_state_message = "no state associated with this future";

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

/// @brief Unit/Component/Binary Tests of Future class
///
/// @page FutureUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: AFuturePromise
///     :id: TS_UT_TS_CT_TS_BT_FUTURE
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_FUTURE
///     :tests: SWS_CORE_00412, SWS_CORE_00361, SWS_CORE_00321, SWS_CORE_00322, SWS_CORE_00323, SWS_CORE_00334, SWS_CORE_00335, SWS_CORE_00333, SWS_CORE_06221, SWS_CORE_06222, SWS_CORE_06223, SWS_CORE_06234,
///             SWS_CORE_06233, SWS_CORE_00325, SWS_CORE_06225, SWS_CORE_00328, SWS_CORE_06228, SWS_CORE_00329, SWS_CORE_06229, SWS_CORE_00330, SWS_CORE_06230, SWS_CORE_00327, SWS_CORE_06227, SWS_CORE_00332,
///             SWS_CORE_06232, SWS_CORE_00326, SWS_CORE_06226, SWS_CORE_00336, SWS_CORE_06236, SWS_CORE_00331, SWS_CORE_06231, SWS_CORE_06235, SWS_CORE_10800, SC_ARA_CORE_CONCURRENCY, SC_ARA_CORE_ERROR_HANDLING,
///             SB_CORETYPES, PUB_CORE_FUTURE_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary, test_fault_inj
///
///      **Test Goal:**
///
///          Verify the behaviour of the Future data-type implementation. The following functionalities are tested:
///
///          - All public interfaces/class-methods of the Future type
///          - The internal data members of the class, together with all permutations of their state
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: FutureUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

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

namespace core_future_ut {

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a FutureException object is written into output stream.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator<<(std::ostream& out, FutureException const& ex)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, Overload_Operator)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00412`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================        
///   1       Create a FutureException object with ErrorCode
///           equal to 42 value.
///
///   2       Write the FutureException into a ostringstream     Stores the FutureException into a string buffer.
///           variable.                                           
///
///   3       Compare the content of ostringstream variable      Compares content of string buffer with     
///           with the expected description of error code 42.    "FutureException: Core:41:42 (Unknown error)" and
///                                                              it finds that are equal.                                         
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, Overload_Operator) {
    std::ostringstream promise_stream;
    auto ec = ara::core::ErrorCode(41, ara::core::GetCoreErrorDomain(), 42);
    auto fe = ara::core::FutureException(ec);

    promise_stream << fe;
    std::string test_str = "FutureException: Core:41:42 (Unknown error)";
    std::string name = promise_stream.str();

    EXPECT_EQ(test_str, name);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the values of ``ara::core::future_status`` enumeration.
///
/// *Enum under Test:*
///
/// .. doxygenenum:: ara::core::future_status
///   :project: ara-core
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, enumTest)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00361`
///
/// ========= ================================================== ==========================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==========================        
///   1       Execute static_cast of kReady Future               kReady is equal to 1.
///           Status enum and compare it with 1.
///
///   2       Execute static_cast of kTimeout
///           Future Status enum and compare it with 2.          kTimeout is equal to 2.
/// ========= ================================================== ==========================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, enumTest) {
    ASSERT_EQ(1, static_cast<int>(ara::core::future_status::kReady));
    ASSERT_EQ(2, static_cast<int>(ara::core::future_status::kTimeout));
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the basic operations on default constructed Future instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::Future()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, DefaultCtor)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00322`
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================        
///   1       Create f Future instance from default              Valid() returns FALSE, because f is    
///           constructor. Check if f Future has                 not referring to a share state 
///           a shared state with valid().                       of Promise.     
///
///   2       Create f2 Future instance from f Future            Move resources from f to f2 constructor. 
///           instance. Check if f2 Future has                   Valid() returns FALSE, because f2 is 
///           a shared state with valid().                       not referring to a share state of Promise.
/// ========= ================================================== ==================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, DefaultCtor) {
    ara::core::Future<int> f;
    EXPECT_EQ(false, f.valid());

    ara::core::Future<int> f2{std::move(f)};
    EXPECT_EQ(false, f2.valid());
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behaviour of shared state constructed Future instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::Future(std::future<R>&& delegate_future, std::shared_ptr<internal::State<T, E>> extra_state)            
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, SharedStateCtor)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00334`
///
/// ========= ================================================= ==================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= ==================================================
///   1       Create p2 Promise object.                         22 value is stored on p2 Promise shared
///           p2 Promise sets 22 value to its state             state and state is turned to ready.
///           with set_value().
///
///   2       p2 Promise calls get_future() in order to         get_future() returns a Future object that
///           return a Future object.                           is associated to p2 Promise's shared state.
///                                                             This is assigned to f2 Future.
///
///   3       Check if f2 Future is referring to a shared       valid() returns TRUE, because f2 is referring
///           state by calling valid().                         to the shared state of Promise. (Step 4)
///
///   4       Check if f2 is associated to a shared state       get() returns "22" value, because p2 Promise set
///           where its value is equal to "22" value            "22" value to its shared state and the state is
///           using get().                                      changed to ready. p2 promise shared state is
///                                                             associated with f2 Future.  (Step 3 & 4)
/// ========= ================================================= ==================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, SharedStateCtor) {
    ara::core::Promise<int> p2;
    p2.set_value(22);
    ara::core::Future<int> f2{p2.get_future()};

    EXPECT_EQ(true, f2.valid());
    EXPECT_EQ(22, f2.get());
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the basic operations on move constructed Future instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::Future(Future &&other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, MoveCtor)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00323`
///
/// ========= ================================================= ===================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= ===================================================
///   1       Create p Promise object.                          "move" value is stored on p Promise shared state
///           p Promise sets "move" value to its state          and state is turned to ready.
///           with set_value().
///   2       p Promise calls get_future() in order to          get_future() returns a Future object that
///           return a f Future object.                         is associated to p Promise's shared state.
///                                                             This is assigned to f Future.
///   3       Check if f Future is referring to a shared        valid() returns TRUE, because f is referring
///           state by calling valid().                         to the share state of p Promise. (Step 2)
///   4       Create f2 Future instance from f Future           Move resources from f to f2 constructor.
///           instance by calling std::move().
///   5       Check if f Future is referring to a shared        valid() returns FALSE, because f is not referring
///           state by calling valid().                         to a shared state of p Promise. Moved its
///                                                             resources to f2. (Step 1, 2 & 4)
///   6       Check if f2 Future is referring to a shared       valid() returns TRUE, because f2 is referring
///           state by calling valid().                         to a share state of Promise. (Step 1, 2 & 4)
///   7       Check if f2 is associated to a shared state       get() returns "move" value, because p Promise
///           where its value is equal to "move" value          set "move" value to its shared state and
///           using get().                                      the state is turned to ready. p promise shared
///                                                             state is associated to f2 Future. (Steps 1, 2 & 4)
/// ========= ================================================= ===================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the copy constructor of Future class is disabled.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::Future(Future const&) = delete
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, CopyCtor)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00334`
///
/// ========= ================================================= ===================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= ===================================================
///   1       Check if the future of type int is a copy         The Future of type int is not copy constructible,
///           constructible or not using is_copy_constructible  as copy constructor is disabled for future class
///           type-trait check.                                 and is_copy_constructible type-trait check returns
///                                                             false.
/// ========= ================================================= ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, CopyCtor) {
    EXPECT_FALSE(std::is_copy_constructible<ara::core::Future<int>>::value);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the Copy Assignment operator of Future class is disabled.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::operator=(Future const&)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, CopyAssignmentOperator)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00335`
///
/// ========= ================================================= ===================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= ===================================================
///   1       Check if the future of type int is copy           The Future of type int  is not copy assignable, as
///           assignable or not using is_copy_assignable()      copy assignment operator is disabled for future
///           type trait check.                                 class and is_copy_assignable type trait check
///                                                             returns false.
/// ========= ================================================= ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, CopyAssignmentOperator) {
    EXPECT_FALSE(std::is_copy_assignable<ara::core::Future<int>>::value);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of Future class Destructor.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::~Future()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, destructor_ReleaseSharedState)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00333`
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the basic operations on default-constructed void-specialized Future instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::Future()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, CtorV)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_06222`
///
/// ========= ================================================= ===================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= ===================================================
///   1       Define fVoid Future object.
///           Check if fVoid Future is referring to a shared    valid() returns FALSE, because fVoid is not
///           state by calling valid().                         referring to a shared state of a Promise.
///   2       Define pError Promise object.                     empty value is stored in the shared state of
///           Store empty value in the shared state of          pError Promise and makes the state ready.
///           pError Promise by using set_value().
///   3       pError Promise calls get_future() in order to     get_future() returns a Future object that
///           return fError Future object.                      is associated to pError Promise's shared state.
///                                                             This is assigned to fError Future.
///   4       Check if fError Future is referring               valid() returns TRUE, because fError is referring
///           to a shared state by calling valid().             to the shared state of pError Promise. (Step 2 & 3)
/// ========= ================================================= ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, CtorV) {
    ara::core::Future<void, ara::core::ErrorCode> fVoid;
    EXPECT_EQ(false, fVoid.valid());

    ara::core::Promise<void, ara::core::ErrorCode> pError;
    pError.set_value();
    ara::core::Future<void, ara::core::ErrorCode> fError{pError.get_future()};

    EXPECT_EQ(true, fError.valid());
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the basic operations on move-constructed void-specialized Future instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::Future(Future &&other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, MoveCtorV)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_06223`
//
/// ========= ================================================= =============================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =============================================        
///   1       Define fVoid Future object.
///
///   2       Define fVoid2 Future object                       Move resources from fVoid2 to fVoid Future  
///           by calling std::move().                           object.
///
///   3       Check if fVoid2 Future is referring               valid() returns FALSE, because fVoid is not                                             
///           to a shared state by calling valid().             referring to the shared state of a Promise.
/// ========= ================================================= =============================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, MoveCtorV) {
    EXPECT_TRUE((std::is_move_constructible<ara::core::Future<void, ara::core::ErrorCode>>::value));
    ara::core::Future<void, ara::core::ErrorCode> fVoid;
    ara::core::Future<void, ara::core::ErrorCode> fVoid2(std::move(fVoid));
    EXPECT_EQ(false, fVoid2.valid());
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the copy constructor of void-specialized Future is disabled using std::is_copy_constructible type trait check.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::Future(Future const& other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, CopyCtorV)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_06234`
///
/// ========= ================================================= ===================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= ===================================================
///   1       Check if the future of type void is copy          The Future of type void is not copy constructible,
///           constructible or not using is_copy_constructible  as copy constructor is disabled for future class
///           type-trait check.                                 and is_copy_constructible type-trait check returns
///                                                             false.
/// ========= ================================================= ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, CopyCtorV) {
    EXPECT_FALSE((std::is_copy_constructible<ara::core::Future<void, ara::core::ErrorCode>>::value));
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of void-specialized Future class Destructor.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::~Future()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, destructor_ReleaseSharedState_ForVoidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_06233`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================        
///   1       Define a Promise pointer with new operator.
///   2       Promise pointer calls get_future() in order to    get_future() returns a Future object that
///           return a Future object.                           is associated to the Promise's shared state.
///                                                             This is assigned to "future" Future.
///   3       Check if "future" Future is referring to          valid() returns TRUE, because "future" Future is
///           a shared state by calling valid().                referring to a shared state of a Promise. (Step 2)
///   4       Store empty value in the shared state of          empty value is stored in the shared state of
///           Promise pointer by using set_value().             Promise and the state is turned to Ready.
///   5       Delete the Promise pointer.                       Shared state of Promise pointer is maintained after
///                                                             the Promise is destroyed, because it is was
///                                                             turned to Ready.
///   6       Check if "future" Future is referring             valid() returns TRUE, because "future" is referring
///           to a shared state by calling valid().             to a shared state. (Steps 2 & 4)
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of Future class's move assignment operator.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::operator=(Future &&other)
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, FutureMoveAssignment)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_00325`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================        
///   1       Store "10" value in the shared state of           "10" value is stored in the shared state of
///           p1 Promise instance by using set_value().         Promise and the state is turned to Ready.
///   2       Define f Future object from f1_instance           f1_instance is referring to p1 Promise shared state.
///           by calling std::move().                           Resources are moved from f1_instance to f Future.
///   3       Check if f is associated to a shared state        get() returns "10" value, because p1 Promise
///           where its value is equal to "10" value            set "10" value to its shared state and the state
///           using get().                                      is turned to Ready. p1 promise shared state is
///                                                             associated with f Future. (Step 1 & 2)
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, FutureMoveAssignment) {
    p1_instance.set_value(10);

    ara::core::Future<int> f;
    f = std::move(f1_instance);
    f = std::move(f);  // this line is added to fulfill coverage requirements

    EXPECT_EQ(10, f.get());
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of void-specialized Future class's move assignment operator.
///
/// *Methods under Test:*
///
///  .. doxygenfunction:: ara::core::Future< void, E >::operator=(Future&& other)              
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, FutureMoveAssignment)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements based test, for :need:`SWS_CORE_06225`
///
/// ========= ================================================== =====================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== =====================================================
///   1        Store empty value in the shared state of          empty value is stored in the shared state of
///            p1 Promise instance by using set_value().         Promise and the state is turned to Ready.
///
///   2        Define f Future object object from f1_instance    f1_instance is referring to p1 Promise shared state.
///            by calling std::move().                           Resources are moved from f1_instance to
///                                                              f Future object.
///
///   3        Check if f Future has value by                    is_ready() returns TRUE, because the
///            using the is_ready() function.                    shared state of p1 Promise was set to empty
///                                                              value and f Future is associated
///                                                              to p1 Promise's shared state.(Step 1 & 2)
/// ========= ================================================== =====================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromiseVoid, FutureMoveAssignmentVoid) {
    p1_instance.set_value();

    ara::core::Future<void, ara::core::ErrorCode> f;
    f = std::move(f1_instance);
    f = std::move(f);  // this line is added to fulfill coverage requirements

    EXPECT_EQ(true, f.is_ready());
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a Future instance waits for a value to become available.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::wait() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, FutureWait)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00328`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 and t2 threads and in each thread        Move resources from p1 and p2 instances to threads
///           assign p1 and p2 instances to thread's             Promises objects.
///           Promise, accordingly.
///
///   2       Store 37 value in the shared state of              37 value is stored in the shared state of p1
///           p1 Promise instance                                Promise and the state is turned to Ready
///           by using set_promise().                            after 50 ms.
///
///   3       Store 43 value in the shared state of              43 value is stored in the shared state of p2
///           p2 Promise instance                                Promise and the state is turned to Ready
///           by using set_promise().                            after 150 ms.
///
///   4       Check if f1 and f2 Futures have                    is_ready() returns FALSE, because the
///           value by using the is_ready()                      f1 and f2 Futures are not associated
///           function.                                          to p1 and p2 Promises shared state.
///                                                              f1 and f2 Futures are associated to Promises
///                                                              after 50 or 150 ms, accordingly. (Step 2 & 3)
///
///   5       If the shared state of f1 Future
///           is not ready blocks the
///           the thread by using wait()
///
///   6       Check if f1 and f2 Futures have                    is_ready() returns TRUE only for f1, because
///           value by using the is_ready()                      the f1 Future blocked the thread until
///           function.                                          its shared state is ready (Step 5).
///
///   7       If the shared state of f2 Future
///           is not ready blocks the
///           the thread by using wait()
///
///   8       Check if f2 Future have                            is_ready() returns TRUE, because the
///           value by using the is_ready()                      f2 Future blocked the thread until its shared
///           function.                                          state is ready (Step 7).
///
///   9       Check if f1 and f2 are associated                  get() returns 37 and 43 values,
///           to a shared state where its value                  because Promises shared states
///           is equal to 37 and 43 values                       were turned to ready. (Step 6 & 8)
///           using get().                                       Promise shared state of t1 is associated to
///                                                              f1 Future.  (Step 1 & 2)
///                                                              Promise shared state of t2 is associated to
///                                                              f2 Future.  (Step 1 & 3)
///
///   10      Call join for the thread                           Thread is executed after the set_value()
///                                                              and wait() functions return
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``wait()`` API on a Future instance with invalid state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::wait() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, wait_WithInvalidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00328`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of integer type.
///
///   2       Check the "wait" call in future.                  The wait should throw an exception as no state has
///                                                             been defined for the future's instance.
///
///   3       Check for exception thrown by future's wait.      The exception is "no state associated with this
///                                                             future".
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, wait_WithInvalidFuture) {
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a void-specialized Future instance waits for a value to become available.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::wait() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, FutureWaitVoid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06228`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 and t2 threads and in each thread        Move resources from p1 and p2 instances to threads
///           assign p1 and p2 instances to thread's             Promises objects.
///           Promise, accordingly.
///
///   2       Store 50 value in the shared state of              50 value is stored in the shared state of p1
///           p1 Promise instance                                Promise and the state is turned to Ready.
///           by using set_promise().
///
///   3       Store 150 value in the shared state of             150 value is stored in the shared state of p2
///           p2 Promise instance                                Promise and the state is turned to Ready.
///           by using set_promise().
///
///   4       Check if f1 and f2 Futures have                    is_ready() returns FALSE, because the
///           value by using the is_ready()                      f1 and f2 Futures are not associated
///           function.                                          to p1 and p2 Promises shared state.
///                                                              f1 and f2 Futures are associated to Promises
///                                                              accordingly. (Step 2 & 3)
///
///   5       If the shared state of f1 Future
///           is not ready blocks the
///           the thread by using wait()
///
///   6       Check if f1 and f2 Futures have                    is_ready() returns TRUE only for f1, because
///           value by using the is_ready()                      the f1 Future blocked the thread until its
///           function.                                          shared state is ready (Step 5).
///
///   7       If the shared state of f2 Future
///           is not ready blocks the
///           the thread by using wait()
///
///   8       Check if f2 Future have                            is_ready() returns TRUE, because the f2 Future
///           value by using the is_ready()                      blocked the thread until its shared state is
///           function.                                          ready (Step 7).
///
///   9       Call join for the thread                           Thread is executed after the set_value() and
///                                                              wait() functions return
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``wait()`` API on a void-specialized Future instance with invalid state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::wait() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, wait_WithInvalidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06228`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of void type.
///
///   2       Check the "wait" call in future.                  The wait should throw an exception as no state has
///                                                             been defined for the future's instance.
///
///   3       Check for exception thrown by future's wait.      The exception is "no state associated with this
///                                                             future".
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``wait_for()`` API for a defined time-period or when a value is available.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::wait_for(std::chrono::duration<Rep, Period> const& timeout_duration) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, FutureWaitFor)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00329`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 and t2 threads and in each thread        Move resources from p1 and p2 instances to threads
///           assign p1 and p2 instances to thread's             Promises objects.
///           Promise, accordingly.
///
///   2       Store 37 value in the shared state of              37 value is stored in the shared state of p1
///           p1 Promise instance                                Promise and the state is turned to Ready
///           by using set_promise().                            after 50 ms.
///
///   3       Store 4 value in the shared state of p2            4 value is stored in the shared state of p2
///           Promise instance by using set_promise().           Promise and the state is turned to Ready
///                                                              after 200 ms.
///
///   4       Check if f1 Future's status after 100ms.           f1 Future's status is ready after 100ms.
///
///   5       Check if f2 Future's status after 10ms.            f2 Future's status is kTimeout after 10ms.
///
///   6       Check if f1 and f2 are associated                  get() returns 37 and 4 values, because Promises
///           to a shared state where its value                  shared states were turned to ready.
///           is equal to 37 and 4 values                        Promise shared state of t1 is associated to
///           using get().                                       f1 Future.  (Step 1 & 2)
///                                                              Promise shared state of t2 is associated to
///                                                              f2 Future.  (Step 1 & 3)
///
///   7       Call join for the thread                           Thread is executed after the set_value()
///                                                              and get() functions return
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``wait_for()`` API when future has invalid state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::wait_for(std::chrono::duration<Rep, Period> const& timeout_duration) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, wait_for_WithInvalidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00329`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of int type.
///
///   2       Wait for 10ms in the future's instance.           The wait should throw an exception as no state has
///                                                             been defined for the future's instance.
///
///   3       Check for exception thrown by future's wait.      The exception is "no state associated with this
///                                                             future".
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of wait_for() API for a defined time-period or when a value is available for void specialization of future.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::wait_for(std::chrono::duration<Rep, Period> const& timeout_duration) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, FutureWaitForVoid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06229`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 and t2 threads and in each thread        Move resources from p1 and p2 instances to threads
///           assign p1 and p2 instances to thread's             Promises objects.
///           Promise, accordingly.
///
///   2       Store 50 value in the shared state of              50 value is stored in the shared state of p1
///           p1 Promise instance by using set_promise().        Promise and the state is turned to Ready.
///
///   3       Store 200 value in the shared state of p2          200 value is stored in the shared state of p2
///           Promise instance by using set_promise().           Promise and the state is turned to Ready.
///
///   4       Check if f1 Future's status after 100ms.           f1 Future's status is ready after 100ms.
///
///   5       Check if f2 Future's status after 10ms.            f2 Future's status is kTimeout after 10ms.
///
///   6       Call join for the thread                           Thread is executed after the set_value()
///                                                              and get() functions return
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromiseVoid, FutureWaitForVoid) {
    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 50);
    t2 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p2_instance), 200);

    EXPECT_EQ(ara::core::future_status::kReady, f1_instance.wait_for(std::chrono::milliseconds(100)));
    EXPECT_EQ(ara::core::future_status::kTimeout, f2_instance.wait_for(std::chrono::microseconds(10)));

    t1.join();
    t2.join();
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of wait_for() when void-specialized future has invalid state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::wait_for(std::chrono::duration<Rep, Period> const& timeout_duration) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, wait_for_WithInvalidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06229`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of void type.
///
///   2       Wait for 10ms in the future's instance.           The wait should throw an exception as no state has
///                                                             been defined for the future's instance.
///
///   3       Check for exception thrown by future's wait.      The exception is "no state associated with this
///                                                             future".
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of wait_until() API for a defined time-period or when a value is available.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::wait_until(std::chrono::time_point<Clock, Duration> const& deadline) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, FutureWaitUntil)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00330`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 and t2 threads and in each thread        Move resources from p1 and p2 instances to threads
///           assign p1 and p2 instances to thread's             Promises objects.
///           Promise, accordingly.
///
///   2       Store 37 value in the shared state of              37 value is stored in the shared state of p1
///           p1 Promise instance                                Promise and the state is turned to Ready
///           by using set_promise().                            after 50 ms.
///
///   3       Store 43 value in the shared state of p2           43 value is stored in the shared state of p2
///           Promise instance by using set_promise().           Promise and the state is turned to Ready
///                                                              after 200 ms.
///
///   4       Check if the f1 & f2 Future's status is            Both f1 & f2 Future's is_ready function returns
///           ready or not using is_ready() function.            false.
///
///   5       On both the future's instances, wait until         After the waiting time, the future's status is
///           100ms and then again check for the future's        ready for f1 instance and timeout for f2 instance.
///           status.
///
///   6       Check if f1 and f2 are associated                  get() returns 37 and 43 values, because Promises
///           to a shared state where its value                  shared states were turned to ready.
///           is equal to 37 and 43 values                       Promise shared state of t1 is associated to
///           using get().                                       f1 Future.  (Step 1 & 2).
///                                                              Promise shared state of t2 is associated to
///                                                              f2 Future.  (Step 1 & 3).
///
///   7       Call join for the thread.                          Thread is executed after the set_value()
///                                                              and get() functions return.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of wait_until() when future has invalid state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::wait_until(std::chrono::time_point<Clock, Duration> const& deadline) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, wait_until_WithInvalidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00330`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of int type.
///
///   2       Wait for 10ms in the future's instance, stating   The wait should throw an error as no state has been
///           using system clock's now as a reference.          defined for the future's instance.
///
///   3       Check for exception thrown by future's wait.      The exception is "no state associated with this
///                                                             future".
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of wait_unitl() API for a defined time-period or when a value is available for a void specialization of future class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::wait_until(std::chrono::time_point<Clock, Duration> const& deadline) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, FutureWaitUntilVoid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06230`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 and t2 threads and in each thread        Move resources from p1 and p2 instances to threads
///           assign p1 and p2 instances to thread's             Promises objects.
///           Promise, accordingly.
///
///   2       Store 50 value in the shared state of              50 value is stored in the shared state of p1
///           p1 Promise instance                                Promise and the state is turned to Ready.
///           by using set_promise().
///
///   3       Store 200 value in the shared state of p2          200 value is stored in the shared state of p2
///           Promise instance by using set_promise().           Promise and the state is turned to Ready.
///
///   4       Check if the f1 & f2 Future's status is            Both f1 & f2 Future's is_ready function returns
///           ready or not using is_ready() function.            false.
///
///   5       On both the future's instances, wait until         After the waiting time, the future's status is
///           100ms and then again check for the future's        ready for f1 instance and timeout for f2 instance.
///           status.
///
///   6       Call join for the thread.                          Thread is executed after the set_value().
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of wait_until() when void-specialized future has invalid state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::wait_until(std::chrono::time_point<Clock, Duration> const& deadline) const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, wait_until_WithInvalidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06230`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of void type.
///
///   2       Wait for 10ms in the future's instance, stating   The wait should throw an error as no state has been
///           using system clock's now as a reference.          defined for the future's instance.
///
///   3       Check for exception thrown by future's wait.      The exception is "no state associated with this
///                                                             future".
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``valid()`` API before and after retrieval of a value from a Future instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::valid() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, FutureValid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00327`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of int type.
///
///   2       Check for the validity of this future instance.   It's a valid future instance.
///
///   3       Create t1 thread and in this thread assign        Move resources from p1_instance to threads Promise
///           p1_instance instance to thread's Promise.         object.
///
///   4       Store 1 value in the shared state of              1 value is stored in the shared state of p1_instance
///           p1_instance Promise instance by using             and the state is turned to Ready after 50 ms.
///           set_promise().
///
///   5       Check for the validity of this future instance.   It's a valid future instance.
///
///   6       Get the value of future's instance after a wait
///           call.
///
///   7       Check again for the validity of this future       Since the value of future is already been retrieved
///           instance.                                         the the future is no longer valid and valid() api
///                                                             will return false.
///
///   8       Call join for the thread.                         Thread is executed after the set_value(), wait() &
///                                                             get() function calls.
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, FutureValid) {
    EXPECT_EQ(true, f1_instance.valid());

    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 1, 50);

    EXPECT_EQ(true, f1_instance.valid());

    f1_instance.wait();
    f1_instance.get();

    EXPECT_EQ(false, f1_instance.valid());

    t1.join();
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``valid()`` API before and after retrieval of a value from a void-specialized Future instance.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::valid() const noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, FutureValid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06227`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of void type.
///
///   2       Check for the validity of this future instance.   It's a valid future instance.
///
///   3       Create t1 thread and in this thread assign        Move resources from p1_instance to threads Promise
///           p1_instance instance to thread's Promise.         object.
///
///   4       Store 50 value in the shared state of             50 value is stored in the shared state of p1_instance
///           p1_instance Promise instance by using             and the state is turned to Ready.
///           set_promise().
///
///   5       Check for the validity of this future instance.   It's a valid future instance.
///
///   6       Get the value of future's instance after a wait
///           call.
///
///   7       Check again for the validity of this future       Since the value of future is already been retrieved
///           instance.                                         the future is no longer valid and valid() api will
///                                                             return false.
///
///   8       Call join for the thread.                         Thread is executed after the set_value(), wait() &
///                                                             get() function calls.
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromiseVoid, FutureValidVoid) {
    EXPECT_EQ(true, f1_instance.valid());

    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 50);

    EXPECT_EQ(true, f1_instance.valid());

    f1_instance.wait();
    f1_instance.get();

    EXPECT_EQ(false, f1_instance.valid());

    t1.join();
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of is_ready() when future is valid.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::is_ready() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, FutureIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00332`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of int type.
///
///   2       Create t1 thread and in this thread assign        Move resources from p1_instance to threads Promise
///           p1_instance instance to thread's Promise.         object.
///
///   4       Store 2 value in the shared state of              2 value is stored in the shared state of p1_instance
///           p1_instance Promise instance by using             and the state is turned to Ready after 100 ms.
///           set_promise().
///
///   5       Check if the future instance is ready using       The future instance is not ready yet and is_ready
///           is_ready() function.                              returns false.
///
///   6       Wait on the future instance.
///
///   7       Check again for the validity of this future       The future's instance is now ready, and the
///           instance.                                         is_ready() api returns true.
///
///   8       Call join for the thread.                         Thread is executed after the set_value() & wait().
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, FutureIsReady) {
    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 2, 100);

    EXPECT_EQ(false, f1_instance.is_ready());

    f1_instance.wait();

    EXPECT_EQ(true, f1_instance.is_ready());

    t1.join();
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of is_ready() when future has invalid state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::is_ready() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, is_ready_WithInvalidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00332`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of int type with no
///           valid state.
///
///   2       Check if the Future instance is ready or not.     The Future instance is not valid and the is_ready()
///                                                             function returns false.
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, is_ready_WithInvalidFuture) {
    ara::core::Future<int> invalid_future;
    bool is_invalid_future_ready = invalid_future.is_ready();
    EXPECT_FALSE(is_invalid_future_ready);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of is_ready() when void-specialized future is valid.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::is_ready() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, is_ready_WithInvalidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06232`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of void type.
///
///   2       Create t1 thread and in this thread assign        Move resources from p1_instance to threads Promise
///           p1_instance instance to thread's Promise.         object.
///
///   4       Store 100 value in the shared state of            100 value is stored in the shared state of
///           p1_instance Promise instance by using             p1_instance and the state is turned to Ready.
///           set_promise().
///
///   5       Check if the future instance is ready using       The future instance is not ready yet and is_ready()
///           is_ready() function.                              function returns false.
///
///   6       Wait on the future instance.
///
///   7       Check again for the validity of this future       The future's instance is now ready, and the
///           instance.                                         is_ready() api returns true.
///
///   8       Call join for the thread.                         Thread is executed after the set_value() & wait().
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromiseVoid, FutureIsReadyVoid) {
    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 100);

    EXPECT_EQ(false, f1_instance.is_ready());

    f1_instance.wait();

    EXPECT_EQ(true, f1_instance.is_ready());

    t1.join();
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``is_ready()`` when void-specialized Future instance has invalid state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::is_ready() const
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, IsReady_WithInvalidFuture_ReturnsFalse)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06232`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of void type with no
///           valid state.
///
///   2       Check if the Future instance is ready or not.     The Future instance is not valid and the is_ready()
///                                                             function returns false.
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromiseVoid, IsReady_WithInvalidFuture_ReturnsFalse) {
    ara::core::Future<void> invalid_future;
    bool is_invalid_future_ready = invalid_future.is_ready();

    EXPECT_FALSE(is_invalid_future_ready);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the value returned by ``get()`` API is equal to the value set by its corresponding Promise.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, FutureGetResult)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00326`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 and t2 threads and in each thread        Move resources from p1 and p2 instances to threads
///           assign p1 and p2 instances to thread's             Promises objects.
///           Promise, accordingly.
///
///   2       Store 10 value in the shared state of              10 value is stored in the shared state of p1
///           p1 Promise instance                                Promise and the state is turned to Ready.
///           by using set_promise().
///
///   3       Store 20 value in the shared state of p2           20 value is stored in the shared state of p2
///           Promise instance by using set_promise().           Promise and the state is turned to Ready.
///
///   4       Check if the f1 & f2 Future's value is             Both f1 & f2 Future's get function returns
///           equal to 10 & 20 respectively using get()          10 & 20 respectively.
///           api.
///
///   5       Call join for the thread.                          Thread is executed after the set_value() & get API.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, FutureGetResult) {
    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 10, 0);
    EXPECT_EQ(f1_instance.get(), 10);

    t2 = std::thread(&AFuturePromise::set_promise, this, std::move(p2_instance), 20, 0);
    EXPECT_EQ(f2_instance.get(), 20);

    t1.join();
    t2.join();
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of get() when future has invalid state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, get_WithInvalidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00326`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of int type with no
///           valid state.
///
///   2       Get the value of Future instance using get()      The Future instance will throw an exception when
///           api.                                              get() api is used without setting any value.
///
///   3       Check for exception thrown by future's wait.      The exception is "no state associated with this
///                                                             future".
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of void-specialized get().
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, FutureVoidGetResult)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06226`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 and t2 threads and in each thread        Move resources from p1 and p2 instances to threads
///           assign p1 and p2 instances to thread's             Promises objects.
///           Promise, accordingly.
///
///   2       Store 0 value in the shared state of               0 value is stored in the shared state of p1
///           p1 Promise instance by using set_promise().        Promise and the state is turned to Ready.
///
///   3       Check for the validity of the future's instance    The future's instance is valid and the valid()
///           and get the value using get() api.                 api returns true.
///
///   4       Store 0 value in the shared state of               0 value is stored in the shared state of p2
///           p2 Promise instance by using set_promise().        Promise and the state is turned to Ready.
///
///   5       Check for the validity of the future's instance    The future's instance is valid and the valid()
///           and get the value using get() api.                 api returns true.
///
///   6       Call join for the thread.                          Thread is executed after the set_value() & get API.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of void-specialized get() when future has invalid state.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, get_WithInvalidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06226`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Future instance of int type with no
///           valid state.
///
///   2       Get the value of Future instance using get()      The Future instance will throw an exception when
///           api.                                              get() api is used without setting any value.
///
///   3       Check for exception thrown by future's wait.      The exception is "no state associated with this
///                                                             future".
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the Result returned by GetResult() is equal to the one set by it's corresponding Promise.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::GetResult()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, Future_Nodiscard_GetResult)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00336`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 thread and assign p1 instances to thread Move resources from p1 instances to thread's
///           Promise.                                           Promise object.
///
///   2       Store 10 value in the shared state of              10 value is stored in the shared state of p1
///           p1 Promise instance by using set_promise().        Promise and the state is turned to Ready.
///
///   3       Get the value of future's (f1) instance using      The future instance's (f1) returns the value 10 on
///           the GetResult() api.                               using the GetResult() api.
///
///   4       Set error in another promise instance (p2) using   The Error is stored in the promise instance
///           the SetError() api.                                and the state is turned to Ready.
///
///   5       Get the Error of future's (f2) instance using      The future instance's (f1) returns the value 10 on
///           the GetResult() api.                               using the GetResult() api.
///
///   6       Call join for the thread.                          Thread is executed after the set_value() &
///                                                              GetResult API.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, Future_Nodiscard_GetResult) {
    t1 = std::thread(&AFuturePromise::set_promise, this, std::move(p1_instance), 10, 0);
    EXPECT_EQ(f1_instance.GetResult().Value(), 10);

    p2_instance.SetError(ara::core::CoreErrc::kInvalidMetaModelPath);
    EXPECT_EQ(f2_instance.GetResult().Error(), ara::core::CoreErrc::kInvalidMetaModelPath);

    t1.join();
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``GetResult()`` API from the void-specialized Future class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::GetResult() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, Future_Nodiscard_VoidGetResult)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06236`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 thread and assign p1 instances to thread Move resources from p1 instances to thread's
///           Promise.                                           Promise object.
///
///   2       Store 10 value in the shared state of              10 value is stored in the shared state of p1
///           p1 Promise instance by using set_promise().        Promise and the state is turned to Ready.
///
///   3       Check for the validity of the future's instance    The future's instance is valid and the valid()
///           and get the value using get() api.                 api returns true.
///
///   4       Get the value of future's (f1) instance using      The future instance's (f1) returns the value 10 on
///           the GetResult() api.                               using the GetResult() api.
///
///   5       Set error in another promise instance (p2) using   The Error is stored in the promise instance
///           the SetError() api.                                and the state is turned to Ready.
///
///   6       Get the Error of future's (f2) instance using      The future instance's (f1) returns the value 10 on
///           the GetResult() api.                               using the GetResult() api.
///
///   7       Call join for the thread.                          Thread is executed after the set_value() &
///                                                              GetResult API.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFuturePromiseVoid, Future_Nodiscard_VoidGetResult) {
    t1 = std::thread(&AFuturePromiseVoid::set_promise, this, std::move(p1_instance), 0);
    EXPECT_EQ(f1_instance.valid(), true);
    f1_instance.GetResult().Value();

    p2_instance.SetError(ara::core::CoreErrc::kInvalidMetaModelPath);
    EXPECT_EQ(f2_instance.GetResult().Error(), ara::core::CoreErrc::kInvalidMetaModelPath);

    t1.join();
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``get()`` API invoked on a Future instance holding a broken promise exception.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, Get_BrokenPromise_Exception)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Fault Injection test.
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 & t2 threads and assign p1 instances to  Move resources from p1 instances to thread's
///           t1's Promise and future's instance to t2.          Promise object and future's instance to f1.
///
///   2       Set broken promise exception in p1 instance.
///
///   3       Get the exception set by promise from the future   The future's instance is valid and the get()
///           instance using get() api.                          api returns the exception set by the promise
///                                                              object.
///
///   4       Call join for the thread.                          Thread is executed after the set_exception() &
///                                                              get() API.
///
///   5       Check for the exception set in the future's        A broken promise exception is retrieved from the
///           instance.                                          future's instance.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFutureException, Get_BrokenPromise_Exception) {
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance), std::future_errc::broken_promise);
    t2 = std::thread(&AFutureException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(broken_promise_message, fut_exception_msg);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``get()`` API invoked on a Future instance holding a future already retrieved exception.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, Get_FutAlreadyRetrieved_Exception)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Fault Injection test.
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 & t2 threads and assign p1 instances to  Move resources from p1 instances to thread's
///           t1's Promise and future's instance to t2.          Promise object and future's instance to f1.
///
///   2       Set future already retrieved exception in p1
///           instance.
///
///   3       Get the exception set by promise from the future   The future's instance is valid and the get()
///           instance using get() api.                          api returns the exception set by the promise
///                                                              object.
///
///   4       Call join for the thread.                          Thread is executed after the set_exception() &
///                                                              get() API.
///
///   5       Check for the exception set in the future's        A future already retrieved exception is retrieved
///           instance.                                          from the future's instance.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFutureException, Get_FutAlreadyRetrieved_Exception) {
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance),
                     std::future_errc::future_already_retrieved);
    t2 = std::thread(&AFutureException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(future_already_retrieved_message, fut_exception_msg);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``get()`` API invoked on a Future instance holding a promise already satisfied exception.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, Get_PromiseSatisfied_Exception)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Fault Injection test.
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 & t2 threads and assign p1 instances to  Move resources from p1 instances to thread's
///           t1's Promise and future's instance to t2.          Promise object and future's instance to f1.
///
///   2       Set promise already satisfied exception in p1
///           instance.
///
///   3       Get the exception set by promise from the future   The future's instance is valid and the get()
///           instance using get() api.                          api returns the exception set by the promise
///                                                              object.
///
///   4       Call join for the thread.                          Thread is executed after the set_exception() &
///                                                              get() API.
///
///   5       Check for the exception set in the future's        A promise already satisfied exception is retrieved
///           instance.                                          from the future's instance.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFutureException, Get_PromiseSatisfied_Exception) {
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance),
                     std::future_errc::promise_already_satisfied);
    t2 = std::thread(&AFutureException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(promise_already_satisfied_message, fut_exception_msg);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that calling ``get()`` on a Future instance whose Promise has set an exception with error-code ``ara::core::future_errc::no_state`` prints the correct exception message.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, Get_NoState_Exception)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Fault Injection test.
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 & t2 threads and assign p1 instances to  Move resources from p1 instances to thread's
///           t1's Promise and future's instance to t2.          Promise object and future's instance to f1.
///
///   2       Set no state exception in p1 instance.
///
///   3       Get the exception set by promise from the future   The future's instance is valid and the get()
///           instance using get() api.                          api returns the exception set by the promise
///                                                              object.
///
///   4       Call join for the thread.                          Thread is executed after the set_exception() &
///                                                              get() API.
///
///   5       Check for the exception set in the future's        A no state exception is retrieved from the
///           instance.                                          future's instance.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFutureException, Get_NoState_Exception) {
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance), std::future_errc::no_state);
    t2 = std::thread(&AFutureException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(no_state_message, fut_exception_msg);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that calling ``get()`` on a Future instance whose Promise has set an exception with error-code ``ara::core::CoreErrc::kInvalidArgument`` prints the correct exception message.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, Get_InvalidArg_Exception)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Fault Injection test.
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 & t2 threads and assign p1 instances to  Move resources from p1 instances to thread's
///           t1's Promise and future's instance to t2.          Promise object and future's instance to f1.
///
///   2       Set invalid argument error as exception in p1
///           instance.
///
///   3       Get the exception set by promise from the future   The future's instance is valid and the get()
///           instance using get() api.                          api returns the exception set by the promise
///                                                              object.
///
///   4       Call join for the thread.                          Thread is executed after the set_exception() &
///                                                              get() API.
///
///   5       Check for the exception set in the future's        An invalid argument exception is retrieved from
///           instance.                                          the future's instance.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFutureException, Get_InvalidArg_Exception) {
    std::error_code ec = std::make_error_code(std::errc::invalid_argument);
    t1 = std::thread(&AFutureException::set_exception, this, std::move(p1_instance), ec);
    t2 = std::thread(&AFutureException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(ec.message(), fut_exception_msg);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``GetResult()`` returns ``future_errc::broken_promise`` Error-Code when a Future instance holds any generic ``std::exception``.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::GetResult() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, GetResult_FutureHasStdException_ReturnsBrokenPromiseErrCode)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Fault Injection test.
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Promise instance of int type.
///
///   2       Throw the invalid argument exception from the     The current exception is set in the promise
///           std library. Set the exception thrown in the      instance.
///           promise instance, using set_exception() api.
///
///   3       Check for future instance's exception using       The exception is a broken promise exception.
///           GetResult() api.
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
TEST_F(AFutureException, GetResult_FutureHasStdException_ReturnsBrokenPromiseErrCode) {
    try {
        throw std::invalid_argument("some std::execption");
    } catch (...) {
        p1_instance.set_exception(std::current_exception());
    }

    EXPECT_EQ(ara::core::future_errc::broken_promise, f1_instance.GetResult().Error());
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``get()`` API invoked on a Future<void> instance holding a broken promise exception.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, Get_BrokenPromise_Exception)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Fault Injection test.
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 & t2 threads and assign p1 instances to  Move resources from p1 instances to thread's
///           t1's Promise and future's instance to t2.          Promise object and future's instance to f1.
///
///   2       Set broken promise exception in p1 instance.
///
///   3       Get the exception set by promise from the future   The future's instance is valid and the get()
///           instance using get() api.                          api returns the exception set by the promise
///                                                              object.
///
///   4       Call join for the thread.                          Thread is executed after the set_exception() &
///                                                              get() API.
///
///   5       Check for the exception set in the future's        An broken promise exception is retrieved from the
///           instance.                                          future's instance.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFutureVoidException, Get_BrokenPromise_Exception) {
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance),
                     std::future_errc::broken_promise);
    t2 = std::thread(&AFutureVoidException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(broken_promise_message, fut_exception_msg);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``get()`` API invoked on a Future instance holding a promise future already retrieved.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, Get_FutAlreadyRetrieved_Exception)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06226`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 & t2 threads and assign p1 instances to  Move resources from p1 instances to thread's
///           t1's Promise and future's instance to t2.          Promise object and future's instance to f1.
///
///   2       Set future already retrieved exception in p1
///           instance.
///
///   3       Get the exception set by promise from the future   The future's instance is valid and the get()
///           instance using get() api.                          api returns the exception set by the promise
///                                                              object.
///
///   4       Call join for the thread.                          Thread is executed after the set_exception() &
///                                                              get() API.
///
///   5       Check for the exception set in the future's        A future already retrieved exception is retrieved
///           instance.                                          from the future's instance.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFutureVoidException, Get_FutAlreadyRetrieved_Exception) {
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance),
                     std::future_errc::future_already_retrieved);
    t2 = std::thread(&AFutureVoidException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(future_already_retrieved_message, fut_exception_msg);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``get()`` API invoked on a Future instance holding a promise future already satisfied.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, Get_PromiseSatisfied_Exception)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06236`
///
/// ========= ================================================== ===================================================
/// Test Step Description                                         Expected Result
/// ========= ================================================== ===================================================
///   1       Create t1 & t2 threads and assign p1 instances to  Move resources from p1 instances to thread's
///           t1's Promise and future's instance to t2.          Promise object and future's instance to f1.
///
///   2       Set promise already satisfied exception in p1
///           instance.
///
///   3       Get the exception set by promise from the future   The future's instance is valid and the get()
///           instance using get() api.                          api returns the exception set by the promise
///                                                              object.
///
///   4       Call join for the thread.                          Thread is executed after the set_exception() &
///                                                              get() API.
///
///   5       Check for the exception set in the future's        A promise already satisfied exception is retrieved
///           instance.                                          from the future's instance.
/// ========= ================================================== ===================================================
///
/// @endverbatim
/// @}
TEST_F(AFutureVoidException, Get_PromiseSatisfied_Exception) {
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance),
                     std::future_errc::promise_already_satisfied);
    t2 = std::thread(&AFutureVoidException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(promise_already_satisfied_message, fut_exception_msg);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``get()`` API invoked on a Future instance holding a no state exception.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, Get_NoState_Exception)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06226`
///
/// @endverbatim
/// @}
TEST_F(AFutureVoidException, Get_NoState_Exception) {
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance), std::future_errc::no_state);
    t2 = std::thread(&AFutureVoidException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(no_state_message, fut_exception_msg);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the ``get()`` API invoked on a Future instance holding a Invalid Argument exception.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::get()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, Get_InvalidArg_Exception)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06226`
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Promise instance of void type.
///
///   2       Throw the invalid argument exception from the     The current exception is set in the promise
///           std library. Set the exception thrown in the      instance.
///           promise instance, using set_exception() api.
///
///   3       Check for future instance's exception using       The exception is a broken promise exception.
///           GetResult() api.
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
TEST_F(AFutureVoidException, Get_InvalidArg_Exception) {
    std::error_code ec = std::make_error_code(std::errc::invalid_argument);
    t1 = std::thread(&AFutureVoidException::set_exception, this, std::move(p1_instance), ec);
    t2 = std::thread(&AFutureVoidException::raise_exception, this, std::move(f1_instance));

    t1.join();
    t2.join();

    EXPECT_EQ(ec.message(), fut_exception_msg);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``GetResult()`` returns ``future_errc::broken_promise`` Error-Code when a void-specialized Future instance holds any generic ``std::exception``.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future< void, E >::GetResult() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, GetResult_FutureHasStdException_ReturnsBrokenPromiseErrCode)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Fault Injection test.
///
/// ========= ================================================= =====================================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =====================================================
///   1       Create a Promise instance of void type.
///
///   2       Throw the invalid argument exception from the     The current exception is set in the promise
///           std library. Set the exception thrown in the      instance.
///           promise instance, using set_exception() api.
///
///   3       Check for future instance's exception using       The exception is a broken promise exception.
///           GetResult() api.
/// ========= ================================================= =====================================================
///
/// @endverbatim
/// @}
TEST_F(AFutureVoidException, GetResult_FutureHasStdException_ReturnsBrokenPromiseErrCode) {
    try {
        throw std::invalid_argument("some std::execption");
    } catch (...) {
        p1_instance.set_exception(std::current_exception());
    }

    EXPECT_EQ(ara::core::future_errc::broken_promise, f1_instance.GetResult().Error());
}

// This regression test is added for AZB #69976
/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``GetResult()`` returns ``future_errc::no_state`` as error code if called on an invalid Future.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::GetResult()
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Future< void, E >::GetResult()
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST(Future, GetResult_OnInvalidFuture_ReturnsNoStateErrCode)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00336`, :need:`SWS_CORE_06236` and :need:`SWS_CORE_10800`
///
/// ========= ====================================================  ===================================================
/// Test Step Description                                           Expected Result
/// ========= ====================================================  ===================================================
///   1       GetResult is called on a default constructed Future   future_errc::no_state is returned as ErrorCode,
///                                                                 with no exception thrown.        
/// ========= ====================================================  ===================================================
///
/// @endverbatim
/// @}
TEST(Future, GetResult_OnInvalidFuture_ReturnsNoStateErrCode) {
    {  // int, tests SWS_CORE_00336
        ara::core::Future<int> f;
        EXPECT_FALSE(f.valid());
        // for SWS_CORE_10800
        ara::core::Result<int> res = f.GetResult();
        EXPECT_EQ(res.Error(), ara::core::ErrorCode(ara::core::future_errc::no_state));
    }
    {  // void, tests SWS_CORE_06236
        ara::core::Future<void> f;
        EXPECT_FALSE(f.valid());
        // for SWS_CORE_10800
        ara::core::Result<void, ara::core::ErrorCode> res = f.GetResult();
        EXPECT_EQ(res.Error(), ara::core::ErrorCode(ara::core::future_errc::no_state));
    }
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds, when passed to ``then()`` and doesn't block when Future is not ready.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsFuture_WithFutureIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created and holds the |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function   | The continuation is registered with the    |
/// |          |                                                     | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Use a std::string varible (msg) to check the future | The value of msg should be updated which   |
/// |          | is not blocked.                                     | justifies that the future is not blocked.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if the continuation is executed when the      | The continuation is executed when the      |
/// |          | Future becomes ready.                               | Future is ready, and it returns a new      |
/// |          |                                                     | Future object containing an integer value. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Verify that the then() function returns a new       | The then() function returns a new Future   |
/// |          | Future instance that holds the integer value        | object that contains the integer value     |
/// |          | returned by the continuation.                       | returned by the continuation.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds with a std::future_errc::no_state error, when passed to then().
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, then_CallbackReturnsFuture_WithFutureHasException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created and holds the |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the    |
/// |          | where the continuation throws a                     | Future object but it is not immediately    |
/// |          | std::future_errc::no_state error.                   | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check the state of the future returned by then().   | The continuation is executed and Future is |
/// |          |                                                     | ready.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The future has an error state corresponding|
/// |          | instance.                                           | to std::future_errc:no_state_error.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds with a void specialization of Future instance. The then() should return a void specialization of Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsFutureVoid_WithFutureIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created and holds the |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function.  | The continuation is registered with the,   |
/// |          |                                                     | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The continuation is executed when the      |
/// |          | Future becomes ready.                               | Future is ready.As it returns a void       |
/// |          |                                                     | specialization of the Future instance,     |
/// |          |                                                     | there is no specific value to be returned. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new void  | The then() function returns a new Future   |
/// |          | specialization of the Future instance.              | object with a void specialization,         |
/// |          |                                                     | indicating that the continuation has been  |
/// |          |                                                     | successfully registered.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and returns a void specialization. The test ensures that the then() function handles exceptions thrown by the continuation correctly and propagates the error to the returned Future object.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, then_CallbackReturnsFutureVoid_WithFutureVoidHasException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created and holds the |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | where the continuation throws a future error.       | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the then() function returns a new void  | The then() function returns a new Future   |
/// |          | specialization of the Future instance.              | object with a void specialization,         |
/// |          |                                                     | indicating that the continuation has been  |
/// |          |                                                     | successfully registered.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the Future object returned by then()    | The Future object returned by then() should|
/// |          | has an error state indicating the future error      | have an error state with the error state   |
/// |          | thrown by the continuation.                         | due to the future error thrown by the      |
/// |          |                                                     | continuation.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds without blocking, when passed to then().
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsFuture_WithFutureIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created and holds the |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function.  | The continuation is registered with the    |
/// |          |                                                     | Future object. The continuation will be    |
/// |          |                                                     | executed immediately without blocking.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed immediately   | The continuation is executed without any   |
/// |          | (non-blocking) when the Future is already ready.    | delay since the Future is ready. The       |
/// |          |                                                     | continuation will return a new Future      |
/// |          |                                                     | object containing the same integer value.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new       | The then() function returns a new Future   |
/// |          | Future instance that holds the integer value        | object that contains the integer value     |
/// |          | returned by the continuation.                       | returned by the continuation.              |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds with std::future_errc::broken_promise error. The test ensures that the then() function handles exceptions thrown by the continuation correctly and propagates the error to the returned Future object.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, then_CallbackReturnsFuture_WithBrokenPromiseException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | where the continuation throws a                     | Future object but it is not immediately    |
/// |          | std::future_errc::broken_promise error.             | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The continuation is executed when the      |
/// |          | Future becomes ready.                               | Future is ready, but it throws a           |
/// |          |                                                     | std::future_errc::broken_promise error.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new       | The then() function returns a new Future   |
/// |          | Future instance.                                    | object indicating the completion of the    |
/// |          |                                                     | continuation.However, since it throws a    |
/// |          |                                                     | std::future_errc::broken_promise error, the|
/// |          |                                                     | Future object returned by then() should    |
/// |          |                                                     | have an error state with the  corresponding|
/// |          |                                                     | error code.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds with std::future_errc::future_already_retrieved error. The test ensures that the then() function handles exceptions thrown by the continuation correctly and propagates the error to the returned Future object.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, then_CallbackReturnsFuture_WithFutureAlreadyRetrievedException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | where the continuation throws a                     | Future object but it is not immediately    |
/// |          | std::future_errc::future_already_retrieved error.   | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the then() function returns a new       | The then() function returns a new Future   |
/// |          | Future instance.                                    | object indicating the completion of the    |
/// |          |                                                     | continuation. However, since it throws a   |
/// |          |                                                     | std::future_errc::future_already_retrieved |
/// |          |                                                     | error, the Future object returned by then()|
/// |          |                                                     | should have an error state with the        |
/// |          |                                                     | corresponding error code.                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds with std::future_errc::promise_already_satisfied error.The test ensures that the then() function handles exceptions thrown by the continuation correctly and propagates the error to the returned Future object.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, then_CallbackReturnsFuture_WithPromiseAlreadySatisfiedException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | where the continuation throws a                     | Future object but it is not immediately    |
/// |          | std::future_errc::promise_already_satisfied error.  | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the then() function returns a new       | The then() function returns a new Future   |
/// |          | Future instance.                                    | object indicating the completion of the    |
/// |          |                                                     | continuation. However, since it throws a   |
/// |          |                                                     | std::future_errc::promise_already_satisfied|
/// |          |                                                     | error, the Future object returned by then()|
/// |          |                                                     | should have an error state with the        |
/// |          |                                                     | corresponding error code.                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and throws a non-future error. The test ensures that the then() function handles exceptions thrown by the continuation correctly and propagates the error to the returned Future object.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, then_CallbackReturnsFuture_WithInvalidArgumentException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | where the continuation throws a non-future error.   | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The continuation is executed when the      |
/// |          | Future becomes ready.                               | Future is ready, but it throws a non-future|
/// |          |                                                     | error,which is not a member of future_errc.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance.                                           | object indicating the completion of the    |
/// |          |                                                     | continuation.since the continuation throws |
/// |          |                                                     | a non-future error,the Future object       |
/// |          |                                                     | returned by then() should have an error    |
/// |          |                                                     | state with a custom error code or message  |
/// |          |                                                     | indicating the unknown error.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check the error state of the returned Future object.| The Future object returned should have an  |
/// |          |                                                     | error state indicating the occurrence of   |
/// |          |                                                     | the unknown error. The specific error code |
/// |          |                                                     | or message will depend on the type of non- |
/// |          |                                                     | future error thrown by the continuation.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the Future object returned by then() should have an error state with the error code indicating that a promise associated with the Future has been broken (std::future_errc::broken_promise).
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, then_CallbackReturnsInValidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | where the continuation returns an invalid future.   | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the then() function returns a new       | The then() function returns a new Future   |
/// |          | Future instance.                                    | object. However, since continuation returns|
/// |          |                                                     | an invalid future, the Future object       |
/// |          |                                                     | returned by then() should have an error    |
/// |          |                                                     | state with the error code corresponding to |
/// |          |                                                     | std::future_errc::broken_promise.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if the continuation is non-blocking, meaning it executes immediately when the Future is ready, without causing any delay or blocking behavior.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_callbackReturnsResult_WithFutureIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value (12).  | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | where the continuation returns a Result.            | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The continuation is executed when the      |
/// |          | Future becomes ready.                               | Future is ready and it returns a Result    |
/// |          |                                                     | instance containing an integer value.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds the integer value from the      | object that contains the integer value     |
/// |          | Result instance returned by the continuation.       | (12+8) extracted from the Result instance  |
/// |          |                                                     | returned by the continuation.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when passed to then() and doesn't block when Future is not ready. The continuation will return a Result instance that holds an ara::core::ErrorCode. The then() function will return a Future instance that holds the Result's ara::core::ErrorCode.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsResult_WithResultHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | where the continuation returns Result instance that | Future object but it is not immediately    |
/// |          | holds an ara::core::ErrorCode.                      | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The continuation is executed when the      |
/// |          | Future becomes ready.                               | Future is ready and it returns a Result    |
/// |          |                                                     | instance containing an ara::core::ErrorCode|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds the ara::core::ErrorCode from   | object that contains ara::core::ErrorCode  |
/// |          | the Result instance returned by the continuation.   | extracted from the Result instance returned|
/// |          |                                                     | returned by the continuation.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when passed to then() and doesn't block when Future is not ready. The continuation will return a void specialization of the Result instance. The then() function will return a void specialization of the Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsResultVoid_WithFutureIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value(8).    | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | where the continuation returns a void specialization| Future object but it is not immediately    |
/// |          | of the Result instance.                             | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The continuation is executed when the      |
/// |          | Future becomes ready.                               | Future is ready and it returns a void      |
/// |          |                                                     | specialization of the Result instance.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new void  | The then() function returns a new Future   |
/// |          | specialization of the Future instance.              | object with a void specialization,         |
/// |          |                                                     | indicating that the continuation has been  |
/// |          |                                                     | successfully registered.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds when passed to then() and doesn't block when Future is not ready. The continuation will return a void specialization of Result instance which holds an ara::core::ErrorCode. then() will return a void specialization of Future instance which holds Result's ara::core::ErrorCode.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsResultVoid_WithResultHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | where the continuation returns a void specialization| Future object but it is not immediately    |
/// |          | of Result instance which holds ara::core::ErrorCode.| executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The continuation is executed when the      |
/// |          | Future becomes ready.                               | Future is ready and returns a void         |
/// |          |                                                     | specialization of the Result instance,     |
/// |          |                                                     | which contains an ara::core::ErrorCode.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new void  | The then() function returns a new Future   |
/// |          | specialization of the Future instance.              | object with a void specialization          |
/// |          |                                                     | indicating that the continuation has been  |
/// |          |                                                     | successfully registered.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check the error state of the returned Future object.| The Future object returned should have an  |
/// |          |                                                     | error state containing the                 |
/// |          |                                                     | ara::core::ErrorCode from the Result       |
/// |          |                                                     | returned by the continuation.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when passed to then() and doesn't block when Future is ready. The continuation will return a Result instance which contains an integer value. The then() will return a Future instance which holds an integer.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsResult_WithFutureIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | where the continuation returns a Result instance    | Future object. It will be executed when the|
/// |          | which contains an integer value.                    | Future is ready, but since the Future is   |
/// |          |                                                     | already ready,the continuation will execute|
/// |          |                                                     | immediately without blocking.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed  immediately  | The continuation is executed  without any  |
/// |          | (non-blocking) when the Future is already ready.    | delay since the Future is ready.The        |
/// |          |                                                     | continuation will return a Result instance |
/// |          |                                                     | containing the integer value.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds the integer value from the      | object that contains the integer value     |
/// |          | Result instance returned by the continuation.       | (12+8) extracted from the Result instance  |
/// |          |                                                     | returned by the continuation.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when passed to then() and doesn't block when Future is ready. The continuation will return a Result instance which holds an ara::core::ErrorCode. The then() will return a Future instance which holds an Result's ara::core::ErrorCode.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsResultError_WithFutureIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an ara::core::ErrorCode.| The Future object is created and holds the |
/// |          |                                                     | ara::core::ErrorCode.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function.  | The continuation is registered with the    |
/// |          | Where the continuation returns an instance of Result| Future object. It will be executed when the|
/// |          | which holds ara::core::ErrorCode.                   | Future is ready, but since the Future is   |
/// |          |                                                     | already ready,the continuation will execute|
/// |          |                                                     | immediately without blocking.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed  immediately  | The continuation is executed without any   |
/// |          | (non-blocking) when the Future is already ready.    | delay since the Future is ready. The       |
/// |          |                                                     | continuation will return a Result instance |
/// |          |                                                     | containing the ara::core::ErrorCode.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds the ara::core::ErrorCode from   | object that contains ara::core::ErrorCode  |
/// |          | the Result instance returned by the continuation.   | extracted from the Result instance returned|
/// |          |                                                     | by the continuation.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when passed to then() and doesn't block when Future is not ready. The continuation will return an integer value. The then() will return a Future instance which holds an integer.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<T, E>)>>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsInteger_WithFutureIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created and holds the |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function.  | The continuation is registered with the    |
/// |          |                                                     | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed immediately   | The continuation is executed when the      |
/// |          | when the Future is already ready.                   | future is ready and returns an integer     |
/// |          |                                                     | value.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds integer value from the Result   | object that contains the integer value     |
/// |          | returned by the continuation.                       | returned by the continuation.              |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when passed to then() and doesn't block when Future is ready. The continuation will return an integer value. The then() will return a Future instance which holds an integer.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<T, E>)>>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsInteger_WithFutureIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created and holds the |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function.  | The continuation is registered with the    |
/// |          | The continuation will return an integer value.      | Future object                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed immediately   | The continuation is executed without any   |
/// |          | when the Future is ready.                           | delay since the Future is ready.           |
/// |          |                                                     | The continuation returns an integer value. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds integer value from the Result   | object that contains the integer value     |
/// |          | returned by the continuation.                       | returned by the continuation.              |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when passed to then() and doesn't block when Future is not ready. The continuation will return an std::string value. The then() will return a Future instance which holds a string.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsString)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an string value.        | The Future object is created and holds the |
/// |          |                                                     | string value.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function.  | The continuation is registered with the    |
/// |          | The continuation will return an std::string value.  | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The continuation is executed when Future is|
/// |          | Future becomes ready.                               | ready, and it returns an std::string value.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds std::string value returned by   | object that contains the std::string value |
/// |          | the continuation.                                   | returned by the continuation.              |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when passed to then() and doesn't block when Future is not ready. The continuation called by a future of integer will return an std::string value. The then() will return a Future instance which holds a string.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsString_WithFutureOfIntType)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no value |
/// |          | specialization) of integer type.                    | (void specialization) of integer type.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the    |
/// |          | which returns an std::string.                       | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The continuation is executed when Future is|
/// |          | Future becomes ready.                               | ready, and it returns an std::string value.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds std::string value returned by   | object that contains the std::string value |
/// |          | the continuation.                                   | returned by the continuation.              |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when passed to then() and doesn't block when Future is not ready. The continuation called by a future of integer will return nothing (void). The then() will return a void specialization of Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> Future<void, E>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsNothing_WithFutureIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no value |
/// |          | specialization) of integer type.                    | (void specialization) of integer type.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the    |
/// |          | which returns nothing (void).                       | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The continuation is executed when Future is|
/// |          | Future becomes ready.                               | ready. Since the continuation returns void |
/// |          |                                                     | (nothing), there's no value to be returned.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance with a void specialization.                | object with void specialization,indicating |
/// |          |                                                     | that the continuation has been successfully|
/// |          |                                                     | registered.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds when passed to then() and doesn't block when Future is not ready. The continuation will return a nothing (void). The then() will return a void specialization of Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> Future<void, E>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsNothing_WithFutureIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which returns nothing (void).                       | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Set the value of the Future object to void          | The Future object is now ready with the    |
/// |          | (ara::core::Void) to indicate it is ready.          | value set to void (ara::core::Void).       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if the continuation is executed immediately   | The continuation is executed without any   |
/// |          | (non-blocking) when the Future is ready.            | delay since the Future is ready. The       |
/// |          |                                                     | continuation returns nothing (void).       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance with a void specialization.                | object with a void specialization,         |
/// |          |                                                     | indicating that the continuation has been  |
/// |          |                                                     | successfully registered.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds when passed immediately by another then() method and doesn't block when Future is not ready. The test should ensure that the continuations are non-blocking, meaning they execute immediately when their respective Futures are ready, without causing any delay or blocking behavior.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<T, E>)>>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsInteger_WithChainOfThenExecutions)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which returns modified integer value.               | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Register a second continuation using another then() | The second continuation is registered with |
/// |          | function on the result of first then() which further| the Future object returned by first then() |
/// |          | modifies the integer value.                         | but it is not immediately executed.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Set the value of the Future object to an integer    | The Future object is now ready with the    |
/// |          | value and check if first continuation is executed   | integer value. The first continuation is   |
/// |          | immediately.                                        | executed without any delay. It returns a   |
/// |          |                                                     | modified integer value.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if the second continuation is executed        | The second continuation is executed without|
/// |          | immediately (non-blocking) when the Future is ready.| any delay since the Future is ready.It     |
/// |          |                                                     | further modifies the integer value.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Verify that the second then() function returns a new| The second then() function returns a new   |
/// |          | Future instance that holds the final modified       | Future object that contains the final      |
/// |          | integer value.                                      | modified integer value, after all the      |
/// |          |                                                     | continuation has been successfully         |
/// |          |                                                     | registered.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds when Promise is satisfied by SetError().
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsFuture_WithFutureHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Promise object with an integer value and   | The Promise object is created with an      |
/// |          | Get a Future object from the Promise.               | integer value and The Future object is     |
/// |          |                                                     | obtained successfully from the Promise.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Set an Error code using Promise.SetError().         | The Promise is satisfied with an error code|
/// |          | Check if the continuation is executed when the      | set. The continuation is executed when the |
/// |          | Promise is satisfied with an error code.            | Promise is satisfied with the error code.  |
/// |          |                                                     | The continuation returns a new future      |
/// |          |                                                     | instance containing the error code set by  |
/// |          |                                                     | Promise.SetError().                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Register a continuation using the then() function on| The continuation is registered with the,   |
/// |          | the future object.                                  | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds the error code set by           | object that contains the error code set by |
/// |          | Promise.SetError().                                 | Promise.SetError().                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, then_CallbackReturnsFuture_WithFutureHasError) {
    p1_instance.SetError(ara::core::CoreErrc::kInvalidMetaModelPath);

    auto result_future = f1_instance.then([&](ara::core::Future<int> f) { return f; });

    EXPECT_EQ(ara::core::CoreErrc::kInvalidMetaModelPath, result_future.GetResult().Error());
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds when it throws an exception. The then() will return a Future instance which holds the exception result. The continuation throws an exception, which should be captured by the then() function and stored in the returned Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureException, then_CallbackThrowsException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with an integer value.       | The Future object is created with an       |
/// |          |                                                     | integer value.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which throws an exception.                          | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Set the value of the Future object to an integer    | The Future object is now ready with the    |
/// |          | value and Check if the continuation is executed when| integer value set.The continuation is      |
/// |          | the Future becomes ready.                           | executed when the Future is ready, but it  |
/// |          |                                                     | throws an exception during its execution.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds exceptional result (exception   | object that captures the exceptional result|
/// |          | thrown by the continuation).                        | which is the exception thrown by the       |
/// |          |                                                     | continuation.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | This test is done for multiple possible execeptions.| The then() function returns a new Future   |
/// |          |                                                     | with the corresponding exceptions and/or   |
/// |          |                                                     | error.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

    // tests handle_exception()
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds when called by a void specialization of Future and doesn't block when Future is not ready. The then() will return a Future instance which holds an integer.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsFuture_WithFutureVoidIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | returns a new Future instance containing an integer | Future object but it is not immediately    |
/// |          | value.                                              | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Set the value of the Future object to an integer    | The Future object is now ready with the    |
/// |          | value and Check if the continuation is executed when| integer value set.The continuation is      |
/// |          | the Future becomes ready.                           | executed when the Future is ready and it   |
/// |          |                                                     | returns a new Future instance that contains|
/// |          |                                                     | an integer value.                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds the integer value returned by   | object that contains the integer value     |
/// |          | the continuation.                                   | returned by the continuation.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds when it throws a std::future_errc::no_state error. The then() will return a Future instance which holds a future no_state error.
///
/// *Methods under Test:*
///
///     ``ara::core::Future< void , E >::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, then_CallbackReturnsFuture_WithFutureHasException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which throws a std::future_errc::no_state error.    | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The Future object is now ready with the    |
/// |          | Future becomes ready.                               | integer value set.The continuation is      |
/// |          |                                                     | executed when the Future is ready but it   |
/// |          |                                                     | throws a std::future_errc::no_state error. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance.                                           | object that captures the future no_state   |
/// |          |                                                     | error thrown by the continuation.          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and doesn't block when Future is not ready. The then() will return a void specialization of Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<void, E>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsFutureVoid_WithFutureVoidIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which returns a void specialization of Future       | Future object but it is not immediately    |
/// |          | instance.                                           | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when Future   | The continuation is executed when Future is|
/// |          | becomes ready.                                      | ready, but it returns a void specialization|
/// |          |                                                     | Indicating that it does not have a specific|
/// |          |                                                     | value to return.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance with a void specialization.                | object with a void specialization,         |
/// |          |                                                     | indicating that the continuation has been  |
/// |          |                                                     | successfully registered.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds when it throws a future error. The then() will return a void specialization of Future instance which holds future error.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, then_CallbackReturnsFutureVoid_WithFutureVoidHasException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which returns a void specialization of Future       | Future object but it is not immediately    |
/// |          | instance containing a future error.                 | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Set the exception of the Future object to an integer| The Future object is now ready with the    |
/// |          | value and Check if the continuation is executed when| integer value set.The continuation is      |
/// |          | the Future becomes ready.                           | executed when the Future is ready but it   |
/// |          |                                                     | throws a future error.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance with a void specialization, which holds the| object with a void specialization,         |
/// |          | future error thrown by the continuation.            | indicating that the continuation has been  |
/// |          |                                                     | successfully registered.The returned Future|
/// |          |                                                     | object also holds the future error thrown  |
/// |          |                                                     | by the continuation.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and will return a Future instance which contains an integer value. The then() will return a Future instance which holds an integer.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsFuture_WithFutureVoidIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which returns a a new Future instance containing an | Future object but it is not immediately    |
/// |          | integer value.                                      | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Set the value of the Future object to an integer    | The Future object is now ready with the    |
/// |          | value and Check if the continuation is executed when| integer value set.The continuation is      |
/// |          | the Future becomes ready.                           | executed when the Future is ready. It      |
/// |          |                                                     | returns a new Future instance containing   |
/// |          |                                                     | the integer value.                         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance with a void specialization, which holds the| object that contains the integer value     |
/// |          | integer value returned by the continuation.         | returned by the continuation.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and throws a std::future_errc::broken_promise error. The then() will return a void specialization of Future instance which holds a future broken_promise error.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, then_CallbackReturnsFutureVoid_WithBrokenPromiseException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which throws std::future_errc::broken_promise error | Future object but it is not immediately    |
/// |          | and returns a void specialization of Future instance| executed since the Future is not ready.    |
/// |          | containing a future broken_promise error.           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The Future object is now ready and the     |
/// |          | Future becomes ready.                               | The continuation is executed, but it throws|
/// |          |                                                     | a std::future_errc::broken_promise error.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance with a void specialization.                | object with void specialization, indicating|
/// |          |                                                     | that the continuation has been successfully|
/// |          |                                                     | registered. The returned Future object also|
/// |          |                                                     | holds future broken_promise error thrown by|
/// |          |                                                     | the continuation.                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and throws a std::future_errc::future_already_retrieved error. The then() will return a void specialization of Future instance which holds a future future_already_retrieved error.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, then_CallbackReturnsFutureVoid_WithFutureAlreadyRetrievedException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which throws future_errc::future_already_retrieved  | Future object but it is not immediately    |
/// |          | error and returns a void specialization of Future   | executed since the Future is not ready.    |
/// |          | instance containing future_already_retrieved error. |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The Future object is now ready and the     |
/// |          | Future becomes ready.                               | The continuation is executed, but it throws|
/// |          |                                                     | std::future_errc::future_already_retrieved |
/// |          |                                                     | error.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance with a void specialization.                | object with void specialization, indicating|
/// |          |                                                     | that the continuation has been successfully|
/// |          |                                                     | registered. The returned Future object also|
/// |          |                                                     | holds future future_already_retrieved error|
/// |          |                                                     | thrown by the continuation.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and throws a std::future_errc::promise_already_satisfied. The then() will return a void specialization of Future instance which holds a future promise_already_satisfied error.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, then_CallbackReturnsFutureVoid_WithPromiseAlreadySatisfiedException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which throws future_errc::promise_already_satisfied | Future object but it is not immediately    |
/// |          | error and returns a void specialization of Future   | executed since the Future is not ready.    |
/// |          | instance containing promise_already_satisfied error.|                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The Future object is now ready and the     |
/// |          | Future becomes ready.                               | The continuation is executed, but it throws|
/// |          |                                                     | std::future_errc::promise_already_satisfied|
/// |          |                                                     | error.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance with a void specialization.                | object with void specialization, indicating|
/// |          |                                                     | that the continuation has been successfully|
/// |          |                                                     | registered. The returned Future object also|
/// |          |                                                     | holds promise_already_satisfied error      |
/// |          |                                                     | thrown by the continuation.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and throws a a non-future error. The continuation will return a void specialization of Future instance which contains a future unknown_error. The then() will return a void specialization of Future instance which holds a future unknown_error.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, then_CallbackReturnsFutureVoid_WithInvalidArgumentException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which throws non-future error and returns a void    | Future object but it is not immediately    |
/// |          | specialization of Future instance containing        | executed since the Future is not ready.    |
/// |          | invalid_argument                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The Future object is now ready and the     |
/// |          | Future becomes ready.                               | The continuation is executed, but it throws|
/// |          |                                                     | an exception.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance with a void specialization.                | object with void specialization, indicating|
/// |          |                                                     | that the continuation has been successfully|
/// |          |                                                     | registered. The returned Future object also|
/// |          |                                                     | holds invalid_argument thrown by the       |
/// |          |                                                     | continuation.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds when it returns an invalid future. The then() will return a void specialization of Future instance which holds a broken_promise error.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, then_CallbackReturnsInValidFutureVoid)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which an invalid future.                            | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Set the value of the Future object to an integer    | The Future object is now ready with the    |
/// |          | value and Check if the continuation is executed when| integer value set.The continuation is      |
/// |          | the Future becomes ready.                           | executed when the Future is ready. But It  |
/// |          |                                                     | throws an invalid future (broken_promise   |
/// |          |                                                     | error).                                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance with a void specialization.                | object with void specialization, indicating|
/// |          |                                                     | that the continuation has been successfully|
/// |          |                                                     | registered. The returned Future object also|
/// |          |                                                     | holds broken_promise error since the       |
/// |          |                                                     | continuation returned an invalid future.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and returns a Result instance which contains an integer value.. The then() will return a Future instance which holds an integer.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_callbackReturnsResult_WithFutureVoidIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which returns a Result instance containing an       | Future object but it is not immediately    |
/// |          | integer value.                                      | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the continuation returns a Result       | The continuation returns a Result instance |
/// |          | instance containing an integer value.               | that contains the integer value.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance which holds the integer value from Result  | object that contains value extracted from  |
/// |          | returned by the continuation.                       | the Result instance returned by the        |
/// |          |                                                     | continuation.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and returns a Result instance which holds an ara::core::ErrorCode. The then() will return a Future instance which holds Result's ara::core::ErrorCode.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsResult_WithResultHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which returns a Result instance instance holding an | Future object but it is not immediately    |
/// |          | ara::core::ErrorCode.                               | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Set the value of the Future object to an            | The Future object is now ready with the    |
/// |          | ara::core::ErrorCode. Check if the continuation is  | ara::core::ErrorCode set. The continuation |
/// |          | executed when the Future becomes ready.             | is executed when the Future is ready.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance which holds the ara::core::ErrorCode from  | object that contains ara::core::ErrorCode  |
/// |          | the Result returned by the continuation.            | extracted from the Result instance         |
/// |          |                                                     | returned by the continuation.              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and returns a void specialization of Result instance. The then() will return a void specialization of Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsResultVoid_WithFutureIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which returns void specialization of Result instance| Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the continuation returns a void         | The continuation returns a void            |
/// |          | specialization of Result instance.                  | specialization of Result instance,         |
/// |          |                                                     | indicating no specific value to be returned|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | returns a new Future object with a void             | with a void specialization,indicating that |
/// |          | specialization.                                     | the continuation has been successfully     |
/// |          |                                                     | registered.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and returns a void specialization of Result instance which holds an ara::core::ErrorCode. The then() will return a void specialization of Future instance which holds Result's ara::core::ErrorCode.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsResultVoid_WithResultHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which returns void specialization of Result instance| Future object but it is not immediately    |
/// |          | containing an ara::core::ErrorCode.                 | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the continuation returns a void         | The continuation returns a void            |
/// |          | specialization of Result instance containing the    | specialization of Result instance,         |
/// |          | ara::core::ErrorCode.                               | instance that holds ara::core::ErrorCode.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | returns a new Future object with a void             | with a void specialization,indicating that |
/// |          | specialization.                                     | the continuation has been successfully     |
/// |          |                                                     | registered.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and will return a Result instance which contains an integer value. The then() will return a Future instance which holds an integer.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsResult_WithFutureVoidIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Set the value of the Future object to an integer    | The Future object is now ready with the    |
/// |          | value. Register a continuation using the then()     | integer value set. The continuation is     |
/// |          | function.                                           | registered with the Future object and      |
/// |          |                                                     | executed immediately as the Future already |
/// |          |                                                     | ready.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the continuation returns a void Result  | The continuation returns a Result instance |
/// |          | instance containing the integer value.              | that contains the integer value set in the |
/// |          |                                                     | Future.                                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds the integer value from the      | object that contains the integer value     |
/// |          | Result returned by the continuation.                | extracted from the Result instance returned|
/// |          |                                                     | by the continuation                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and returns a void specialization of Result instance which holds an ara::core::ErrorCode. The then() will return a void specialization of Future instance which holds Result's ara::core::ErrorCode.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsResultError_WithFutureVoidIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which returns void specialization of Result instance| Future object but it will be executed      |
/// |          | containing an ara::core::ErrorCode.                 | immediately since the Future is  ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the continuation returns a void         | The continuation returns a void            |
/// |          | specialization of Result instance containing the    | specialization of Result instance,         |
/// |          | ara::core::ErrorCode.                               | instance that holds ara::core::ErrorCode.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | returns a new Future object with a void             | with a void specialization,indicating that |
/// |          | specialization.                                     | the continuation has been successfully     |
/// |          |                                                     | registered.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and returns an integer value. The then() will return a Future instance which holds an integer.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<void, E>)>, E>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsInteger_WithFutureVoidIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Set the value of the Future object to an integer    | The Future object is now ready with the    |
/// |          | value. Register a continuation using the then()     | integer value set. The continuation is     |
/// |          | function, which returns void specialization of      | registered with the Future object but it is|
/// |          | Result instance containing an integer value.        | not immediately executed since Future is   |
/// |          |                                                     | not ready.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the continuation returns a void         | The continuation returns a void            |
/// |          | specialization of Result instance containing an     | specialization of Result instance,         |
/// |          | integer value.                                      | instance that holds an integer value.      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | object with an integer value.                       | with a void specialization,indicating that |
/// |          |                                                     | the continuation has been successfully     |
/// |          |                                                     | registered.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds and will return a Result instance which contains an integer value. The then() will return a Future instance which holds an integer.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<void, E>)>, E>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsInteger_WithFutureVoidIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no       |
/// |          | specialization).                                    | value (void specialization).               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Set the value of the Future object to an integer    | The Future object is now ready with the    |
/// |          | value. Register a continuation using the then()     | integer value set. The continuation is     |
/// |          | function.                                           | registered with the Future object and      |
/// |          |                                                     | executed immediately as the Future already |
/// |          |                                                     | ready.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the continuation returns a void Result  | The continuation returns a Result instance |
/// |          | instance containing the integer value.              | that contains the integer value set in the |
/// |          |                                                     | Future.                                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds the integer value from the      | object that contains the integer value     |
/// |          | Result returned by the continuation.                | extracted from the Result instance returned|
/// |          |                                                     | by the continuation                        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when passed to then() and doesn't block when Future is not ready. The then() will return a Future instance which holds a string.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<void, E>)>, E>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsString)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no value |
/// |          | specialization                 .                    | (void specialization).                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the    |
/// |          | which returns an std::string.                       | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The continuation is executed when Future is|
/// |          | Future becomes ready.                               | ready, and it returns an std::string value.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds std::string value returned by   | object that contains the std::string value |
/// |          | the continuation.                                   | returned by the continuation.              |
/// |          |                                                     |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation execution succeeds when passed to ``then()``, returns nothing (void) and doesn't block when Future is not ready. ``then()`` will return a void Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<void, E>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsNothing_WithFutureVoidIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no value |
/// |          | specialization).                                    | (void specialization).                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the    |
/// |          | which returns nothing (void).                       | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when the      | The continuation is executed when Future is|
/// |          | Future becomes ready.                               | ready. Since the continuation returns void |
/// |          |                                                     | (nothing), there's no value to be returned.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance with a void specialization.                | object with void specialization,indicating |
/// |          |                                                     | that the continuation has been successfully|
/// |          |                                                     | registered.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation execution succeeds when passed to ``then()``, returns nothing (void) and doesn't block when Future is not ready. ``then()`` returns a void Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<void, E>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsNothing_WithFutureVoidIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no value |
/// |          | specialization).                                    | (void specialization).                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the    |
/// |          | which returns nothing (void).                       | Future object and is executed immediately  |
/// |          |                                                     | since the Future is already ready.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed  immediately  | The continuation is executed without any   |
/// |          | (non-blocking) when the Future is already ready.    | delay since the Future is ready. The       |
/// |          |                                                     | continuation will return a void (nothing), |
/// |          |                                                     | there's no value to be returned.           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance with a void specialization.                | object with void specialization,indicating |
/// |          |                                                     | that the continuation has been successfully|
/// |          |                                                     | registered.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds when passed immediately by another then() method and doesn't block when Future is not ready. The test should ensure that the continuations are non-blocking, meaning they execute immediately when their respective Futures are ready, without causing any delay or blocking behavior.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<T, E>)>>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsInteger_WithChainOfThenExecutions)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with a void specialization.  | The Future object is created with nothing  |
/// |          |                                                     | (void specialization).                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The continuation is registered with the,   |
/// |          | which returns modified integer value.               | Future object but it is not immediately    |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Register a second continuation using another then() | The second continuation is registered with |
/// |          | function on the result of first then() which further| the Future object returned by first then() |
/// |          | modifies the integer value.                         | but it is not immediately executed.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Set the value of the Future object to an integer    | The Future object is now ready with the    |
/// |          | value and check if first continuation is executed   | integer value. The first continuation is   |
/// |          | immediately.                                        | executed without any delay. It returns a   |
/// |          |                                                     | modified integer value.                    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if the second continuation is executed        | The second continuation is executed without|
/// |          | immediately (non-blocking) when the Future is ready.| any delay since the Future is ready.It     |
/// |          |                                                     | further modifies the integer value.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Verify that the second then() function returns a new| The second then() function returns a new   |
/// |          | Future instance that holds the final modified       | Future object that contains the final      |
/// |          | integer value.                                      | modified integer value, after all the      |
/// |          |                                                     | continuation has been successfully         |
/// |          |                                                     | registered.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if continuation succeeds when Promise is satisfied by SetError(). The continuation is called by void specialization of Future instance and returns a void specialization of
///      Future instance which contains error code set by corresponding Promise.SetError(). The then() will return a Future instance which holds errorcode set by Promise.SetError().
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<void, E>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsFutureVoid_WithFutureVoidHasError)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with a void specialization.  | The Future object is created with nothing  |
/// |          |                                                     | (void specialization).                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Set an error code using the Promise.SetError()      | The error code is set in the Promise object|
/// |          | method.                                             |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Register a continuation using the then() function,  | The continuation is registered with the    |
/// |          | which returns a void specialization of Future       | Future object.                             |
/// |          | instance.                                           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if the continuation is executed when the      | The continuation is executed when the      |
/// |          | Promise is satisfied with an error.                 | Promise is satisfied with an error. The    |
/// |          | Verify that the continuation returns a void         | continuation returns a void specialization |
/// |          | specialization of Future instance containing the    | of Future instance that holds the error    |
/// |          | error code set by the Promise.                      | code set in the Promise.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(AFuturePromiseVoid, then_CallbackReturnsFutureVoid_WithFutureVoidHasError) {
    p1_instance.SetError(ara::core::CoreErrc::kInvalidMetaModelPath);

    auto result_future = f1_instance.then([&](ara::core::Future<void> f) { return f; });

    EXPECT_EQ(ara::core::CoreErrc::kInvalidMetaModelPath, result_future.GetResult().Error());
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when passed to then(), but throws an exception. then() will return a void specialization of Future instance which holds the exceptional value.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<void, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<void, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFutureVoidException, then_CallbackThrowsException)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no value |
/// |          | specialization).                                    | (void specialization).                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Set the value of the Future object to a valid value | The Future object is now ready with the    |
/// |          | or an ara::core::ErrorCode. Register a continuation | value set. The continuation is registered  |
/// |          | using the then() function which throws an exception.| with the Future object and is executed     |
/// |          |                                                     | immediately since the Future is ready.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the continuation throws an exception.   | The continuation throws an exception during|
/// |          |                                                     | its execution.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that holds the exceptional result          | object that captures the exception thrown  |
/// |          | (exception).                                        | by the continuation.                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | This test is done for multiple possible execeptions.| The then() function returns a new Future   |
/// |          |                                                     | with the corresponding exceptions and/or   |
/// |          |                                                     | error.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that copy assignment operator of void-specialized Future is disabled.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::operator=(Future const&) = delete
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, FutureVoid_CopyAssignmentForbidden)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06235`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Verify with the std::is_copy_assignable type trait  | The std::is_copy_assignable trait check    |
/// |          | check that a void Future cannot be copy-assigned.   | returns FALSE.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, FutureVoid_CopyAssignmentForbidden) {
    EXPECT_FALSE((std::is_copy_assignable<ara::core::Future<void, ara::core::ErrorCode>>::value));
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when continuation returns a future which is not ready (unset future). The calling future is ready and then() will return an unset Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsUnsetFuture_WithFutureIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with a valid value.          | The Future object is created with the valid|
/// |          |                                                     | value.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The Future object is not set with any value|
/// |          | which returns a future that is not ready (unset     | and the continuation is registered with the|
/// |          | future).                                            | Future object, but it is not immediately   |
/// |          |                                                     | executed since the future it returns is not|
/// |          |                                                     | ready.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the continuation is executed when the   | The continuation is executed when future   |
/// |          | future returned by the continuation becomes ready.  | returned by the continuation is ready.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that is not ready (unset).                 | object that is not ready, as the future    |
/// |          |                                                     | returned by continuation is also not ready.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when continuation returns a future which is not ready (unset future). The calling future is not ready and then() will return an unset Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsUnsetFuture_WithFutureIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with a valid value.          | The Future object is created with the valid|
/// |          |                                                     | value.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The Future object is not set with any value|
/// |          | which returns a future that is not ready (unset     | and the continuation is registered with the|
/// |          | future).                                            | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that is not ready (unset).                 | object that is not ready, as the future    |
/// |          | Set the value of the Future object to a valid value.| returned by continuation is also not ready.|
/// |          |                                                     | Once the value is set, The Future object is|
/// |          |                                                     | now ready.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that is not ready (unset).                 | object that is not ready, as the future    |
/// |          |                                                     | returned by continuation is also not ready.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when continuation returns a void specialization of future which is not ready (unset future). The calling future is ready and then() will return a void specialization of an unset Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsUnsetFutureVoid_WithFutureIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with a valid value.          | The Future object is created with the valid|
/// |          |                                                     | value.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The Future object is not set with any value|
/// |          | which returns a future that is not ready (unset     | and the continuation is registered with the|
/// |          | future).                                            | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that is not ready (unset).                 | object that is not ready, as the future    |
/// |          |                                                     | returned by continuation is also not ready.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if the continuation is executed when Future   | The continuation is executed when the      |
/// |          | becomes ready.                                      | future becomes ready.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Verify that the then() function returns a new void  | The then() function returns a new void     |
/// |          | specialization of Future instance that is not ready | specialization of Future instance that is  |
/// |          | (unset).                                            | not ready (unset), as the future returned  |
/// |          |                                                     | by the continuation is also not ready.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |   6      | Now, Set the value of the Future object to a valid  | Once the value is set, The Future object is|
/// |          | value.                                              | now ready. The Future object can then be   |
/// |          |                                                     | used to retrieve the result once the future|
/// |          |                                                     | returned by the continuation becomes ready.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///
/// **Test Case:** Verify that continuation succeeds when continuation returns a void specialization of future which is not ready (unset future). The calling future is not ready and then() will return a void specialization of an unset Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_CallbackReturnsUnsetFutureVoid_WithFutureIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with no value (void          | The Future object is created with no value |
/// |          | specialization).                                    | (void specialization).                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The Future object is not set with any value|
/// |          | which returns a future that is not ready (unset     | and the continuation is registered with the|
/// |          | future).                                            | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that is not ready (unset).                 | object that is not ready, as the future    |
/// |          |                                                     | returned by continuation is also not ready.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check if the continuation is executed when Future   | The continuation is executed when the      |
/// |          | becomes ready.                                      | future becomes ready.                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Verify that the then() function returns a new void  | The then() function returns a new void     |
/// |          | specialization of Future instance that is not ready | specialization of Future instance that is  |
/// |          | (unset).                                            | not ready (unset), as the future returned  |
/// |          |                                                     | by the continuation is also not ready.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Now, Set the value of the Future object to a valid  | Once the value is set, The Future object is|
/// |          | value.                                              | now ready. The Future object can then be   |
/// |          |                                                     | used to retrieve the result once the future|
/// |          |                                                     | returned by the continuation becomes ready.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when continuation returns a future which is not ready (unset future). The calling future is ready and then() will return an unset Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsUnsetFuture_WithFutureVoidIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with a valid integer value.  | The Future object is created with a valid  |
/// |          |                                                     | value.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The Future object is not set with any value|
/// |          | which returns a future that is not ready (unset     | and the continuation is registered with the|
/// |          | future).                                            | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when Future   | The continuation is executed when the      |
/// |          | returned by the continuation becomes ready.         | future returned by continuation is ready.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that is not ready (unset).                 | object that is not ready, as the future    |
/// |          |                                                     | returned by continuation is also not ready.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if the continuation is executed when Future   | The continuation is executed when the      |
/// |          | returned by the continuation becomes ready.         | future returned by continuation is ready.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Verify that the then() function returns a new void  | The then() function returns a new void     |
/// |          | specialization of Future instance that is not ready | specialization of Future instance that is  |
/// |          | (unset).                                            | not ready (unset), as the future returned  |
/// |          |                                                     | by the continuation is also not ready.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  7       | Now, Set the value of the Future object to a valid  | Once the value is set, The Future object is|
/// |          | value.                                              | now ready. The Future object can then be   |
/// |          |                                                     | used to retrieve the result once the future|
/// |          |                                                     | returned by the continuation becomes ready.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when continuation returns a future which is not ready (unset future). The calling future is not ready and then() will return an unset Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsUnsetFuture_WithFutureVoidIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with a valid integer value.  | The Future object is created with a valid  |
/// |          |                                                     | value.                                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The Future object is not set with any value|
/// |          | which returns a future that is not ready (unset     | and the continuation is registered with the|
/// |          | future).                                            | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the then() function returns a new Future| The then() function returns a new Future   |
/// |          | instance that is not ready (unset).                 | object that is not ready, as the future    |
/// |          |                                                     | returned by continuation is also not ready.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Now, Set the value of the Future object to a valid  | The Future object is now ready with the    |
/// |          | value.                                              | value set.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Check if the continuation is executed when Future   | The continuation is executed when the      |
/// |          | becomes ready.                                      | future is ready.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Verify that the then() function returns a new       | The then() function returns a new future   |
/// |          | Future instance that is not ready(unset).           | object that is not ready (unset), as the   |
/// |          |                                                     | future returned by the continuation is also|
/// |          |                                                     | not ready.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when continuation returns a a void specialization of future which is not ready (unset future). The calling future is ready and then() will return a void specialization of an unset Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsUnsetFutureVoid_WithFutureVoidIsReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with a void(nothing) value.  | The Future object is created with a void   |
/// |          |                                                     | (nothing).                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The Future object is not set with any value|
/// |          | which returns a void specialization of a future that| and the continuation is registered with the|
/// |          | is not ready (unset future).                        | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when Future   | The continuation is executed when the      |
/// |          | returned by the continuation becomes ready.         | future returned by continuation is ready.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new void  | The then() function returns a new void     |
/// |          | specialization of Future instance that is not ready | specialization ofFuture object that is not |
/// |          | (unset).                                            | ready, as the future returned by           |
/// |          |                                                     | continuation is also not ready.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Now, Set the value of the Future object to a valid  | The Future object is now ready with the    |
/// |          | value.                                              | value set.                                 |
/// |          | Check if the continuation is executed when Future   | The continuation is executed when the      |
/// |          | becomes ready.                                      | future is ready.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Verify that the then() function returns a new void  | The then() function returns a new void     |
/// |          | specialization of Future instance that is not ready | specialization of Future instance that is  |
/// |          | (unset).                                            | not ready (unset), as the future returned  |
/// |          |                                                     | by the continuation is also not ready.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that continuation succeeds when continuation returns a a void specialization of future which is not ready(unset future). The calling future is ready and then() will return a void specialization of an unset Future instance.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_CallbackReturnsUnsetFutureVoid_WithFutureVoidIsNotReady)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with a void(nothing) value.  | The Future object is created with a void   |
/// |          |                                                     | (nothing).                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Register a continuation using the then() function,  | The Future object is not set with any value|
/// |          | which returns a void specialization of a future that| and the continuation is registered with the|
/// |          | is not ready (unset future).                        | Future object, but it is not immediately   |
/// |          |                                                     | executed since the Future is not ready.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Check if the continuation is executed when Future   | The continuation is executed when the      |
/// |          | returned by the continuation becomes ready.         | future returned by continuation is ready.  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the then() function returns a new void  | The then() function returns a new void     |
/// |          | specialization of Future instance that is not ready | specialization ofFuture object that is not |
/// |          | (unset).                                            | ready, as the future returned by           |
/// |          |                                                     | continuation is also not ready.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Set the value of the Future object to a valid value.| The Future object is now ready with the    |
/// |          |                                                     | value set.                                 |
/// |          | Now, Check if the continuation is executed when     | The continuation is executed when the      |
/// |          | Future becomes ready.                               | future is ready.                           |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Verify that the then() function returns a new void  | The then() function returns a new void     |
/// |          | specialization of Future instance that is not ready | specialization of Future instance that is  |
/// |          | (unset).                                            | not ready (unset), as the future returned  |
/// |          |                                                     | by the continuation is also not ready.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that then() calls ara::core::Abort() when accessed with invalid future.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<T, E>)>>``
///
///     ``then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_WithInvalidFuture_Aborts)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  Setup   | Create an invalid Future object of type integer.    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Call the then() function on the invalid Future      | The then() function should detect that the |
/// |          | object.                                             | Future is invalid and call Abort method.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the Abort method is called when then()  | The Abort method should be called,         |
/// |          | is accessed with an invalid future.                 | indicating that the invalid future cannot  |
/// |          |                                                     | be used with then().                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, then_WithInvalidFuture_Aborts) {
    signal(SIGABRT, &abort_handler);
    ara::core::Future<int> invalid_future;
    int value = 12;

    EXPECT_DEATH({ invalid_future.then([&](ara::core::Future<int> f) { return f; }); },
        "\\[core-types\\]\\[Future<T>\\]\\[FATAL\\] then\\(\\) returning a Future<T> called on an invalid Future instance");

    EXPECT_DEATH(
        {
            invalid_future.then([&](ara::core::Future<int> f) {
                f.wait();
                value = 1;
            });
        },
        "\\[core-types\\]\\[Future<T>\\]\\[FATAL\\] then\\(\\) returning a Future<void> called on an invalid Future instance");

    EXPECT_DEATH(
        {
            invalid_future.then([&](ara::core::Future<int> f) {
                (void)f;
                return value;
            });
        },
        "\\[core-types\\]\\[Future<T>\\]\\[FATAL\\] then\\(\\) returning a Value called on an invalid Future instance");

    EXPECT_DEATH(
        {
            invalid_future.then([&](ara::core::Future<int> f) {
                (void)f;
                return ara::core::Result<int>::FromValue(value);
            });
        },
        "\\[core-types\\]\\[Future<T>\\]\\[FATAL\\] then\\(\\) returning a Result called on an invalid Future instance");
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that then() does not invoke the continuation when the future is ready.
///
/// *Methods under Test:*
///
///     ``ara::core::Future::then(F&& func) -> Future<void, E>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromise, then_readyFuture_NoContinuationInvoked)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with int.                    | The Future object is created with value 1. |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Set state of the continuation to invoked            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Call the then() function on the invalid Future      | The then() function should set the         |
/// |          | object.                                             | continuation to a function that aborts.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify that the Abort method is not called          | The test does not abort.                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(AFuturePromise, then_readyFuture_NoContinuationInvoked) {
    p1_instance.set_value(1);
    p1_instance.extra_state_->continuation_invoked_ = true;

    EXPECT_NO_FATAL_FAILURE({
        f1_instance.then([](ara::core::Future<int> f) {
            (void)f;
            ara::core::Abort("Continuation was called");
        });
    });
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that then() successfully calls Abort when accessed with invalid future for the void-specialized Future class.
///
/// *Methods under Test:*
///
///     ``ara::core::Future<void>::then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(AFuturePromiseVoid, then_WithInvalidFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_06231`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Future object with void (nothing).         | The Future object is created with no value.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Call the then() function on the invalid Future      | The then() function should detect that the |
/// |          | object.                                             | Future is invalid and call Abort method.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify that the Abort method is called when then()  | The Abort method should be called,         |
/// |          | is accessed with an invalid future.                 | indicating that the invalid future cannot  |
/// |          |                                                     | be used with then().                       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(AFuturePromiseVoid, then_WithInvalidFuture) {
    signal(SIGABRT, &abort_handler);
    ara::core::Future<void> invalid_future;
    int value = 12;

    EXPECT_DEATH({ invalid_future.then([&](ara::core::Future<void> f) { return f; }); },
        "\\[core-types\\]\\[Future<void>\\]\\[FATAL\\] then\\(\\) returning a Future<void> called on an invalid Future instance");

    EXPECT_DEATH(
        {
            invalid_future.then([&](ara::core::Future<void> f) {
                f.wait();
                value = 1;
            });
        },
        "\\[core-types\\]\\[Future<void>\\]\\[FATAL\\] then\\(\\) called on an invalid Future instance");

    EXPECT_DEATH(
        {
            invalid_future.then([&](ara::core::Future<void> f) {
                (void)f;
                return value;
            });
        },
        "\\[core-types\\]\\[Future<void>\\]\\[FATAL\\] then\\(\\) returning a ValueType called on an invalid Future instance");

    EXPECT_DEATH(
        {
            invalid_future.then([&](ara::core::Future<void> f) {
                (void)f;
                return ara::core::Result<int>::FromValue(value);
            });
        },
        "\\[core-types\\]\\[Future<void>\\]\\[FATAL\\] then\\(\\) returning a Result called on an invalid Future instance");
}

} // namespace core_future_ut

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
    ~FutureConcurrency() {}
  

    void RunTestWithoutContinuationSingleThreaded() {
        db_ << "RunTestWithoutContinuationSingleThreaded...\n";
        first_promise_ptr_ = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr_;
        auto future = first_promise.get_future();
        first_promise.set_value(42);

        db_ << "Checking for readiness & value...\n";
        auto status = future.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db_ << "Getting result...\n";
            EXPECT_EQ(future.GetResult().Value(), 42);
        }
        first_promise_ptr_.reset(nullptr);
    }

    void RunTestWithoutContinuation() {
        db_ << "RunTestWithoutContinuation...\n";
        first_promise_ptr_ = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr_;
        auto future = first_promise.get_future();

        thread_ = std::make_unique<std::thread>([&]() {
            db_ << "Setting promise...\n";
            first_promise.set_value(42);
        });

        db_ << "Checking for readiness & value...\n";
        auto status = future.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db_ << "Getting result...\n";
            EXPECT_EQ(future.GetResult().Value(), 42);
        }
        thread_->join();
        thread_.reset(nullptr);
        first_promise_ptr_.reset(nullptr);
    }

    void RunTest() {
        db_ << "RunTest...\n";
        first_promise_ptr_ = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr_;
        auto future = first_promise.get_future();

        thread_ = std::make_unique<std::thread>([&]() {
            db_ << "Setting promise...\n";
            first_promise.set_value(42);
        });

        db_ << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db_ << "In continuation...\n";
            return future.GetResult();
        });

        db_ << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db_ << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread_->join();
        thread_.reset(nullptr);
        first_promise_ptr_.reset(nullptr);
    }

    void RunTestPromiseOnStack() {
        db_ << "RunTestPromiseOnStack...\n";
        ara::core::Promise<int> first_promise;
        auto future = first_promise.get_future();

        thread_ = std::make_unique<std::thread>([&]() {
            db_ << "Setting promise...\n";
            first_promise.set_value(42);
        });

        db_ << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db_ << "In continuation...\n";
            return future.GetResult();
        });

        db_ << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db_ << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread_->join();
        thread_.reset(nullptr);
        first_promise_ptr_.reset(nullptr);
    }

    void RunTestDeleteAfterSetValue() {
        db_ << "RunTestDeleteAfterSetValue...\n";
        first_promise_ptr_ = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr_;
        auto future = first_promise.get_future();
        
        thread_ = std::make_unique<std::thread>([&]() {
            db_ << "Setting promise...\n";
            first_promise.set_value(42);
            first_promise_ptr_.reset();
        });
        
        db_ << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db_ << "In continuation...\n";
            return future.GetResult();
        });

        db_ << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db_ << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread_->join();
        thread_.reset(nullptr);
        first_promise_ptr_.reset(nullptr);
    }

    void RunTestDeleteAfterSetValueGetInContinuation() {
        db_ << "RunTestDeleteAfterSetValueGetInContinuation...\n";
        first_promise_ptr_ = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr_;
        auto future = first_promise.get_future();

        thread_ = std::make_unique<std::thread>([&]() {
            db_ << "Setting promise...\n";
            first_promise.set_value(42);
            first_promise_ptr_.reset();
        });

        db_ << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db_ << "In continuation...\n";
            return future.get();
        });

        db_ << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db_ << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread_->join();
        thread_.reset(nullptr);
        first_promise_ptr_.reset(nullptr);
    }

    void RunTestWithMoveConstructor() {
        db_ << "RunTestWithMoveConstructor...\n";
        first_promise_ptr_ = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr_;
        auto future = first_promise.get_future();

        thread_ = std::make_unique<std::thread>([&]() {
            db_ << "Setting promise...\n";
            ara::core::Promise<int> second_promise{std::move(first_promise)};
            second_promise.set_value(42);
        });

        db_ << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db_ << "In continuation...\n";
            return future.GetResult();
        });

        db_ << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db_ << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread_->join();
        thread_.reset(nullptr);
        first_promise_ptr_.reset(nullptr);
    }

    void RunTestWithMoveConstructorWithoutContinuation() {
        db_ << "RunTestWithMoveConstructorWithoutContinuation...\n";
        first_promise_ptr_ = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr_;
        auto future = first_promise.get_future();

        thread_ = std::make_unique<std::thread>([&]() {
            db_ << "Setting promise...\n";
            ara::core::Promise<int> second_promise{std::move(first_promise)};
            second_promise.set_value(42);
        });

        db_ << "Checking for readiness & value...\n";
        auto status = future.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db_ << "Getting result...\n";
            EXPECT_EQ(future.GetResult().Value(), 42);
        }
        thread_->join();
        thread_.reset(nullptr);
        first_promise_ptr_.reset(nullptr);
    }

    void RunTestWithMoveAssignment() {
        db_ << "RunTestWithMoveAssignment...\n";
        first_promise_ptr_ = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr_;
        auto future = first_promise.get_future();

        thread_ = std::make_unique<std::thread>([&]() {
            db_ << "Setting promise...\n";
            ara::core::Promise<int> second_promise = std::move(first_promise);
            second_promise.set_value(42);
        });

        db_ << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db_ << "In continuation...\n";
            return future.GetResult();
        });

        db_ << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db_ << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread_->join();
        thread_.reset(nullptr);
        first_promise_ptr_.reset(nullptr);
    }

    void RunTestCallbackReturnsFuture() {
        db_ << "RunTest...\n";
        first_promise_ptr_ = std::make_unique<ara::core::Promise<int>>();
        ara::core::Promise<int>& first_promise = *first_promise_ptr_;
        auto future = first_promise.get_future();

        thread_ = std::make_unique<std::thread>([&]() {
            db_ << "Setting promise...\n";
            first_promise.set_value(42);
        });

        db_ << "Setting continuation...\n";
        auto result = future.then([&](ara::core::Future<int> future) {
            db_ << "In continuation...\n";
            return future;
        });

        db_ << "Checking for readiness & value...\n";
        auto status = result.wait_for(std::chrono::seconds(10));
        EXPECT_EQ(status, ara::core::future_status::kReady);
        if (status == ara::core::future_status::kReady) {
            db_ << "Getting result...\n";
            auto r = result.GetResult();
            if (r.HasValue()) {
                EXPECT_EQ(r.Value(), 42);
            } else {
                EXPECT_EQ(r.Error(), ara::core::future_errc::broken_promise);
                FAIL();
            }
        }
        thread_->join();
        thread_.reset(nullptr);
        first_promise_ptr_.reset(nullptr);
    }

    std::unique_ptr<std::thread> thread_;
    std::unique_ptr<ara::core::Promise<int>> first_promise_ptr_;

    const size_t iterations_ = 10000;
    DebugStream db_;
};

namespace core_future_ut {

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of a Future instance without any continuation set in **single-threaded** context.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::wait_for(std::chrono::duration<Rep, Period> const& timeout_duration) const
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Future::GetResult() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(FutureConcurrency, RunTestWithoutContinuationSingleThreaded)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00336` & :need:`SWS_CORE_00329`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Promise and an associated Future of integer| The Promise and Future objects are created |
/// |          | type.                                               | successfully.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Set a value in the Promise (42).                    | The Promise is fulfilled with the specified|
/// |          |                                                     | value (42).                                |
/// |          | Retrieve the value from the Future using            | The future.get() call retrieves the value  |
/// |          | future.get().                                       | from the Future without blocking, as it is |
/// |          |                                                     | a single-threaded context.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Verify using assertion, that the value retrieved    | Expect call should match the set value (42)|
/// |          | from the Future matches the expected value (42).    | indicating that the value is retrieved from|
/// |          |                                                     | the Future without blocking, as it is      |
/// |          |                                                     | a single-threaded context.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(FutureConcurrency, RunTestWithoutContinuationSingleThreaded) {
    for (size_t i = 0; i < iterations_; i++) {
        db_ << "Iteration " << i << ":\n";
        RunTestWithoutContinuationSingleThreaded();
    }
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of a Future instance without any continuation set in **multi-threaded** context.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Future::wait_for(std::chrono::duration<Rep, Period> const& timeout_duration) const
///   :project: ara-core
///   :outline:
///
/// .. doxygenfunction:: ara::core::Future::GetResult() noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(FutureConcurrency, RunTestWithoutContinuation)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00336` & :need:`SWS_CORE_00329`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Promise and an associated Future of integer| The Promise and Future objects are created |
/// |          | type.                                               | successfully.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a separate thread to set a value (42) in the | The Thread is created successfully & starts|
/// |          | Promise.                                            | execution. The Promise is fulfilled with   |
/// |          |                                                     | the specified value (42).                  |
/// |          | The main thread waits for the separate Thread to    | The main thread waits and the value is set |
/// |          | complete its execution.                             | in the Promise before attempting to        |
/// |          |                                                     | retrieve it from the Future.               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Retrieve the value from the Future.                 | The future.get() call blocks main thread   |
/// |          |                                                     | until the Future becomes ready,            |
/// |          |                                                     | which happens when the value is set in the |
/// |          |                                                     | Promise by separate thread.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify using assertion, that the value retrieved    | Expect call should match the set value (42)|
/// |          | from the Future matches the expected value (42).    | indicating that the value is retrieved from|
/// |          |                                                     | the Future after seting the value from     |
/// |          |                                                     | different thread, as it is a multi-threaded|
/// |          |                                                     | context.                                   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(FutureConcurrency, RunTestWithoutContinuation) {
    for (size_t i = 0; i < iterations_; i++) {
        db_ << "Iteration " << i << ":\n";
        RunTestWithoutContinuation();
    }
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``then()`` function in a **multi-threaded** context.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(FutureConcurrency, then_RunTest)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Promise and an associated Future of integer| The Promise and Future objects are created |
/// |          | type.                                               | successfully.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a separate thread to set a value (42) in the | The Thread is created successfully & starts|
/// |          | Promise.                                            | execution. The Promise is fulfilled with   |
/// |          |                                                     | the specified value (42).                  |
/// |          | Create a continuation using future.then() to be     | The continuation is registered with the    |
/// |          | executed when the Future is ready.                  | Future and it will execute when the Future |
/// |          |                                                     | becomes ready.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | The main thread waits for the thread to complete its| The main thread waits. The value is set in |
/// |          | execution.                                          | the Promise before attempting to execute   |
/// |          |                                                     | the continuation.                          |
/// |          | Retrieve the value from the Future.                 | The future.get() call blocks main thread   |
/// |          |                                                     | until the Future becomes ready,            |
/// |          |                                                     | which happens when the value is set in the |
/// |          |                                                     | Promise by separate thread.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify using assertion, that the value retrieved    | Expect call should match the set value (42)|
/// |          | from the Future matches the expected value (42).    | indicating that the value is retrieved from|
/// |          |                                                     | the Future.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | If there was an error while executing the           | If the continuation encounters an error,   |
/// |          | continuation, the test case will fail.              | the test case fails, and an error message  |
/// |          |                                                     | is logged.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(FutureConcurrency, then_RunTest) {
    for (size_t i = 0; i < iterations_; i++) {
        db_ << "Iteration " << i << ":\n";
        RunTest();
    }
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``then()`` in **multi-threaded** context when corresponding Promise is created on stack memory.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(FutureConcurrency, then_RunTestPromiseOnStack)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Promise and an associated Future of integer| The Promise and Future objects are created |
/// |          | type.                                               | successfully.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a separate thread to set a value (42) in the | The Thread is created successfully & starts|
/// |          | Promise.                                            | execution. The Promise is fulfilled with   |
/// |          |                                                     | the specified value (42).                  |
/// |          | Create a continuation using future.then() to be     | The continuation is registered with the    |
/// |          | executed when the Future is ready.                  | Future and it will execute when the Future |
/// |          |                                                     | becomes ready.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | The main thread waits for the thread to complete its| The main thread waits. The value is set in |
/// |          | execution.                                          | the Promise before attempting to execute   |
/// |          |                                                     | the continuation.                          |
/// |          | The continuation is executed when the Future is     | The continuation is executed, it retrieves |
/// |          | ready, and it Retrieve the value from the Future.   | the value (42) from the Future.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify using assertion, that the value retrieved    | Expect call should match the set value (42)|
/// |          | from the Future matches the expected value (42).    | indicating that the value is retrieved from|
/// |          |                                                     | the Future.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | If there was an error while executing the           | If the continuation encounters an error,   |
/// |          | continuation, the test case will fail.              | the test case fails, and an error message  |
/// |          |                                                     | is logged.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(FutureConcurrency, then_RunTestPromiseOnStack) {
    for (size_t i = 0; i < iterations_; i++) {
        db_ << "Iteration " << i << ":\n";
        RunTestPromiseOnStack();
    }
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``then()`` in **multi-threaded** context when a Promise is deleted after its Future is satisfied.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(FutureConcurrency, then_RunTestDeleteAfterSetValue)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Promise and an associated Future of integer| The Promise and Future objects are created |
/// |          | type.                                               | successfully.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a separate thread to set a value (42) in the | The Thread is created successfully & starts|
/// |          | Promise.                                            | execution. The Promise is fulfilled with   |
/// |          |                                                     | the specified value (42).                  |
/// |          | Delete the Promise after setting its value inside   | The Promise object is deleted, but the     |
/// |          | the thread.                                         | value (42) remains stored in the Future.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a continuation using future.then() to be     | The continuation is registered with the    |
/// |          | executed when the Future is ready.                  | Future and it will execute when the Future |
/// |          |                                                     | becomes ready.                             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | The main thread waits for the thread to complete its| The main thread waits. The value is set in |
/// |          | execution.                                          | the Promise before attempting to execute   |
/// |          |                                                     | the continuation.                          |
/// |          | The continuation is executed when the Future is     | The continuation is executed, it retrieves |
/// |          | ready, and it Retrieve the value from the Future.   | the value (42) from the Future.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | Verify using assertion, that the value retrieved    | Expect call should match the set value (42)|
/// |          | from the Future matches the expected value (42).    | indicating that the value is retrieved from|
/// |          |                                                     | the Future.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | If there was an error while executing the           | If the continuation encounters an error,   |
/// |          | continuation, the test case will fail.              | the test case fails, and an error message  |
/// |          |                                                     | is logged.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(FutureConcurrency, then_RunTestDeleteAfterSetValue) {
    for (size_t i = 0; i < iterations_; i++) {
        db_ << "Iteration " << i << ":\n";
        RunTestDeleteAfterSetValue();
    }
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``then()`` in **multi-threaded** context when a Promise is deleted after its Future is satisfied and ``get()`` is called inside the continuation.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<T, E>)>>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(FutureConcurrency, then_RunTestDeleteAfterSetValueGetInContinuation)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Promise and an associated Future of integer| The Promise and Future objects are created |
/// |          | type.                                               | successfully.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a separate thread to set a value (42) in the | The Thread is created successfully & starts|
/// |          | Promise.                                            | execution. The Promise is fulfilled with   |
/// |          |                                                     | the specified value (42).                  |
/// |          | Delete the Promise after setting its value inside   | The Promise object is deleted, but the     |
/// |          | the thread.                                         | value (42) remains stored in the Future.   |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a continuation using future.then() to be     | The continuation is registered with the    |
/// |          | executed when the Future is ready.                  | Future and it will execute when the Future |
/// |          |                                                     | becomes ready.                             |
/// |          | The continuation is executed when the Future is     | The continuation is executed, it retrieves |
/// |          | ready, and it Retrieve the value from the Future.   | the value (42) from the Future.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify using assertion, that the value retrieved    | Expect call should match the set value (42)|
/// |          | from the Future matches the expected value (42).    | indicating that the value is retrieved from|
/// |          |                                                     | the Future.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | If there was an error while executing the           | If the continuation encounters an error,   |
/// |          | continuation, the test case will fail.              | the test case fails, and an error message  |
/// |          |                                                     | is logged.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Wait for the Future to become ready and check its   | The Future becomes ready, and its status is|
/// |          | status.                                             |  checked to ensure it is ready.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(FutureConcurrency, then_RunTestDeleteAfterSetValueGetInContinuation) {
    for (size_t i = 0; i < iterations_; i++) {
        db_ << "Iteration " << i << ":\n";
        RunTestDeleteAfterSetValueGetInContinuation();
    }
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``then()`` in **multi-threaded** context when Promise is moved before Future is satisfied.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(FutureConcurrency, then_RunTestWithMoveConstructor)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Promise and an associated Future of integer| The Promise and Future objects are created |
/// |          | type.                                               | successfully.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a separate thread to set a value (42) in the | The Thread is created successfully & starts|
/// |          | Promise.                                            | execution. The Promise is fulfilled with   |
/// |          |                                                     | the specified value (42).                  |
/// |          | Inside the thread, create a new Promise using the   | The new Promise (second_promise) takes     |
/// |          | move constructor to transfer ownership from         | ownership of the value and state from the  |
/// |          | first_promise to second_promise. Then Set the value | original first_promise. The value 42 is set|
/// |          | 42 in the second_promise.                           | in the second_promise.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a continuation using future.then() to be     | The continuation is registered with the    |
/// |          | executed when the Future is ready.                  | Future and it will execute when the Future |
/// |          |                                                     | becomes ready.                             |
/// |          | The continuation is executed when the Future is     | The continuation is executed, it retrieves |
/// |          | ready, and it Retrieve the value from the Future.   | the value (42) from the Future.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify using assertion, that the value retrieved    | Expect call should match the set value (42)|
/// |          | from the Future matches the expected value (42).    | indicating that the value is retrieved from|
/// |          |                                                     | the Future.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | If there was an error while executing the           | If the continuation encounters an error,   |
/// |          | continuation, the test case will fail.              | the test case fails, and an error message  |
/// |          |                                                     | is logged.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  6       | Wait for the Future to become ready and check its   | The Future becomes ready, and its status is|
/// |          | status.                                             |  checked to ensure it is ready.            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(FutureConcurrency, then_RunTestWithMoveConstructor) {
    for (size_t i = 0; i < iterations_; i++) {
        db_ << "Iteration " << i << ":\n";
        RunTestWithMoveConstructor();
    }
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``then()`` in **multi-threaded** context when Promise is moved before Future is satisfied.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(FutureConcurrency, RunTestWithMoveConstructorWithoutContinuation)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Promise and an associated Future of integer| The Promise and Future objects are created |
/// |          | type.                                               | successfully.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a separate thread to set a value (42) in the | The Thread is created successfully & starts|
/// |          | Promise.                                            | execution. The Promise is fulfilled with   |
/// |          |                                                     | the specified value (42).                  |
/// |          | Inside the thread, create a new Promise using the   | The new Promise (second_promise) takes     |
/// |          | move constructor to transfer ownership from         | ownership of the value and state from the  |
/// |          | first_promise to second_promise. Then Set the value | original first_promise. The value 42 is set|
/// |          | 42 in the second_promise.                           | in the second_promise.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Wait for the Future to become ready and check its   | The Future becomes ready, and its status is|
/// |          | status using wait_for.                              | checked to ensure it is ready.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify using assertion, that the value retrieved    | Expect call should match the set value (42)|
/// |          | from the Future matches the expected value (42).    | indicating that the value is retrieved from|
/// |          |                                                     | the Future.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(FutureConcurrency, RunTestWithMoveConstructorWithoutContinuation) {
    for (size_t i = 0; i < iterations_; i++) {
        db_ << "Iteration " << i << ":\n";
        RunTestWithMoveConstructorWithoutContinuation();
    }
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of then() in multithreaded context when Promise is moved before Future is satisfied.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type, typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(FutureConcurrency, then_RunTestWithMoveAssignment)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Promise and an associated Future of integer| The Promise and Future objects are created |
/// |          | type.                                               | successfully.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a separate thread to set a value (42) in the | The Thread is created successfully & starts|
/// |          | Promise.                                            | execution. The Promise is fulfilled with   |
/// |          |                                                     | the specified value (42).                  |
/// |          | Inside the thread, create a new Promise using the   | The new Promise (second_promise) takes     |
/// |          | move constructor to transfer ownership from         | ownership of the value and state from the  |
/// |          | first_promise to second_promise. Then Set the value | original first_promise. The value 42 is set|
/// |          | 42 in the second_promise.                           | in the second_promise.                     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Wait for the Future to become ready and check its   | The Future becomes ready, and its status is|
/// |          | status using wait_for.                              | checked to ensure it is ready.             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify using assertion, that the value retrieved    | Expect call should match the set value (42)|
/// |          | from the Future matches the expected value (42).    | indicating that the value is retrieved from|
/// |          |                                                     | the Future.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(FutureConcurrency, then_RunTestWithMoveAssignment) {
    for (size_t i = 0; i < iterations_; i++) {
        db_ << "Iteration " << i << ":\n";
        RunTestWithMoveAssignment();
    }
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of then() in multithreaded context with callback returning another valid future.
///
/// *Methods under Test:*
///
///     ``then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)>``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST_F(FutureConcurrency, then_RunTestCallbackReturnsFuture)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_CORE_00331`
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create a Promise and an associated Future of integer| The Promise and Future objects are created |
/// |          | type.                                               | successfully.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a separate thread to set a value (42) in the | The Thread is created successfully & starts|
/// |          | Promise.                                            | execution. The Promise is fulfilled with   |
/// |          |                                                     | the specified value (42).                  |
/// |          | Inside the thread, set the value 42 in the Promise. | The value 42 is set in the Promise.        |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create a continuation using future.then() to be     | The continuation is registered with the    |
/// |          | executed when the Future is ready.                  | Future and it will execute when the Future |
/// |          |                                                     | becomes ready.                             |
/// |          | Return the Future from the continuation.            | The continuation returns the Future object.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Verify using assertion, that the value retrieved    | Expect call should match the set value (42)|
/// |          | from the Future matches the expected value (42).    | indicating that the value is retrieved from|
/// |          |                                                     | the Future.                                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  5       | If there was an error while executing the           | If the continuation encounters an error,   |
/// |          | continuation, the test case will fail.              | the test case fails, and an error message  |
/// |          |                                                     | is logged.                                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(FutureConcurrency, then_RunTestCallbackReturnsFuture) {
    for (size_t i = 0; i < iterations_; i++) {
        db_ << "Iteration " << i << ":\n";
        RunTestCallbackReturnsFuture();
    }
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of ``AllocatorAwareFunction`` type when it is assigned a valid Callable function.
///
/// *Methods under Test:*
///
/// ``ara::core::internal::AllocatorAwareFunction::StoreFunction(Callable&& callable, const Alloc& alloc)``
///
/// ``ara::core::internal::AllocatorAwareFunction::operator()(Args... args) const``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST(AllocatorAwareFunction, Assignment_AlreadyInitialized_NewCallable)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of AllocatorAwareFunction,       | The callable is assigned successfully      |
/// |          | assign a callable to the Function                   | to AllocatorAwareFunction.                 |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Call the AllocatorAwareFunction                     | The Callable is executed successfully.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(AllocatorAwareFunction, Assignment_AlreadyInitialized_NewCallable) {
    ara::core::internal::AllocatorAwareFunction<int()> func;

    std::allocator<int> alloc{};
    auto f1 = []() { return 1; };
    func.StoreFunction(std::move(f1), alloc);

    EXPECT_EQ(func(), 1);
}

/// @page FutureUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``Abort()`` is invoked when an instance of ``AllocatorAwareFunction`` is called before being assigned a Callable.
///
/// *Methods under Test:*
///
/// ``ara::core::internal::AllocatorAwareFunction::StoreFunction(Callable&& callable, const Alloc& alloc)``
///
/// ``ara::core::internal::AllocatorAwareFunction::operator()(Args... args) const``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_future_ut::TEST(AllocatorAwareFunction, Call_UninitializedFunction_Aborts)
///   :project: ara-core
///
/// *Test Strategy:* This is a Fault Injection & Interface based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create an instance of AllocatorAwareFunction with   | ara::core::Abort() is called.              |
/// |          | no assigned callable, and then invoke it.           |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(AllocatorAwareFunction, Call_UninitializedFunction_Aborts) {
    signal(SIGABRT, &abort_handler);
    ara::core::internal::AllocatorAwareFunction<int()> func;

    EXPECT_DEATH(func(),
        "\\[core-types\\]\\[internal::AllocatorAwareFunction\\]\\[FATAL\\] operator\\(\\) - continuation was invoked before being initialized");
}

} // namespace core_future_ut
