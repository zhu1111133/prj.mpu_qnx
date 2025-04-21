/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2023. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */

#include <thread>
#include <csignal> /* PRQA S 5187 #RB_DEVIATION_PJ-W3_ascm_5187 */
#include <atomic>
#include "ara/runtime.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "SecManagerService.hpp"
#include "SecMLog.h"

namespace SecM_Executable {
std::atomic<bool> stopMain{false};
extern "C" {
static void signalHandler([[maybe_unused]] std::int32_t signal) {
    SecM_Executable::stopMain = true;
}
}
}  // namespace SecM_Executable

// using namespace rb::vrte;
int32_t main() {
    try {
        // Initalize adaptive AUTOSAR middleware components
        SecMLogInit();
        const ara::core::Result<void> rt{ara::core::Initialize()};
        if (rt.HasValue() == false) {
            const ara::core::ErrorCode ec{rt.Error()};
            SECM_LOG_E() << "ara::core could not be initialized. Error: "
                         << ec.Message() << "[" << ec.SupportData() << "]";
            return EXIT_FAILURE;
        }
        const std::string APP_NAME{"/SecM"};  // unique identifier
        const ara::exec::ExecutionClient exec_client;
        static_cast<void>(ara::Runtime::GetInstance(
            APP_NAME));  // This function initialises COM-Runtime
        SECM_LOG_I() << "Start Security Manager Process";
        static_cast<void>(std::signal(SIGINT, &SecM_Executable::signalHandler));
        /* PRQA S 5022 EOF #RB_DEVIATION_PJ-W3_cert_5022 */ /* PRQA S 0228
                                                               EOF
                                                               #RB_DEVIATION_PJ-W3_qacpp_0228
                                                             */
        static_cast<void>(
            std::signal(SIGTERM, &SecM_Executable::signalHandler));
        /* PRQA S 5022 EOF #RB_DEVIATION_PJ-W3_cert_5022 */ /* PRQA S 0228
                                                               EOF
                                                               #RB_DEVIATION_PJ-W3_qacpp_0228
                                                             */
        std::array<std::unique_ptr<rb::pt::interfaces::IComponentSwc>, 1>
            components;
        // Create the components and store them in the array
        ara::com::InstanceIdentifier l_instance_test("1");

        // components[0ULL] =
        //     std::unique_ptr<rb::pt::interfaces::IComponentSwc>(new
        //     rb::vrte::ComSecManagerService(l_instance_test));
        components[0ULL] = std::make_unique<rb::vrte::ComSecManagerService>(
            l_instance_test);
        for (auto &component : components) {
            if (component->Init() != 0) {
                SECM_LOG_E() << "ComSecManagerService Components could "
                                "not be initialized";
                return -1;
            }
            SECM_LOG_I() << "ComSecManagerService Components be initialized";
        }
        for (auto &component : components) {
            if (component->Run() != 0) {
                SECM_LOG_E() << "Components are not running";
                return -1;
            }
            SECM_LOG_I() << "ComSecManagerService Components running";
        }
        // Report running state of the executable as running
        const auto ret = exec_client.ReportExecutionState(
            ara::exec::ExecutionState::kRunning);
        if (ret) {
            SECM_LOG_I()
                << "[EXM] Successfully reported execution state RUNNING";
        } else {
            SECM_LOG_E() << "[EXM] Could not report execution state RUNNING";
            SECM_LOG_I() << "Error code:" << ret.Error();
        }
        SECM_LOG_I() << "SecManager Process started successfully";
        // Wait for someone to stop the executable via a SIGINT (ctrl+C)
        while (SecM_Executable::stopMain == false) {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
        SECM_LOG_I() << "Main: Stopped!";
        // Shutdown the components
        SECM_LOG_I() << "Main: Return";
        const ara::core::Result<void> rt_deinit{ara::core::Deinitialize()};
        if (rt_deinit.HasValue() == false) {
            const ara::core::ErrorCode ec{rt_deinit.Error()};
            SECM_LOG_E() << "ara::core could not be deinitialized. Error: "
                         << ec.Message() << "[" << ec.SupportData() << "]";
            return EXIT_FAILURE;
        }
    } catch (...) {
        return 1;
    }
    return 0;
}
