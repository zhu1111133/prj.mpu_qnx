//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2020-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <csetjmp>
#include <csignal>
#include <iostream>
#include <thread>

#include "ara/core/abort.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

static struct sigaction g_originalHandler;
static volatile std::sig_atomic_t g_gotSigAbort;

static bool g_enteredAbortHandler;

static std::jmp_buf g_jmpbuf;

static void sigabrtHandler(int signo) {
    static_cast<void>(signo);

    g_gotSigAbort = 1;
    std::longjmp(g_jmpbuf, 1);
}

static void MyHandler() noexcept {
    g_enteredAbortHandler = true;
}

class Abort_BT : public ::testing::Test {
   protected:
    Abort_BT() : sbuf{nullptr} {
    }

    ~Abort_BT() override = default;

    // Called before each test
    void SetUp() override {
        // Save cout's buffer
        sbuf = std::cout.rdbuf();
        // Redirect cout to our stringstream buffer or any other stream
        std::cout.rdbuf(buffer.rdbuf());
    }

    // called after each test
    void TearDown() override {
        // When done redirect cout to its old self
        std::cout.rdbuf(sbuf);
        sbuf = nullptr;
    }

    std::streambuf *sbuf;
    std::stringstream buffer{};
};

TEST_F(Abort_BT, CustomAbortHandler_AbortOperation) {
    const std::string expectedLogMessage =  //
        "Explicit Abort Operation: AbortHandler Invocation";

    ara::core::AbortHandler oldHandler = ara::core::SetAbortHandler(MyHandler);
    static_cast<void>(oldHandler);

    if (setjmp(g_jmpbuf) == 0) {  // execution context is saved here
        struct sigaction act {};
        act.sa_handler = sigabrtHandler;
        sigaction(SIGABRT, &act, &g_originalHandler);

        ara::core::Abort("Final action with a returning AbortHandler");

        // never reached, unless no SIGABRT is raised/caught
        FAIL();
    }

    sigaction(SIGABRT, &g_originalHandler, nullptr);

    /// @traceid{SWS_CORE_12403}
    // ensures that ara::core::Abort output's log message to
    // process's standard error stream
    EXPECT_THAT(expectedLogMessage, testing::HasSubstr(buffer.str()));

    /// @traceid{SWS_CORE_12404}
    // ensures that custom AbortHandler is invoked
    EXPECT_TRUE(g_enteredAbortHandler);

    /// @traceid{SWS_CORE_12406}
    // ensures that SIGABRT is raised by std::abort() invocation
    EXPECT_EQ(g_gotSigAbort, 1);
}

/// @traceid{SWS_CORE_12402}
TEST_F(Abort_BT, CustomAbortHandler_AbortReturnsVoid) {
    EXPECT_TRUE((std::is_same<std::result_of_t<  //
                                  decltype (&ara::core::Abort)(const char *)>,
                              void>::value));
}
