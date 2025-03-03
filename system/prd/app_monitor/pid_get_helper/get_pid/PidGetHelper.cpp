#include "get_pid/get_process_id.hpp"
#include "get_pid/PidGetHelper.hpp"

namespace prd
{
IPidCollector::ProcessResult PidGetHelper::handle_process_info(const std::string &process_info, pid_t pid)
{
    std::string stripped_process_info{process_info};
    std::string stripped_search_info{search_info_};
    if (strip_path_) {
        strip_path_in_process_name(stripped_process_info);
        strip_path_in_process_name(stripped_search_info);
    }

    if (match_(stripped_search_info, stripped_process_info)) {
        pid_ = pid;
        return ProcessResult::DONE;
    }
    return ProcessResult::CONTINUE;
}


}  // namespace prd
