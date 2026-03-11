/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#include "persistency.h"

#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>

#include <chrono>
#include <thread>
#include <cstdlib>
#include <iostream>
#include <signal.h>

int main(int argc, char *argv[])
{
	std::ignore = argc;
	std::ignore = argv;

	// Initialize adaptive AUTOSAR middleware components
	ara::core::Result<void> rt{ara::core::Initialize()};
	if (rt.HasValue() == false)
	{
		std::cerr << "[ERROR] Failed to initialize AUTOSAR middleware" << std::endl;
		ara::core::ErrorCode ec{rt.Error()};
		return EXIT_FAILURE;
	}

	// Register signal handlers
	auto signal_ret = signal(SIGINT, &Executable::signalHandler);
	if (signal_ret == SIG_ERR)
	{
		std::cerr << "[ERROR] Failed to register SIGINT handler" << std::endl;
		return EXIT_FAILURE;
	}
	signal_ret = signal(SIGTERM, &Executable::signalHandler);
	if (signal_ret == SIG_ERR)
	{
		std::cerr << "[ERROR] Failed to register SIGINT Two handler" << std::endl;
		return EXIT_FAILURE;
	}

	Executable::PersistencyApp persistencyApp(Executable::COMPONENT_CONTEXT);
	persistencyApp.Init();

	// Report running state
	ara::exec::ExecutionClient exec_client;
	auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
	if (!ret)
	{
		std::cerr << "[ERROR] Failed to report running state" << std::endl;
		ara::core::Deinitialize();
		return EXIT_FAILURE;
	}

	// Main loop
	while (Executable::stopMain == false)
	{
		persistencyApp.Run();
		std::this_thread::sleep_for(std::chrono::seconds(200)); // Using 1 second interval for simplicity
	}

	// Cleanup
	std::cout << "[INFO] Application shutting down" << std::endl;
	auto deinit_ret = ara::core::Deinitialize();
	if (deinit_ret.HasValue() == false)
	{
		std::cerr << "[ERROR] Failed to Deinitialize" << std::endl;
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}
