#include <atomic>
#include <chrono>
// #include <csignal>
#include <iostream>
#include <thread>
#include <fstream>
#include <exception>

#include <ara/core/initialization.h>    /*PRQA S 1012 EOF*/
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>
#include <ara/runtime.h>

#include "ComVariantServer.hpp"
#include "CalibrationServer.hpp"
#include "PersistencyServer.hpp"
#include "variantIncHandler.h"



// namespace Executable
// {
// static std::atomic<bool> serverStopMain { false };
// static void serverSignalHandler(std::int32_t signal)
// {
//     // static_cast<void>(signal);
//     std::cout << "[variant_client] ["<< __FUNCTION__ << "] [" << __LINE__ <<"] " << "Recive signal: " << signal << std::endl;
//     Executable::serverStopMain = true;
// }

// static bool isMaidenInstallation()
// {
//     //check if /persist/blob exist. if not, regard as maiden installation and create the blob;
//     const std::string blob = "/persist/blob";
//     std::ifstream ifs;
//     ifs.open("/persist/blob", std::ios::in|std::ios::binary);
//     if(ifs.is_open())
//     {
//         ifs.close();
//         return false;
//     }
//     //create blob
//     std::ofstream ofs(blob);
//     if(ofs.is_open())
//     {
//         ofs.close();
//     }
//     return true;
// }
// }    // namespace Executable
// /*PRQA S 4038 EOF #RB_DEVIATION_PJ-W3_qacpp_4038*/

// int32_t main (void)  // PRQA S 1509 1510 # Safe code
// {
//     using namespace ara::exec;  /*PRQA S 2519 EOF*/
//     using namespace ara::core;
//     using namespace ara::per;
//     using namespace ara::log;
//     /*Create the Logger "myLogger" */
//     try{
//         ara::log::Logger myLogger { ara::log::CreateLogger("VAR", "PROC_EXEC_VARIANT_SERVER",
//                                                             ara::log::LogLevel::kVerbose) };
//         /* Initalize adaptive AUTOSAR middleware components */
//         /* the Persistency shall read in the manifest information and prepare the access structures to
//         all Key- Value Storages and File Storages that are defined in the manifest */
//         const ara::core::Result<void> rt { ara::core::Initialize() };
//         {
//             if (rt.HasValue() == false)
//             {
//                 const ara::core::ErrorCode ec { rt.Error() };
//                 myLogger.LogError() << "ara::core could not be initialized. Error: " << ec.Message() << "["
//                                     << ec.SupportData() << "]";
//                 return EXIT_FAILURE;
//             }

//             const std::string APP_NAME { "/Exe_Proc_VariantServer" };    // unique identifier
//             // This function initialises COM-Runtime
//             static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

//             /* PRQA S 5022 EOF #RB_DEVIATION_PJ-W3_certcppcm_5022 */  /* PRQA S 0228 EOF #RB_DEVIATION_PJ-W3_qacpp_0228 */
//             std::ignore = std::signal(SIGINT, &Executable::serverSignalHandler);
//             std::ignore = std::signal(SIGTERM, &Executable::serverSignalHandler);

//             const ExecutionClient exec_client;
//             std::ignore = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);

//             //there are 2 scenario that this will happen:
//             //1: maiden installation, in this case recoverData() will do nothing
//             //2: persist partition was formatted, in this case, will fetch important data and set to persistency
//             const bool isFirstInstall = Executable::isMaidenInstallation();

//             constexpr ara::com::MethodCallProcessingMode processingMode = ara::com::MethodCallProcessingMode::kEventSingleThread;
//             const ara::com::InstanceIdentifier instanceId_variant("17");
//             rb::vrte::ComVariantServer variantServer(instanceId_variant, processingMode);
//             if (variantServer.Init() != 0)
//             {
//                 myLogger.LogError() << "ComVariantServer could not be initialized";
//                 return -1;
//             }
//             if(isFirstInstall)
//             {
//                 variantServer.RecoverData();
//             }

//             if (variantServer.Run() != 0)
//             {
//                 myLogger.LogError() << "ComVariantServer is not running";
//                 return -1;
//             }



//             const ara::com::InstanceIdentifier instanceId_calib("18");
//             rb::vrte::CalibrationServer calibServer(instanceId_calib, processingMode);
//             if (calibServer.Init() != 0)
//             {
//                 myLogger.LogError() << "CalibrationServer could not be initialized";
//                 return -1;
//             }

//             if(isFirstInstall)
//             {
//                 calibServer.RecoverData();
//             }

//             if (calibServer.Run() != 0)
//             {
//                 myLogger.LogError() << "CalibrationServer is not running";
//                 return -1;
//             }

//             const ara::com::InstanceIdentifier instanceId_persist("19");
//             rb::vrte::PersistencyServer persistencyServer(instanceId_persist, processingMode);
//             if (persistencyServer.Init() != 0)
//             {
//                 myLogger.LogError() << "PersistencyServer could not be initialized";
//                 return -1;
//             }

//             if (persistencyServer.Run() != 0)
//             {
//                 myLogger.LogError() << "PersistencyServer is not running";
//                 return -1;
//             }

//             myLogger.LogDebug() << "hello variant_server v2.5";

//             // Shutdown the components
//             // For apps which are not started by the ExM (EcuCfg) it is not possible to report the state to
//             // ExM exec_client.ReportExecutionState(ara::exec::ExecutionState::kTerminating);

//             while (!(bool)Executable::serverStopMain)
//             {
//                 std::this_thread::sleep_for(std::chrono::milliseconds(500));
//             }

//             // // Shutdown the components
//             if (variantServer.Shutdown() != 0)
//             {
//                 myLogger.LogError() << "ComVariantServer  could not be shutdown";
//                 return -1;
//             }


//             if (calibServer.Shutdown() != 0)
//             {
//                 myLogger.LogError() << "CalibrationServer  could not be shutdown";
//                 return -1;
//             }

//             // // Shutdown the components
//             if (persistencyServer.Shutdown() != 0)
//             {
//                 myLogger.LogError() << "PersistencyServer  could not be shutdown";
//                 return -1;
//             }

//             // Shutdown the components
//             myLogger.LogInfo() << "component shutdown";
//         } // Do not delete this scope or coredump ,because "auto openResult = OpenKeyValueStorage(instSpec); " need destruct before ara::core::Deinitialize();


//         /* all File Storages are persisted, and that not persisted
//         values in all Key-Value Storages are dropped */
//         std::ignore = ara::core::Deinitialize();
//     } catch (std::exception& e) {
//         std::cout << "Exe_VariantServer Exception: " << e.what() << "\n";
//     }
//     return EXIT_SUCCESS;
// }
