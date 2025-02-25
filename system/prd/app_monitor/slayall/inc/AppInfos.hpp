#ifndef INC_APP_INFO_HPP_
#define INC_APP_INFO_HPP_

#include <stdint.h>
#include <vector>
#include <string>

struct AppInfo
{
    std::string process_name;
    int32_t sig;
};

typedef std::vector<AppInfo> AppInfos;

#endif /* INC_APP_INFO_HPP_ */