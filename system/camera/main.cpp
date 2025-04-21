#include <iostream>
#include <stdexcept>
#include <stdint.h>
#include <unistd.h>
#include <csignal>  /* PRQA S 5187 #RB_DEVIATION_PJ-W3_ascm_5187 */
#if defined (__QNX__)
#else
#include <sys/syscall.h>
#include <libdrm/drm_fourcc.h>
#endif
#include <sys/mman.h>
#include "MvcManager.hpp"
#include "logger.hpp"

#include "ara/runtime.h"
#include "ara/exec/execution_client.h"
#include "ara/core/initialization.h"
#include "ara/log/logger.h"

#include "CameraTestService.hpp"

namespace Executable
{
    static std::atomic<bool> stopMain{false};
    static void signalHandler(std::int32_t signal)
    {
        LogW << "Signal " << signal << " received";
        static_cast<void>(signal);
        Executable::stopMain = true;
    }
}

int main(int argc, char* argv[]) {
    try {
        const std::string APP_NAME{"/CameraTest"}; // unique identifier

        /* Initalize adaptive AUTOSAR middleware components */
        ara::core::Result<void> rt{ara::core::Initialize()};
        ara::log::Logger &logger{ara::log::CreateLogger("CameraTest", "Exe_CameraTest_Service", ara::log::LogLevel::kVerbose)};
        if (rt.HasValue() == false)
        {
            ara::core::ErrorCode ec{rt.Error()};
            LogE << "ara::core could not be initialized. Error: " << ec.Message() << "[" << ec.SupportData() << "]";
            return EXIT_FAILURE;
        }

        ara::exec::ExecutionClient exec_client;
        static_cast<void>(ara::Runtime::GetInstance(APP_NAME)); // This function initialises COM-Runtime

        LogE << "CameraTest start";

        std::ignore = std::signal(SIGINT, &Executable::signalHandler); /*PRQA S 5022 # RB_DEVIATION_PJ-W3_cert_5022*//*PRQA S 0228 # RB_DEVIATION_PJ-W3_qac_0228*/
        std::ignore = std::signal(SIGTERM, &Executable::signalHandler); /*PRQA S 5022 # RB_DEVIATION_PJ-W3_cert_5022*//*PRQA S 0228 # RB_DEVIATION_PJ-W3_qac_0228*/

        // Report running state of the executable as running
        auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        if (ret)
        {
            LogW << "[EXM] Successfully reported execution state RUNNING";
        }
        else
        {
            LogW << "[EXM] Could not report execution state RUNNING";
            LogW << "Error code:"<< ret.Error() << " Error message:" << ret.Error().Message();
        }

        LogW << "CameraTest process start successfully";
        option_parser sample_options(argc, argv);
#if defined (__QNX__)
        ara::com::InstanceIdentifier l_instance_test("1");
#else
        ara::com::InstanceIdentifier l_instance_test("CameraTest");
#endif
        std::unique_ptr<rb::vrte::ComCameraTestService> cameraTestService(new rb::vrte::ComCameraTestService(l_instance_test, sample_options));

        if(cameraTestService->Init())
        {
            return EXIT_FAILURE;
        }

        if(cameraTestService->Run())
        {
            return EXIT_FAILURE;
        }

        while (Executable::stopMain == false)
        {
            LogW << "CameraTest alive";
            std::this_thread::sleep_for(std::chrono::milliseconds(10000));
        }

        if(cameraTestService->Shutdown())
        {
            return EXIT_FAILURE;
        }

        ara::core::Deinitialize();
        LogW << "CameraTest exit";

    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}