#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

#include <sys/stat.h>

#include <dirent.h>

#include <string>
#include <sstream>

#include <regex>
#include <algorithm>

#include "get_pid/get_process_id.hpp"
#include "get_pid/PidGetHelper.hpp"
#include "get_pid/FileOperationHelper.hpp"

#include "log/Log.hpp"

namespace prd
{

void strip_path_in_process_name(std::string &process_info)
{
    if (process_info.length() < 1) {
        return;
    }
    
    if (process_info[0] == '/') {
        size_t index = 0;
        auto pos = process_info.find(' ');
        if (pos == std::string::npos) {
            index = process_info.length();
        } else {
            index = pos;
        }
        // point to the end letter of the process name
        --index;
        pos = process_info.rfind('/', index);

        // pos won't be npos as process_info[0] == '/'
        index = pos + 1;

        process_info = process_info.substr(index);
    }
}

pid_t getPidFromProcSys(const std::string &search_info, bool strip_path, std::function<bool(const std::string&, const std::string&)> &&match)
{
    fileop::FileOperationHelper file_op_helper;
    Notificator notificator;
    PidGetHelper helper{file_op_helper, notificator, search_info, strip_path, std::move(match)};
    auto ignored = helper.collect_pids();
    static_cast<void>(ignored);
    pid_t pid = helper.get_pid();
    return pid;
}

}  // namespace prd
