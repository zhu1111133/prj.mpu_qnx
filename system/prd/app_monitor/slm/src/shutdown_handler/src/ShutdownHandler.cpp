#include "log/Log.hpp"

#include "ShutdownHandler.hpp"
namespace prd
{
namespace sh
{

void ShutdownHandler::wait_completion_notify()
{
    const auto ignored =  shutdown_exp_.wait_forever(nullptr);
    static_cast<void>(ignored);

    shutdown_exp_.deinit();
    wait_launch_process_completion();
}

void ShutdownHandler::wakeup_shutdown_wait()
{
    const bool result = shutdown_exp_.signal_onecall();
    if (not result) {
        PRD_Log(Severity::ERROR, "wakeup_shutdown_wait signal failed");
    }
}

void ShutdownHandler::wait_launch_process_completion()
{
    const auto ignored = launch_completion_exp_.wait_forever(nullptr);
    static_cast<void>(ignored);
    launch_completion_exp_.deinit();
}

void ShutdownHandler::wakeup_launch_completion()
{
    const bool result = launch_completion_exp_.signal_onecall();
    if (not result) {
        PRD_Log(Severity::ERROR, "wakeup_launch_completion signal failed");
    }
}

}  // namespace sh
}  // namespace prd
