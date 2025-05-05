#include <iostream>
#include <stdexcept>
#include <stdint.h>
#include <unistd.h>
#include <csignal>  /* PRQA S 5187 #RB_DEVIATION_PJ-W3_ascm_5187 */
#if defined(__QNX__)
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
#include "CCmdLineParser.h"
#include "CameraClient.h"

namespace Executable
{
    static std::atomic<bool> stopMain{false};
    static void signalHandler(std::int32_t signal)
    {
        static_cast<void>(signal);
        Executable::stopMain = true;
    }
    // namespace Executable
    static int32_t handleCmd(const cm::CCmdLineParser &parser)
    {
        cm::CameraClient t_client;
        switch(parser.m_cmd)
        {
            case cm::CCmdLineParser::DumpCameraYuv:
                return t_client.DumpCameraYuv(CAMERA_TEST_ID(parser.m_cam_id));
            case cm::CCmdLineParser::GetSerDesPinstatus:
                return t_client.GetSerDesPinstatus();
            case cm::CCmdLineParser::GetFrameLostInfo:
                return t_client.GetFrameLostInfo();
            case cm::CCmdLineParser::GetFrameRateInfo:
                return t_client.GetFrameRateInfo();
            default:
                break;
        }
        return 0;
    }

}

int main(int argc, char* argv[]) {
    try {
        const std::string APP_NAME{"/CameraServiceClientTest"};

        /* Initalize adaptive AUTOSAR middleware components */
        ara::core::Result<void> rt{ara::core::Initialize()};
        ara::log::Logger &myLogger{ara::log::CreateLogger("CameraServiceClientTest", "Exe_CameraTest_Service", ara::log::LogLevel::kVerbose)};
        if (rt.HasValue() == false)
        {
            ara::core::ErrorCode ec{rt.Error()};
            LogE << "ara::core could not be initialized. Error: " << ec.Message() << "[" << ec.SupportData() << "]";
            return EXIT_FAILURE;
        }

        static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

        std::ignore = std::signal(SIGINT, &Executable::signalHandler); /*PRQA S 5022 # RB_DEVIATION_PJ-W3_cert_5022*//*PRQA S 0228 # RB_DEVIATION_PJ-W3_qac_0228*/
        std::ignore = std::signal(SIGTERM, &Executable::signalHandler); /*PRQA S 5022 # RB_DEVIATION_PJ-W3_cert_5022*//*PRQA S 0228 # RB_DEVIATION_PJ-W3_qac_0228*/

        ara::exec::ExecutionClient exec_client;
        std::ignore = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        cm::CCmdLineParser parser;
        std::ignore = parser.Parse(argc, argv);

        std::ignore = Executable::handleCmd(parser);


        std::ignore = ara::core::Deinitialize();
    }catch (...) {
        std::cout << "catch the exception in the main of CameraClient" << std::endl;
    }
    return EXIT_SUCCESS;
}