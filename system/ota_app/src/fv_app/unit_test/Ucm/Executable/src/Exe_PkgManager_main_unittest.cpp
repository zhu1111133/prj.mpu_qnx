#include <atomic>
#include <csignal>
#include <thread>

#include "gtest/gtest.h"

#include "ara/runtime.h"
#include "cmdline.hpp"
#include "componentsmanager.hpp"
#include "executable.hpp"

extern int Exe_PkgManager_main(int argc, char* argv[]);
extern const bosch::bsw::Char* logComponentName();

namespace
{
void ResetStubStates()
{
	ara::core::g_stub_initialize_has_value = true;
	ara::exec::Runtime::g_stub_throw_std = false;
	ara::exec::Runtime::g_stub_throw_nonstd = false;

	bosch::bsw::swupdate::option::CmdLine::g_stub_ctor_throw_std = false;
	bosch::bsw::swupdate::option::CmdLine::g_stub_ctor_throw_nonstd = false;
	bosch::bsw::swupdate::option::CmdLine::g_stub_instance_id = "stub/instance";
	bosch::bsw::swupdate::option::CmdLine::g_stub_name = "stub-app";

	bosch::bsw::ucm::ComponentsManager::g_stub_start_throw_std = false;
	bosch::bsw::ucm::ComponentsManager::g_stub_start_throw_nonstd = false;
	bosch::bsw::ucm::Executable::stopMain = false;
}

class ExePkgManagerMainTest : public ::testing::Test
{
protected:
	void SetUp() override
	{
		ResetStubStates();
	}
};
}  // namespace

TEST_F(ExePkgManagerMainTest, ReturnsFailureWhenArgcGreaterThanMax)
{
	char arg0[] = "pkg";
	char* argv[] = {arg0, arg0, arg0, arg0, arg0, arg0, arg0, nullptr};

	EXPECT_EQ(1, Exe_PkgManager_main(7, argv));
}

TEST_F(ExePkgManagerMainTest, ReturnsFailureWhenArgvNullAndArgcGreaterThanOne)
{
	EXPECT_EQ(1, Exe_PkgManager_main(2, nullptr));
}

TEST_F(ExePkgManagerMainTest, ReturnsFailureWhenInitializeFails)
{
	ara::core::g_stub_initialize_has_value = false;
	char arg0[] = "pkg";
	char* argv[] = {arg0, nullptr};

	EXPECT_EQ(1, Exe_PkgManager_main(1, argv));
}

TEST_F(ExePkgManagerMainTest, ReturnsFailureOnStdException)
{
	ara::exec::Runtime::g_stub_throw_std = true;
	char arg0[] = "pkg";
	char* argv[] = {arg0, nullptr};

	EXPECT_EQ(1, Exe_PkgManager_main(1, argv));
}

TEST_F(ExePkgManagerMainTest, ReturnsFailureOnNonStdException)
{
	ara::exec::Runtime::g_stub_throw_nonstd = true;
	char arg0[] = "pkg";
	char* argv[] = {arg0, nullptr};

	EXPECT_EQ(1, Exe_PkgManager_main(1, argv));
}

TEST_F(ExePkgManagerMainTest, ReturnsFailureWhenComponentsStartThrowsStd)
{
	bosch::bsw::ucm::ComponentsManager::g_stub_start_throw_std = true;
	char arg0[] = "pkg";
	char* argv[] = {arg0, nullptr};

	EXPECT_EQ(1, Exe_PkgManager_main(1, argv));
}

TEST_F(ExePkgManagerMainTest, ReturnsFailureWhenCmdLineThrowsNonStd)
{
	bosch::bsw::swupdate::option::CmdLine::g_stub_ctor_throw_nonstd = true;
	char arg0[] = "pkg";
	char arg1[] = "instance";
	char* argv[] = {arg0, arg1, nullptr};

	EXPECT_EQ(1, Exe_PkgManager_main(2, argv));
}

TEST_F(ExePkgManagerMainTest, ReturnsSuccessWhenLoopConditionInitiallyFalse)
{
	bosch::bsw::ucm::Executable::stopMain = true;
	char arg0[] = "pkg";
	char* argv[] = {arg0, nullptr};

	EXPECT_EQ(0, Exe_PkgManager_main(1, argv));
}

TEST_F(ExePkgManagerMainTest, ReturnsSuccessWhenSignalStopsLoop)
{
	char arg0[] = "pkg";
	char* argv[] = {arg0, nullptr};

	std::thread signalThread([]() {
		std::this_thread::sleep_for(std::chrono::milliseconds(20));
		std::raise(SIGINT);
	});

	EXPECT_EQ(0, Exe_PkgManager_main(1, argv));
	signalThread.join();
}

TEST_F(ExePkgManagerMainTest, ReturnsExpectedComponentName)
{
	EXPECT_STREQ("Exe_PkgManager", logComponentName());
}
