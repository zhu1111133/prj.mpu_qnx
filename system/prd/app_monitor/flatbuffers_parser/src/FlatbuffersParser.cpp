#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <unistd.h>

#include <glob.h>
#include <regex>

#include <cstring>

#include "log/Log.hpp"

#include "FlatbuffersParser.hpp"

namespace prd
{
namespace fbs
{
static const std::string config_file_glob_pattern = std::string("prd_*_flatcfg[.]bin");

void FlatbuffersParser::get_config_files(std::vector<std::string> &file_list) const
{
    std::string glob_pattern(dir_);
    glob_pattern += "/";
    glob_pattern += config_file_glob_pattern;

    // Get all files matching the pattern (path/filepattern)
    glob_t glob_result;
    const int32_t glob_ret = glob(glob_pattern.data(), GLOB_TILDE, nullptr, &glob_result);
    if (glob_ret == 0) {
        for (size_t i = 0U; i < glob_result.gl_pathc; ++i)
        {
            // check that the path points to a regular file (rather than e.g. a directory)
            struct stat path_stat;
            const int32_t stat_result = stat(glob_result.gl_pathv[i], &path_stat);
            if (stat_result != 0 || !S_ISREG(path_stat.st_mode))
            {
                continue;
            }

            file_list.push_back(std::string(glob_result.gl_pathv[i]));
        }
        globfree(&glob_result);
    } else if (glob_ret == GLOB_NOMATCH) {
        // glob failed but don't return error, return empty vector
        PRD_Log(Severity::ERROR, "GLOB_NOMATCH");
        return;
    } else {
        // glob failed
        PRD_Log(Severity::ERROR, "GLOB_ERROR");
        return;
    }

    std::string regex_str = ".*/";
    regex_str += config_file_regex_module_name_;

    const std::regex base_regex(regex_str.data());

    std::smatch base_match;

    for (auto iter = file_list.begin(); iter != file_list.end(); ++iter) { /*PRQA S 4297 ++ #RB_DEVIATION_PJ-W3_qacpp_4297*/
        if (std::regex_match(iter->cbegin(), iter->cend(), base_match, base_regex)) {
            const std::string module_name = base_match[1].str();
            if (module_name.empty()) {
                iter = file_list.erase(iter);
                --iter;
            }
        } else {
            iter = file_list.erase(iter);
            --iter;
        }
    }
}

} // namespace fbs
} // namespace prd

