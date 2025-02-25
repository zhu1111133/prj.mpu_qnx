#include <iostream>
#include <array>
#include <csignal>
#include <atomic>
#include <thread>
#include <stdlib.h>
#include <spawn.h>
#include <unistd.h>
#include <chrono>
#include <cstring>
#include <sys/types.h>
#include <sys/wait.h>

namespace Executable
{
static std::atomic<bool> stopMain{false};
static void signalHandler(std::int32_t signal)
{
    static_cast<void>(signal);
    Executable::stopMain = true;
}

static constexpr std::chrono::milliseconds g_mainLoopSleep(1000);
}    // namespace Executable

char exe_name[]     = "lcm_tester";
char *ptr_exe_name  = exe_name; 

char cmd[]          = "40";
char *ptr_cmd       = cmd; 

int32_t main(int32_t argc, char** argv)
{
    std::signal(SIGINT, &Executable::signalHandler);
    std::signal(SIGTERM, &Executable::signalHandler);
	
	if (argc > 1 && 0 == std::strncmp(argv[1], "-a", 2))
	{
		printf("Reboot whole system ,safe shutdown! \n");
		char *argv[] = {ptr_exe_name, ptr_cmd, NULL};
		int status, pid;
		const char *name = "LD_LIBRARY_PATH";
   // 设置环境变量
		if (setenv("LD_LIBRARY_PATH", "/opt/vrte/lib:/opt/app/lib/:/usr/lib:/lib:/proc/boot:/opt/vrte/usr/lib", 1) != 0) {
			perror("Failed to set LD_LIBRARY_PATH");
			return 1;
		}

		if (setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/app/etc/ecu-cfg", 1) != 0) {
			perror("Failed to set ECUCFG_ENV_VAR_ROOTFOLDER");
			return 1;
		}

		if (setenv("PROCESSIDENTIFIER", "lcm_tester", 1) != 0) {
			perror("Failed to set PROCESSIDENTIFIER");
			return 1;
		}

		status = posix_spawn(&pid, "/opt/app/lcm_tester/bin/lcm_tester", NULL, NULL, argv, environ);

		//std::cout << "pid: \n" << std::to_string(pid);

		if (waitpid(pid, &status, 0) != -1) {
			printf("Command executed successfully! \n");
			Executable::stopMain = false;
		} else {
			perror("Command executed error! \n");
		}
	}
	else if (argc > 1 && 0 == std::strncmp(argv[1], "-s", 2))
	{
		printf("Current system not support reboot SOC only! \n");
	}
	else
	{
		printf("Argument does not support,");
		printf("Shutdown or restart unsuccessfully \n");
	}
}
