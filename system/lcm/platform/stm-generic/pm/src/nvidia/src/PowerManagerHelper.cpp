#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "pm/PowerManagerHelper.hpp"
#include <unistd.h>

namespace stm
{
namespace pm
{

static const char* g_NVSlay = "/nvidia_overlay/slay";

static void
executeCommand(const char* command, const char* arg1, const char* arg2)
{
    pid_t pid = fork();

    if (pid < 0) {
        LOG_ERROR << "Execute failed: " << command;
        return;
    } else if (pid == 0) {
        std::ignore = execlp(command, command, arg1, arg2, nullptr);
        LOG_ERROR << "Execute  pid == 0 failed: " << command;
        _exit(1);
    } else {
        int32_t status = 0;
        std::ignore = waitpid(pid, &status, 0);
        if (WIFEXITED(status) != 0) { /*PRQA S 3003*/
            LOG_INFO << "Execute " << command << " successfully";
        } else {
            LOG_ERROR << "Execute child terminated abnormally";
        }
    }
}

// static
void KillHelper::kill_rb_dm()
{
    LOG_DEBUG;

    const char* arg1 = "-15";
    const char* arg2 = "rb-dm";

    executeCommand(g_NVSlay, arg1, arg2);
}

// static
void KillHelper::kill_phmd()
{
    LOG_DEBUG;

    const char* arg1 = "-9";
    const char* arg2 = "rb-phmd";

    executeCommand(g_NVSlay, arg1, arg2);
}

}  // namespace pm
}  // namespace stm
