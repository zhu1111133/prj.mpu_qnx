#ifndef SYSMON_GET_PRCOCESS_ID_HPP_INCLUDED
#define SYSMON_GET_PRCOCESS_ID_HPP_INCLUDED
#include <dirent.h>

#include <string>
#include <functional>

namespace prd
{
constexpr int32_t PROCESS_INFO_MAX_LENGTH = 1024;

void strip_path_in_process_name(std::string &process_info);

pid_t getPidFromProcSys(const std::string &search_info, bool strip_path, std::function<bool(const std::string&, const std::string&)> &&match);
}  // namespace prd

#endif // SYSMON_GET_PRCOCESS_ID_HPP_INCLUDED
