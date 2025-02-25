#include <cstring>
#include <sys/types.h>
#include <csignal>

#include "log/Log.hpp"

#include "AppInfos.hpp"
#include "AppSlayHelper.hpp"

#include "get_pid/get_process_id.hpp"

extern AppInfos g_appinfo_list;

namespace prd
{

void AppSlayHelper::SlayAll()
{
    pid_t pid;
    for (auto& app_info : g_appinfo_list) {
        pid = getPidFromProcSys(app_info.process_name, false,
            [](const std::string &search_string, const std::string &process_info)
            {
                return process_info.find(search_string) != std::string::npos;
            });

        if (pid == -1) {
            PRD_Log(Severity::ERROR, "slay failed: process[%s] not found", app_info.process_name.c_str());
        } else {
            kill(pid, app_info.sig);
            PRD_Log(Severity::INFO, "slay process:%s[%d]", app_info.process_name.c_str(), pid);
        }     
    }
}

} // namespace prd