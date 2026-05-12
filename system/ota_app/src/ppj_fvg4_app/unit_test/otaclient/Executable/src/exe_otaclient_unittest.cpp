#include <gtest/gtest.h>

#include <cstdint>
#include <thread>
#include <chrono>
#include <cstdlib>
#include "executable.hpp"
#include "exe_types.hpp"

namespace Executable {
extern "C" void signalHandler(std::int32_t signal) noexcept;
}

extern int Exe_OTAClient_main(int argc, char* argv[]);

namespace
{
void ResetExeStubState()
{
    g_stub_initialize_has_value = true;
    g_stub_runtime_throw_std = false;
    g_stub_runtime_throw_nonstd = false;
    g_stub_components_start_throw_std = false;
    g_stub_components_start_throw_nonstd = false;
    Executable::stopMain.store(false);
}
}  // namespace

class ExeOTAClientTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ResetExeStubState();
    }
};

TEST_F(ExeOTAClientTest, SignalHandlerSetsStopMainFlag)
{
    Executable::stopMain.store(false);

    Executable::signalHandler(2);

    EXPECT_TRUE(Executable::stopMain.load());
}

TEST_F(ExeOTAClientTest, MainReturnsFailureWhenAraInitializeFails)
{
    g_stub_initialize_has_value = false;

    char* argv[] = {const_cast<char*>("otaclient")};
    const int ret = Exe_OTAClient_main(1, argv);

    EXPECT_EQ(ret, EXIT_FAILURE);
}

TEST_F(ExeOTAClientTest, MainReturnsFailureWhenStdExceptionIsThrown)
{
    g_stub_runtime_throw_std = true;

    char* argv[] = {const_cast<char*>("otaclient")};
    const int ret = Exe_OTAClient_main(1, argv);

    EXPECT_EQ(ret, EXIT_FAILURE);
}

TEST_F(ExeOTAClientTest, MainReturnsFailureWhenNonStdExceptionIsThrown)
{
    g_stub_runtime_throw_nonstd = true;

    char* argv[] = {const_cast<char*>("otaclient")};
    const int ret = Exe_OTAClient_main(1, argv);

    EXPECT_EQ(ret, EXIT_FAILURE);
}

TEST_F(ExeOTAClientTest, MainReturnsSuccessWithPayloadArg)
{
    Executable::stopMain.store(true);
    char payload[] = "123";
    char* argv[] = {const_cast<char*>("otaclient"), payload};

    const int ret = Exe_OTAClient_main(2, argv);

    EXPECT_EQ(ret, 0);
}

TEST_F(ExeOTAClientTest, MainReturnsSuccessWhenPayloadArgIsNull)
{
    Executable::stopMain.store(true);
    char* argv[] = {const_cast<char*>("otaclient"), nullptr};

    const int ret = Exe_OTAClient_main(2, argv);

    EXPECT_EQ(ret, 0);
}

TEST_F(ExeOTAClientTest, MainExitsLoopAfterSignalFromAnotherThread)
{
    std::thread stopper([] {
        std::this_thread::sleep_for(std::chrono::milliseconds(3200));
        Executable::signalHandler(15);
    });

    char* argv[] = {const_cast<char*>("otaclient")};
    const int ret = Exe_OTAClient_main(1, argv);

    stopper.join();
    EXPECT_EQ(ret, 0);
}
