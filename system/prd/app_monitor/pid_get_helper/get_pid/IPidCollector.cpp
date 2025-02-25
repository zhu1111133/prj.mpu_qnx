#include <string>
#include <sstream>

#include <regex>
#include <algorithm>

#include "log/Log.hpp"

#include "get_pid/get_process_id.hpp"
#include "get_pid/IPidCollector.hpp"

namespace prd
{
constexpr const char* PID_FILTER = "^[1-9][0-9]*$";
constexpr const char* PROC_DIR = "/proc/";
constexpr const char* CMDLINE_FILE = "/cmdline";

IPidCollector::IPidCollector(
    IFileOperationHelper &file_op_helper,
    IPidCollectNotificator &collect_notificator,
    int32_t max_attempt)
    : file_op_helper_{file_op_helper}
    , collect_notificator_(collect_notificator)
    , max_attempt_(max_attempt)
{

}

struct dirent* IPidCollector::readdir_helper(DIR *dir)
{
    lock_fd_operation();
    struct dirent *entry = file_op_helper_.readdir(dir);
    unlock_fd_operation();
    return entry;
}

bool IPidCollector::collect_pids()
{
    lock_fd_operation();
    DIR *dp = file_op_helper_.opendir(PROC_DIR);
    if (dp == nullptr) {
        PRD_Log(Severity::ERROR, "opendir failed");
        unlock_fd_operation();
        return false;
    }

#ifdef __QNX__
    int32_t dirflags = dircntl(dp, D_GETFLAG); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
    if (dirflags == -1) { } 
    else if (dircntl(dp, D_SETFLAG, dirflags | D_FLAG_STAT) == -1) { } /*PRQA S 3003 ++ #RB_DEVIATION_PJ-W3_qacpp_3003*/ /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
    else {}
#endif

    unlock_fd_operation();

    // get the dir name consisted of numbers
    const std::regex pid_reg(PID_FILTER);

    bool done = false;
    for (auto entry = readdir_helper(dp); entry != nullptr; entry = readdir_helper(dp)) { /*PRQA S 4295 ++ #RB_DEVIATION_PJ-W3_qacpp_4295*/
        if (not std::regex_match(&entry->d_name[0], pid_reg)) {
            continue; /*PRQA S 4600 ++ #RB_DEVIATION_PJ-W3_qacpp_4600*/
        }

        std::string process_dir(PROC_DIR);
        const auto ignored = process_dir.append(&entry->d_name[0]);
        static_cast<void>(ignored);

        struct stat sb;
        lock_fd_operation();
        const int32_t result = file_op_helper_.sync_stat(process_dir.c_str(), entry, &sb);
        if (result != 0) {
            unlock_fd_operation();
            continue; /*PRQA S 4600 ++ #RB_DEVIATION_PJ-W3_qacpp_4600*/
        }

        if ((sb.st_mode & S_IFMT) != S_IFDIR) {
            unlock_fd_operation();
            continue; /*PRQA S 4600 ++ #RB_DEVIATION_PJ-W3_qacpp_4600*/
        }

        std::string cmdline_info(std::move(process_dir));
        auto ignored1 = cmdline_info.append(CMDLINE_FILE);
        static_cast<void>(ignored1);

        int32_t fd = file_op_helper_.open(cmdline_info.c_str(), O_RDONLY); /*PRQA S 3600 ++ #RB_DEVIATION_PJ-W3_qacpp_3600*/
        if (fd == -1) {
            unlock_fd_operation();
            continue; /*PRQA S 4600 ++ #RB_DEVIATION_PJ-W3_qacpp_4600*/
        }
        char buf[PROCESS_INFO_MAX_LENGTH]{'\0'};
        const ssize_t n = file_op_helper_.read(fd, &buf[0], PROCESS_INFO_MAX_LENGTH-1);
        {
            const auto ignored = file_op_helper_.close(fd);
            static_cast<void>(ignored);
        }
        unlock_fd_operation();

        // for example, kernel process has no content in cmdline
        if (n == 0) {
            continue; /*PRQA S 4600 ++ #RB_DEVIATION_PJ-W3_qacpp_4600*/
        }

        // open successfully, but then process exit before read() called, 
        // then n will be -1 at that case
        if (n < 0) {
            continue; /*PRQA S 4600 ++ #RB_DEVIATION_PJ-W3_qacpp_4600*/
        }

        // process info length overflow, print and ignored
        if (buf[PROCESS_INFO_MAX_LENGTH-1] != '\0') {
            buf[PROCESS_INFO_MAX_LENGTH-1] = '\0';
            PRD_Log(Severity::ERROR, "process info length overflow [%s]", &buf[0]); 
            continue; /*PRQA S 4600 ++ #RB_DEVIATION_PJ-W3_qacpp_4600*/
        }

        // data get from /proc/xx/cmdline contains '\0' between arguments,
        // replace them with spaces.
        std::replace(&buf[0], &buf[n-1], '\0', ' ');

        const std::string process_info(&buf[0]);
        const pid_t pid = std::stoi(&entry->d_name[0]);
        const ProcessResult process_result = handle_process_info(process_info, pid);
        if (process_result == ProcessResult::DONE) {
            done = true;
            break;
        }
    }
    const auto ignored = file_op_helper_.closedir(dp);
    static_cast<void>(ignored);
    ++attempt_;

    if (is_first_) {
        is_first_ = false;
        // notify both subclass and notificator that the first time collect process done
        first_collect_done();
        collect_notificator_.first_collect_done();
    }

    if (done || attempt_ >= max_attempt_) {
        collect_notificator_.collect_done();
        done = true;
    }

    return done;
}

}  // namespace prd
