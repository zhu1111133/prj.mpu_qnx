#include <atomic>
#include <csignal>
#include <thread>

#include "gtest/gtest.h"

#include "ara/runtime.h"
#include "cmdline.hpp"
#include "componentsmanager.hpp"
#include "executable.hpp"

extern int Exe_VpkgManager_main(int argc, char* argv[]);

namespace
{
void ResetStubStates()
{
    ara::core::g_stub_initialize_has_value = true;
    ara::exec::Runtime::g_stub_throw_std = false;
    ara::exec::Runtime::g_stub_throw_nonstd = false;

    bosch::bsw::swupdate::option::CmdLine::g_stub_ctor_throw_std = false;
    bosch::bsw::swupdate::option::CmdLine::g_stub_ctor_throw_nonstd = false;
    bosch::bsw::swupdate::option::CmdLine::g_stub_ucm_number = 1;

    bosch::bsw::ucmm::ComponentsManager::g_stub_start_throw_std = false;
    bosch::bsw::ucmm::ComponentsManager::g_stub_start_throw_nonstd = false;
    bosch::bsw::ucmm::Executable::stopMain = false;
}

class ExeVpkgManagerMainTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ResetStubStates();
    }
};
}  // namespace

TEST_F(ExeVpkgManagerMainTest, ReturnsFailureWhenArgcGreaterThanMax)
{
    char arg0[] = "vpkg";
    char* argv[] = {arg0, arg0, arg0, arg0, arg0, arg0, arg0, nullptr};

    EXPECT_EQ(1, Exe_VpkgManager_main(7, argv));
}

TEST_F(ExeVpkgManagerMainTest, ReturnsFailureWhenArgvNullAndArgcGreaterThanOne)
{
    EXPECT_EQ(1, Exe_VpkgManager_main(2, nullptr));
}

TEST_F(ExeVpkgManagerMainTest, ReturnsFailureWhenInitializeFails)
{
    ara::core::g_stub_initialize_has_value = false;
    char arg0[] = "vpkg";
    char* argv[] = {arg0, nullptr};

    EXPECT_EQ(1, Exe_VpkgManager_main(1, argv));
}

TEST_F(ExeVpkgManagerMainTest, ReturnsFailureOnStdException)
{
    ara::exec::Runtime::g_stub_throw_std = true;
    char arg0[] = "vpkg";
    char* argv[] = {arg0, nullptr};

    EXPECT_EQ(1, Exe_VpkgManager_main(1, argv));
}

TEST_F(ExeVpkgManagerMainTest, ReturnsFailureOnNonStdException)
{
    ara::exec::Runtime::g_stub_throw_nonstd = true;
    char arg0[] = "vpkg";
    char* argv[] = {arg0, nullptr};

    EXPECT_EQ(1, Exe_VpkgManager_main(1, argv));
}

TEST_F(ExeVpkgManagerMainTest, ReturnsFailureWhenComponentsStartThrowsStd)
{
    bosch::bsw::ucmm::ComponentsManager::g_stub_start_throw_std = true;
    char arg0[] = "vpkg";
    char* argv[] = {arg0, nullptr};

    EXPECT_EQ(1, Exe_VpkgManager_main(1, argv));
}

TEST_F(ExeVpkgManagerMainTest, ReturnsFailureWhenCmdLineThrowsNonStd)
{
    bosch::bsw::swupdate::option::CmdLine::g_stub_ctor_throw_nonstd = true;
    char arg0[] = "vpkg";
    char arg1[] = "2";
    char* argv[] = {arg0, arg1, nullptr};

    EXPECT_EQ(1, Exe_VpkgManager_main(2, argv));
}

TEST_F(ExeVpkgManagerMainTest, ReturnsSuccessWhenLoopConditionInitiallyFalse)
{
    bosch::bsw::ucmm::Executable::stopMain = true;
    char arg0[] = "vpkg";
    char* argv[] = {arg0, nullptr};

    EXPECT_EQ(0, Exe_VpkgManager_main(1, argv));
}

TEST_F(ExeVpkgManagerMainTest, ReturnsSuccessWhenSignalStopsLoop)
{
    char arg0[] = "vpkg";
    char* argv[] = {arg0, nullptr};

    std::thread signalThread([]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        std::raise(SIGINT);
    });

    EXPECT_EQ(0, Exe_VpkgManager_main(1, argv));
    signalThread.join();
}
