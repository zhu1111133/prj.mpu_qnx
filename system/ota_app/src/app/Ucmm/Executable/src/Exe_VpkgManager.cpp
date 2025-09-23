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

/// @file         src/app/Ucmm/main.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       
/// @version
/// @remarks
#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>

#include <algorithm>
#include <chrono>
#include <iostream>
#include <thread>
#include <csignal>
#include <unistd.h>

int main(int argc, char *argv[])
{
	int result = EXIT_FAILURE;
	int result2= EXIT_FAILURE;

	if ( ara::core::Initialize() )
{
		ara::exec::ExecutionClient exeClient;

		// Inform Execution Management that application is now running
		auto reportState = exeClient.ReportExecutionState( ara::exec::ExecutionState::kRunning );

		while (1)
		{
			printf("[Exe_VpkgManager]: Process is running...\n");
			sleep(5); // Prints status every 5 seconds
		}

		if ( !ara::core::Deinitialize() )
		{
			result = EXIT_FAILURE;
		}
	}

	return( result );
}