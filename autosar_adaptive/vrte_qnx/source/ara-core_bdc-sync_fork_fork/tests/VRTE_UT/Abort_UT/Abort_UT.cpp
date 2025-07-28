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
#include <csetjmp>
#include <csignal>
#include <cstdlib>
#include <ctime>
#include <future>
#include <random>
#include <thread>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "ara/core/extension/mutex.h"
EXCLUDE_COVERAGE_END

#include "ara/core/abort.h"

using namespace ::testing;

namespace core_abort_ut {

/// @brief Unit/Component Tests of the Abort class implementation
///
/// @page AbortUnitComponentTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Abort_UT
///      :id: TS_UT_TS_CT_ABORT
///      :status: accepted
///      :satisfied_by: UT_CT_TESTFILE_ABORT, UT_CT_TESTFILE_ABORT_EXT
///      :tests: SWS_CORE_00051, SWS_CORE_00052, SWS_CORE_12403, SWS_CORE_12404, SWS_AUTOSAR_CORETYPES_EXT_222658, SC_ARA_CORE_ERROR_HANDLING
///      :tags: test_req_based, test_interface, test_boundary, no_test_equi_class
///
///      **Test Goal:**
///
///          Verify the logical correctness of the AbortHandler Framework implementation, including its public APIs.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///          .. doxygenpage:: AbortUnitComponentTestCases
///             :project: ara-core
///
/// @endverbatim
/// @}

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

/// @page AbortUnitComponentTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the existence of the ``AbortHandler`` type-alias and that it is the type of a custom function handler to be registered via ``SetAbortHandler()`` API.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_abort_ut::TEST_F(Abort_UT, AbortHandler_CheckTypeExistenceAndValidateHandlerAPIReturnType_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements-based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222658`.
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Use a type-trait check with std::is_same          | | The type-trait check shows equality    |
/// |          | to validate the core::AbortHandler type           | | between the operands, std::is_same     |
/// |          | against the defined test function-handler         | | returns TRUE                           |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Abort_UT, AbortHandler_CheckTypeExistenceAndValidateHandlerAPIReturnType_Success) {
    // Arrange, Act, Assert
    EXPECT_EQ(true,
              (std::is_same<ara::core::AbortHandler,  //
                            decltype(&CustomAbortHandler::SetAbortHandlerFlag)>::value));
}

/// @page AbortUnitComponentTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify that the ``SetAbortHandler()`` API returns the last registered function-handle.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_abort_ut::TEST_F(Abort_UT, SetAbortHandler_CustomHandlerIsSet)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_CORE_00051`.
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Pass nullptr as argument to the                   | | The return value of the registered     |
/// |          | SetAbortHandler() function                        | | handle from SetAbortHandler() must     |
/// |          |                                                   | | also be a nullptr.                     |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Define a custom handler function in the test      | | SetAbortHandler() returns the previous |
/// |          | fixture, and pass it to the SetAbortHandler()     | | registered handle value i.e nullptr.   |
/// |          | function                                          | |                                        |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Pass nullptr once again as argument to the        | | SetAbortHandler() returns the previous |
/// |          | SetAbortHandler() function                        | | registered handle value that is valid  |
/// |          |                                                   | | and NOT a nullptr.                     |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Increment a static counter variable inside the    | | The registered custom function should  |
/// |          | registered custom function, and invoke it using   | | be invoked, and the count variable is  |
/// |          | the handle returned by SetAbortHandler() function | | incremented by 1.                      |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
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

/// @page AbortUnitComponentTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of ``SetAbortHandler()`` API in a multithreaded context.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_abort_ut::TEST_F(Abort_UT, SetAbortHandler_SetsHandlerSuccessfully_WithMultiThreadContext)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_CORE_00051`.
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create 2 vectors of threads and function handles. | | There is exactly 1 nullptr inside the  |
/// |          | Generate a random variable "count", and call the  | | Vector container of return handles     |
/// |          | SetAbortHandler() inside the loop to register a   | | from calling the SetAbortHandler() API |
/// |          | custom function "count" times on "count" number   | | (from the initial call only)           |
/// |          | of different threads                              | |                                        |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Join all "count" number of threads, and invoke    | | The value of the counter variable at   |
/// |          | all "count" number of returned function handles.  | | the end of the test is numerically     |
/// |          | The custom function contains a null-initialized   | | equal to ("count" - 1), excluding the  |
/// |          | counter variable that increments on each call     | | nullptr value from Test Step 1.        |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Abort_UT, SetAbortHandler_SetsHandlerSuccessfully_WithMultiThreadContext) {
    // Arrange
    std::vector<std::thread> threads;
    std::vector<ara::core::AbortHandler> handlers;
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    const int min_thread_count = 2, thread_count_variance = 5;
    int num_empty_handlers = 0;
    ara::core::extension::Mutex mutex;

    // randint generates a random integer between 0 and stop value
    auto randint = [](int stop) -> int { return std::rand() % stop; };
    int num_runs = min_thread_count + randint(thread_count_variance);

    // Act
    for (int i = 0; i < num_runs; ++i) {
        threads.emplace_back([&] {
            ara::core::AbortHandler old_handler =
                ara::core::SetAbortHandler(CustomAbortHandler::IncrementHandlerEntries);

            std::lock_guard<ara::core::extension::Mutex> lock(mutex);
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

/// @page AbortUnitComponentTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify that ``Abort()`` causes a successful process termination, with or without a user-provided error string.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_abort_ut::TEST_F(Abort_UT, AbortInvocation_TerminatesCallingProcess_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface, Boundary-Value & Requirements test for :need:`SWS_CORE_00052` and :need:`SWS_CORE_12403`
///
/// +----------+---------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                         |
/// +==========+===================================================+============================================+
/// |  1       | Use the ASSERT_DEATH macro from GoogleTest to     | | The captured console print value must    |
/// |          | call the Abort() function by passing a message    | | contain the default Abort message, to    |
/// |          | string "Test Message String!" as argument.        | | which the passed "Test Message String!"  |
/// |          |                                                   | | is appended.                             |
/// +----------+---------------------------------------------------+--------------------------------------------+
/// |  2       | Use the ASSERT_DEATH macro from GoogleTest to     | | The captured console print must **ONLY** |
/// |          | call the Abort() function by passing a NULL       | | contain the default Abort message.       |
/// |          | string as argument (boundary value check)         | |                                          |
/// |          |                                                   | |                                          |
/// +----------+---------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Abort_UT, AbortInvocation_TerminatesCallingProcess_Success) {
    ASSERT_DEATH(
        {
            // Arrange
            ara::core::AbortHandler oldHandler = ara::core::SetAbortHandler(CustomAbortHandler::SetAbortHandlerFlag);
            static_cast<void>(oldHandler);

            // Act
            ara::core::Abort("Test Message String!");
        },
        "Explicit Abort Operation: Test Message String!");  // Assert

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
        "Explicit Abort Operation");  // Assert
}

/// @page AbortUnitComponentTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify that the ``Abort()`` API first invokes a registered custom handler function and then raises ``SIGABRT`` signal.
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_abort_ut::TEST_F(Abort_UT, AbortInvocation_CallsCustomHandlerAndThenTerminates_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface-based and Requirements test for :need:`SWS_CORE_00052` and :need:`SWS_CORE_12404`
///
/// +----------+---------------------------------------------------+----------------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                                 |
/// +==========+===================================================+====================================================+
/// |  1       | Define a custom handler function in the test      | | Check that SetAbortHandler() returns the         |
/// |          | fixture that sets a static boolean flag variable  | | previous registered handle value i.e nullptr.    |
/// |          | when called and pass it to the SetAbortHandler()  | |                                                  |
/// |          | API. Register a signal handler for SIGABRT        | |                                                  |
/// +----------+---------------------------------------------------+----------------------------------------------------+
/// |  2       | Call the Abort() API with a custom message string | | The captured console print contains the test     |
/// |          | "foobar"                                          | | string "foobar" appended to the default Abort    |
/// |          |                                                   | | message. The boolean flag variable must be TRUE. |
/// |          |                                                   | | The test returns successfully as SIGBART is      |
/// |          |                                                   | | trapped using the signal handler function.       |
/// +----------+---------------------------------------------------+----------------------------------------------------+
///
/// @endverbatim
/// @}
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

TEST_F(Abort_UT, AbortInvocation_CallsCustomHandlerAndThenTerminates_Success) {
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

}  // namespace core_abort_ut
