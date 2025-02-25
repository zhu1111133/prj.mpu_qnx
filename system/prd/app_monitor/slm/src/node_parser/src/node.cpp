#include <sys/types.h>
#include <pwd.h>
#include <grp.h>

#include <cctype>
#include <vector>
#include <algorithm>

#include "node_parser/node.hpp"

namespace prd
{
namespace node_parser
{

void handle_user_group(const std::string &user_group, uid_t &uid, gid_t &gid)
{
    std::string user;
    std::string group;

    const auto pos = user_group.find(':');

    if (pos == std::string::npos) {
        if (not user_group.empty()) {
            user = user_group;
        }
    } else {
        // >1 means that "x:" or ":x"
        if (user_group.size() > 1) {
            user = user_group.substr(0, pos);
            group = user_group.substr(pos);
            if (group.size() > 1) {
                group = group.substr(1);
            } else {
                // reset to empty as ":"
                group.clear();
            }  
        }
    }

    if (not user.empty()) {
        struct passwd* const p_user_data = getpwnam(user.c_str());
        if (p_user_data != nullptr) {
            uid = p_user_data->pw_uid;
        }
    }

    if (not group.empty()) {
        struct group* const p_group_data = getgrnam(group.c_str());
        if (p_group_data != nullptr) {
            gid = p_group_data->gr_gid;
        }
    }
}

void split_string(const std::string &info, char delimiter, std::vector<std::string> &container)
{
    std::size_t pos = 0;
    pos = info.find_first_not_of(delimiter, pos);
    // empty string
    if (pos == std::string::npos) {
        return;
    }

    std::size_t last_pos = pos;
    pos = info.find(delimiter, last_pos);
    // only one
    if (pos == std::string::npos) {
        std::string item = info.substr(last_pos);
        container.push_back(std::move(item));
        return;
    }
            
    while (pos != std::string::npos) {
        const std::size_t num = pos - last_pos;
        std::string item = info.substr(last_pos, num);

        container.push_back(std::move(item));

        last_pos = pos + 1;
        pos = info.find_first_not_of(delimiter, last_pos);
        if (pos == std::string::npos) {
            last_pos = pos;
            break;
        }
        last_pos = pos;
        pos = info.find(delimiter, last_pos);
    }
    
    if (last_pos != std::string::npos) {
        std::string item = info.substr(last_pos);
        container.push_back(std::move(item));
    }   
}

static void strip_whitespaces(std::string &content)
{
    // strip left
    const auto iter = std::find_if_not(content.begin(), content.end(), 
        [] (char c) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        {
            if (std::isspace(c) != 0) {
                return true;
            }
            return false;
        });
    if (iter != content.end()) {
        const auto pos = static_cast<std::size_t>(iter - content.begin());
        content = content.substr(pos);
    } else {
        content.clear();
        return;
    }

    //strip right
    const auto riter = std::find_if_not(content.rbegin(), content.rend(),
        [] (char c) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        {
            if (std::isspace(c) != 0) {
                return true;
            } 
            return false;
        });
    if (riter != content.rbegin()) {
        const auto num = static_cast<std::size_t>(content.rend() - riter);
        content = content.substr(0, num);
    }
}

void split_environment(const std::string &environment, std::string &key, std::string &value)
{
    const auto pos = environment.find('=');
    if (pos != std::string::npos) {
        key = environment.substr(0, pos);
        value = environment.substr(pos+1);
    } else {
        key = environment;
        value.clear();
    }
    strip_whitespaces(key);
    strip_whitespaces(value);
}


} /* namespace node_parser */
} /* namespace prd */

