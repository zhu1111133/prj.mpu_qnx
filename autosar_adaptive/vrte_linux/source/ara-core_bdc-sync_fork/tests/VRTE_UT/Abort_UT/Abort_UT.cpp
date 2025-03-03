//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <csetjmp>
#include <csignal>
#include <cstdlib>
#include <ctime>
#include <future>
#include <mutex>
#include <random>
#include <thread>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/abort.h"

using namespace ::testing;

/// @brief Unit Test of class Abort
///
/// @defgroup Abort_Unit_Test Abort Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Abort_UT
///     :id: TS_UNIT_ABORT
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_ABORT, UT_TESTFILE_ABORT_EXT
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222658, SWS_CORE_00051, SWS_CORE_00053, SWS_CORE_00052, SC_ARA_CORE_AbortHandler, PUB_CORE_ABNORMAL_PROCESS_TERMINATION_INTERFACE
///
///     **Test Scope**
///
///     | Abnormal process termination APIs are tested.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Test Result Overview**
///
///     | All tests must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: Abort_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

class CustomAbortHandler {
   public:
    static void SetAbortHandlerFlag() {
        abort_called = true;
    }

    static void IncrementHandlerEntries() {
        num_entries++;
    }

    static bool abort_called;
    static int num_entries;
};
bool CustomAbortHandler::abort_called = false;
int CustomAbortHandler::num_entries = 0;

class Abort_UT : public Test {
   public:
    void SetUp() override {
        CustomAbortHandler::abort_called = false;
        CustomAbortHandler::num_entries = 0;
    }
};

/// @addtogroup Abort_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the handler type which set using SetAbortHandler().
///
/// @endverbatim

TEST_F(Abort_UT, AbortHandler_CheckHandlerType) {
    // Arrange, Act, Assert
    EXPECT_EQ(true,
              (std::is_same<ara::core::AbortHandler,  //
                            decltype(&CustomAbortHandler::SetAbortHandlerFlag)>::value));
}

/// @addtogroup Abort_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if SetAbortHandler() returns the previously installed handler.
///
/// @endverbatim

TEST_F(Abort_UT, SetAbortHandler_CustomHandlerIsSet) {
    // By setting nullptr, the implementation may restore the default handler
    // Arrange
    ara::core::AbortHandler default_handler = ara::core::SetAbortHandler(nullptr);
    EXPECT_TRUE(default_handler == nullptr);
    EXPECT_FALSE(CustomAbortHandler::abort_called);

    // Act
    ara::core::AbortHandler old_handler = ara::core::SetAbortHandler(CustomAbortHandler::SetAbortHandlerFlag);
    EXPECT_TRUE(old_handler == nullptr);
    EXPECT_FALSE(CustomAbortHandler::abort_called);

    // here the default handler is returned which is Myhandler
    ara::core::AbortHandler previous_handler = ara::core::SetAbortHandler(nullptr);
    EXPECT_TRUE(previous_handler != nullptr);

    previous_handler();

    // Assert
    EXPECT_TRUE(CustomAbortHandler::abort_called);
}

/// @addtogroup Abort_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of SetAbortHandler() in multithread context.
///
/// @endverbatim

TEST_F(Abort_UT, SetAbortHandler_SetsHandlerSuccessfully_WithMultiThreadContext) {
    // Arrange
    std::vector<std::thread> threads;
    std::vector<ara::core::AbortHandler> handlers;
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    const int min_thread_count = 2, thread_count_variance = 5;
    int num_empty_handlers = 0;
    std::mutex mutex;

    // randint generates a random integer between 0 and stop value
    auto randint = [](int stop) -> int { return std::rand() % stop; };
    int num_runs = min_thread_count + randint(thread_count_variance);

    // Act
    for (int i = 0; i < num_runs; ++i) {
        threads.emplace_back([&] {
            ara::core::AbortHandler old_handler =
                ara::core::SetAbortHandler(CustomAbortHandler::IncrementHandlerEntries);

            std::lock_guard<std::mutex> lock(mutex);
            if (old_handler == nullptr) {
                num_empty_handlers += 1;
            } else {
                handlers.emplace_back(old_handler);
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    for (auto& handler : handlers) {
        handler();
    }

    // Assert
    // initially SetAbortHandler returns nullptr
    EXPECT_TRUE(num_empty_handlers == 1);

    // total number of entries will be less than number of SetAbortHandler() calls
    EXPECT_EQ(CustomAbortHandler::num_entries, num_runs - 1);
}

/// @addtogroup Abort_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the function AbortHandlerPrototype() exists.
///
/// @endverbatim

TEST_F(Abort_UT, AbortHandlerPrototype_IsDefined) {
    EXPECT_EQ(true,
              (std::is_same<ara::core::AbortHandler,  //
                            decltype(&ara::core::AbortHandlerPrototype)>::value));
}

/// @addtogroup Abort_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the Abort() call will terminates successfully.
///
/// @endverbatim

TEST_F(Abort_UT, Abort_Dies) {
    ASSERT_DEATH(
        {
            // Arrange
            ara::core::AbortHandler oldHandler = ara::core::SetAbortHandler(CustomAbortHandler::SetAbortHandlerFlag);
            static_cast<void>(oldHandler);

            // Act
            ara::core::Abort("foo");
        },
        "Explicit Operation Abortion: foo");  // Assert

    ASSERT_DEATH(
        {
            // Arrange
            ara::core::AbortHandler oldHandler = ara::core::SetAbortHandler(CustomAbortHandler::SetAbortHandlerFlag);
            static_cast<void>(oldHandler);
            const char* msg;
            msg = nullptr;

            // Act
            ara::core::Abort(msg);
        },
        "Explicit Operation Abortion");  // Assert
}

/// @addtogroup Abort_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if ara::core::Abort() invokes custom handler and raises SIGABRT signal.
///
/// @endverbatim

static struct sigaction g_originalHandler;
static volatile std::sig_atomic_t g_gotSigAbort;
static std::jmp_buf g_jmpbuf;
static bool entered_abort_handler = false;

static void sigabrtHandler(int signo) {
    static_cast<void>(signo);

    g_gotSigAbort = 1;
    std::longjmp(g_jmpbuf, 1);
}

static void MyHandler() noexcept {
    entered_abort_handler = true;
}

TEST_F(Abort_UT, Abort_CallsCustomHandlerAndRaisesSIGABRTSignal) {
    ara::core::AbortHandler oldHandler = ara::core::SetAbortHandler(MyHandler);
    static_cast<void>(oldHandler);

    if (setjmp(g_jmpbuf) == 0) {
        struct sigaction act {};
        act.sa_handler = sigabrtHandler;
        sigaction(SIGABRT, &act, &g_originalHandler);

        ara::core::Abort("foobar");
        // never reached, unless no SIGABRT is raised/caught
        FAIL();
    }

    sigaction(SIGABRT, &g_originalHandler, nullptr);

    EXPECT_TRUE(entered_abort_handler);
    EXPECT_EQ(g_gotSigAbort, 1);
}
