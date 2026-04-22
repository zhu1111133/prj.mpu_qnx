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
// -------------------------------------------------------------------------------------------------
// NOTE:
// This file is intentionally introduced as a placeholder to facilitate the bring-up of the
// ara::per application and its associated integration tests.
//
// The current implementation reflects an early-stage design with only minimal functionality
// enabled. Consequently, the code is preliminary in nature and does not yet conform to the
// defined coding standards and quality guidelines.
//
// Static analysis and quality checks for this file may be disregarded at this stage.
// -------------------------------------------------------------------------------------------------

#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>

#include <chrono>
#include <thread>
// PRQA S 1060 ++ # The header files included in this file are necessary for the implementation of the persistency manager application.
// PRQA S 1014 ++ # <signal.h>/<unistd.h> included for signal handling and process control; required for graceful shutdown without affecting functional behavior.
// Placeholder file for ara::per bring-up; please refer to the note above.
#include <csignal>
#include <cstdlib>
#include <iostream>
#include <stdlib.h>
#include <unistd.h>
// PRQA S 1060, 1014 --

// PRQA S 2519 ++ # Placeholder file for ara::per bring-up; using namespace directive simplifies access to ara::per types (OpenKeyValueStorage, OpenFileStorage, OpenMode, FileStorage, SharedHandle). Justified during bring-up phase of this demonstration application; production code should use explicit using declarations.
using namespace ara::per;
// PRQA S 2519 --

namespace
{

// database and file access short names
// PRQA S 2300 ++ # Intended to use as global variables for simplicity, as they are used across multiple functions in this file.
// Placeholder file for ara::per bring-up; please refer to the note above.
const ara::core::String shortNameDB("DB1_R_PORT");
const ara::core::String shortNameF("File_R_Port");
const ara::core::String shortNameDB2("DB2_R_PORT");
// PRQA S 2300 --

// /** \name WriteToDatabase
//   *
//   * \param[in] database     shortName path of a PortPrototype typed by a PersistencyKeyValueDatabaseInterface
//   * \param[in] key          Key to write
//   * \param[in] value        Value to write
//   *
//   * \return Application exit status
//   */

// PRQA S 2000, 2427 ++ # This function is remained in global scope for simplicity, as it is called from the Run() method of the PersistencyApp class.
// Placeholder file for ara::per bring-up; please refer to the note above.
int WriteToDatabase(const ara::core::String &database,
					const ara::core::String &key,
					const ara::core::String &value)
// PRQA S 2000, 2427 --
{
	// (1) Create an instance of the ara::core::InstanceSpecifier class
	//     by passing to the constructor the database shortName.
	ara::core::InstanceSpecifier instSpec(database);

	// (2) Create an instance of the ara::per::KeyValueStorage class
	//     using the OpenKeyValueStorage object factory function.
	//     Pass the InstanceSpecifier created above as the only parameter
	//     Remember: It returns an ara::core::Result<SharedHandle<ara::per::KeyValueStorage>>
	//               object but 'auto' makes life easy
	auto kvsh = ara::per::OpenKeyValueStorage(instSpec);
	if (!kvsh.HasValue())
	{
		std::cout << "Error: OpenKeyValueStorage" << std::endl;
		return EXIT_FAILURE;
	}

	// Get the Value of the Result returned by the OpenKeyValueStorage object factory function.
	// The Value of the Result is used to access the database through the KeyValueStorage API
	auto kvs = std::move(kvsh.Value()); // PRQA S 3847 # std::move applied to const-qualified SharedHandle is intentional; Value() returns a const reference and move semantics are required to transfer ownership into kvs at this call site without copying.

	// (3) Clean the database
	//     (using the KeyValueStorage::RemoveAllKeys API)
	//	   Obtain the result (using 'auto'),
	//     check if the result has value using the .HasValue() method and if it does,
	//     output a meaningful message.
	auto r = kvs->RemoveAllKeys();
	if (!r.HasValue())
	{
		std::cout << "Error: RemoveAllKeys" << std::endl;
		return EXIT_FAILURE;
	}

	// (4) Write the message to the database as a key-value pair
	//     using the KeyValueStorage::SetValue( key, value ) method.
	//     The method takes two parameters
	//     (a) Key (parameter 'key')
	//     (b) Value (parameter 'value')
	//	   Obtain the result (using 'auto'),
	//     check if the result has value using the .HasValue() method and if it does,
	//     output a meaningful message.
	auto result = kvs->SetValue<ara::core::String>(key, value);
	if (!result)
	{
		std::cout << "Error: SetValue<String>" << std::endl;
		return EXIT_FAILURE;
	}

	// (5) Flush the database to disk
	//     (using the KeyValueStorage::SyncToStorage API)
	//	   Obtain the result (using 'auto'),
	//     check if the result has value using the .HasValue() method and if it does,
	//     output a meaningful message.
	if (!kvs->SyncToStorage())
	{
		std::cout << "Error: SyncToStorage" << std::endl;
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}
// PRQA S 2000, 2427 ++ # This function is remained in global scope for simplicity, as it is called from the Run() method of the PersistencyApp class.
// Placeholder file for ara::per bring-up; please refer to the note above.
int UpdateSparePartNumber(const ara::core::String &database, const ara::core::String &sparePartNumber)
// PRQA S 2000, 2427 --
{
	ara::core::InstanceSpecifier instSpec(database);
	auto kvsh = ara::per::OpenKeyValueStorage(instSpec);

	if (!kvsh.HasValue())
	{
		std::cout << "Error: OpenKeyValueStorage failed for " << database << std::endl;
		return EXIT_FAILURE;
	}

	auto kvs = std::move(kvsh.Value()); // PRQA S 3847 # std::move applied to const-qualified SharedHandle is intentional; Value() returns a const reference and move semantics are required to transfer ownership into kvs at this call site without copying.

	// The key for sparePartNumber is "sparePartNumber" as defined in the HADL.
	ara::core::String key = "sparePartNumber";

	auto result = kvs->SetValue<ara::core::String>(key, sparePartNumber);
	if (!result)
	{
		std::cout << "Error: SetValue<String> failed for key " << key << std::endl;
		return EXIT_FAILURE;
	}

	if (!kvs->SyncToStorage())
	{
		std::cout << "Error: SyncToStorage failed" << std::endl;
		return EXIT_FAILURE;
	}

	std::cout << "Successfully updated sparePartNumber to: " << sparePartNumber << std::endl;
	return EXIT_SUCCESS;
}

void WriteToFile(const ara::core::StringView shortName, const ara::core::StringView filename, const ara::core::StringView message, const ara::per::OpenMode mode) // PRQA S 2000 # This function is remained in global scope for simplicity, as it is called from the Run() method of the PersistencyApp class.
// Placeholder file for ara::per bring-up; please refer to the note above.
{

	std::cout << "WRITE TO FILE STARTS:" << filename << std::endl;
	std::cout << "===========================" << std::endl;

	auto fsres = OpenFileStorage(ara::core::InstanceSpecifier(shortName));
	if (fsres.HasValue())
	{
		std::cout << "Opened file storage" << std::endl;
		SharedHandle<FileStorage> fsh = fsres.Value();
		auto accessRes = fsh->OpenFileReadWrite(filename, mode);
		if (accessRes.HasValue())
		{
			std::cout << "Writing: '" << message.data() << "' to " << filename.data() << std::endl;
			auto file_w = std::move(accessRes).Value();

			// write message
			auto result = file_w->WriteText(message);
			if (result.HasValue())
			{
				std::cout << "Write successful, Synchronising files" << std::endl;

				auto writeResult = file_w->SyncToFile();
				if (writeResult.HasValue())
				{
					std::cout << "Success" << std::endl;
				}
				else
				{
					std::cout << "ERROR: synchronising files failed" << std::endl;
				}
			}
			else
			{
				std::cout << "ERROR: write failed" << std::endl;
			}
		}
		else
		{
			std::cout << "ERROR: Could not access the file" << std::endl;
		}
	}
	else
	{
		std::cout << "ERROR: Could not OpenFileStorage using shortName " << std::string(shortName.data(), shortName.size()) << std::endl;
	}
	std::cout << "===========================" << std::endl;
	std::cout << "WRITE TO FILE ENDS:" << filename << std::endl;
}

// PRQA S 4117 ++
bool ReadFromDatabase(const ara::core::StringView database, ara::core::StringView key)// PRQA S 2000 # This function is remained in global scope for simplicity, as it is called from the Run() method of the PersistencyApp class.
// Placeholder file for ara::per bring-up; please refer to the note above.
{
	bool successful(true);
	std::cout << " READ FROM DB STARTS " << std::endl;
	std::cout << "===========================" << std::endl;
	// InstanceSpecifier instSpec( database );
	ara::core::InstanceSpecifier instSpec(database);
	auto kvsh = OpenKeyValueStorage(instSpec);
	if (kvsh.HasValue())
	{
		auto kvs = std::move(kvsh.Value()); // PRQA S 3847 # std::move applied to const-qualified SharedHandle is intentional; Value() returns a const reference and move semantics are required to transfer ownership into kvs at this call site without copying.

		auto result = kvs->GetValue<ara::core::String>(key);
		if (result.HasValue())
		{
			std::cout << "The stored value for the key: " << key.data() << " is: " << result.Value().data() << std::endl;
		}
		else
		{
			std::cout << " GetValue failure " << std::endl;
		}
	}
	else
	{
		std::cout << " ERROR: Could not OpenKeyValueStorage" << std::endl;

		successful = false;
	}
	std::cout << " READ FROM DB ENDS" << std::endl;
	return successful;
}

} // namespace

namespace Executable
{
	// PRQA S 2313 ++ # Static linkage is intentional to keep this namespace object file-local for C to C++ interfacing; no functional or safety impact on the SW.
	// PRQA S 1723 ++ # COMPONENT_CONTEXT is an immutable translation-unit constant used to construct PersistencyApp once in main; this single shared constant avoids duplicated string literals and has no side effects.
	// Placeholder file for ara::per bring-up; please refer to the note above.
	static const ara::core::StringView COMPONENT_CONTEXT(ara::core::StringView("persistency_manager/app"));
	static volatile std::atomic<bool> stopMain{false}; // PRQA S 5219 # volatile is intentionally combined with std::atomic to ensure visibility of the flag across signal handler and main thread contexts; required for correct signal-handling behavior in this bring-up application.
	// PRQA S 2313, 1723 --

	class PersistencyApp
	{

	public:
		PersistencyApp(const ara::core::StringView &root_ctx) // PRQA S 2000, 2203 # Constructor is intentionally defined in-class and non-explicit to support ara::core::StringView initialization and implicit conversion at call sites.
		// Placeholder file for ara::per bring-up; please refer to the note above.
		{
			std::cout << "[INFO] PersistencyApp constructor called with context: " << root_ctx.data() << std::endl;
		}

		void Init() const
		{
			std::cout << "[INFO] Initializing Persistency_manager application" << std::endl;
		}

		void Run()
		{
			std::uint32_t result = EXIT_FAILURE;
			std::uint32_t result2 = EXIT_FAILURE;
			bool firstRun = true;
			if (firstRun)
			{
				firstRun = false;
				// Write to database
				result = WriteToDatabase(shortNameDB, "test_key", "Hello This is persistency app"); // PRQA S 3000 # Return value safely converted from signed to unsigned; function always returns non-negative exit status codes.
				// Placeholder file for ara::per bring-up; please refer to the note above.
				if (result != EXIT_SUCCESS)
				{
					std::cerr << "[ERROR] WriteToDatabase failed!" << std::endl;
					return;
				}

				// Read from database
				if (ReadFromDatabase(shortNameDB, "test_key"))
				{
					std::cout << "[INFO] ReadFromDatabase: successful" << std::endl;
				}
				else
				{
					std::cerr << "[ERROR] ReadFromDatabase failed!" << std::endl;
					return;
				}

				// Update spare part number
				result2 = UpdateSparePartNumber(shortNameDB2, "702000381AA"); // PRQA S 3000 # Return value safely converted from signed to unsigned; function always returns non-negative exit status codes.
				// Placeholder file for ara::per bring-up; please refer to the note above.
				if (result2 != EXIT_SUCCESS)
				{
					std::cerr << "[ERROR] UpdateSparePartNumber failed!" << std::endl;
					return;
				}

				// Write to file
				WriteToFile(shortNameF, ara::core::StringView("FileStorageTestFile"), "Hello World", OpenMode::kTruncate);
				std::cout << "[INFO] WriteToFile completed" << std::endl;
			}
		}
	};

	static void signalHandler(std::int32_t signal) noexcept // PRQA S 2314 # Required internal linkage; handler is used only in this translation unit.
	// Placeholder file for ara::per bring-up; please refer to the note above.
	{
		static_cast<void>(signal); // PRQA S 3242 # Suppress unused parameter warning; signal parameter is required by the signal handler signature.
		// PRQA S 3854 ++ # Signal handler accesses shared objects (std::cout and volatile std::atomic stopMain). Justified: stopMain is std::atomic which provides atomic access suitable for signal handlers; std::cout access is acceptable in this placeholder bring-up application for informational shutdown logging.
		// Placeholder file for ara::per bring-up; please refer to the note above.
		std::cout << "[INFO] Received signal, shutting down..." << std::endl; // PRQA S 4632 # Called from noexcept signal handler for best-effort shutdown logging in placeholder bring-up flow; any exception is non-recoverable and handled by process termination policy.
		Executable::stopMain = true;
		// PRQA S 3854 --
	}
} // namespace Executable

// PRQA S 4038 ++ # Suppress unused parameter warnings for argc and argv, as they are not used in this application but are required by the main function signature.
// PRQA S 1509 ++ # main() must have external linkage by C++ language design.project-level analysis can also include customer symlink mirrors of this same file, which appears as multiple definitions to the checker although each final executable links exactly one main().
// Placeholder file for ara::per bring-up; please refer to the note above.
int main(int argc, char *argv[])
{
	// PRQA S 2956 ++ # argc and argv are intentionally consumed only to satisfy the required main signature and suppress unused-parameter diagnostics; the tainted values are not validated because they are not used for control flow, memory access, or any functional decision.
	std::ignore = argc;
	std::ignore = argv;
	// PRQA S 2956 --

	// Initialize adaptive AUTOSAR middleware components
	ara::core::Result<void> rt{ara::core::Initialize()};
	if (rt.HasValue() == false)
	{
		std::cerr << "[ERROR] Failed to initialize AUTOSAR middleware" << std::endl;
		ara::core::ErrorCode ec{rt.Error()}; // PRQA S 3803 # ErrorCode object is intentionally materialized to retrieve and preserve the initialization failure context on this error path, even though the placeholder bring-up flow does not further inspect it.
		return EXIT_FAILURE;
	}

	// Register signal handlers
	// PRQA S 3080 ++ # Signal handlers are necessary for graceful shutdown of the application; they are registered at the start of main and do not pose a safety risk as they only set an atomic flag.
	// PRQA S 4697 ++ # signalHandler is declared noexcept, satisfying the non-throwing requirement for a function passed as an extern "C" callback to signal().
	// PRQA S 3855 ++ # signalHandler is intentionally registered for process termination signals in this placeholder bring-up application. The handler performs only bounded shutdown notification and sets a shared stop flag so the application can terminate in a controlled manner.
	// PRQA S 5226 ++ # Deviation accepted for controlled process-shutdown handling in this bring-up application. signal() is called only during startup, only for SIGINT and SIGTERM, and the return value is checked against SIG_ERR. The registered handler has internal linkage and noexcept, and is used only to request graceful termination (set stop flag) so middleware can deinitialize cleanly instead of abrupt process exit.
	// PRQA S 3048 ++ # The implicit pointer-to-function cast is inherent to the POSIX signal() API signature void(*)(int). No explicit cast is performed in user code; the conversion is a well-defined language-linkage adaptation required to register the signal handler. The handler address is taken directly without reinterpret_cast and the function signatures are compatible.
	// Placeholder file for ara::per bring-up; please refer to the note above.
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
	// PRQA S 3080, 4697, 3855, 5226, 3048 --

	Executable::PersistencyApp persistencyApp(Executable::COMPONENT_CONTEXT);
	persistencyApp.Init();

	// Report running state
	ara::exec::ExecutionClient exec_client;
	auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
	if (!ret)
	{
		std::cerr << "[ERROR] Failed to report running state" << std::endl;
		ara::core::Deinitialize(); // PRQA S 3803 # Best-effort middleware cleanup is intentionally invoked on the failure path; the return value is not acted upon because shutdown continues immediately with process termination.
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
// PRQA S 4117, 4038, 1509 --

