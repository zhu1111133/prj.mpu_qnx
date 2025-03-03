#ifndef _NODE_H_
#define _NODE_H_

#include <string>
#include <map>

#include "prd_node.hpp"

#include "tools_common.h"

enum class LaunchMode : uint8_t
{
    NORMAL,
    RECOVERY,
    TOTAL_NUM
};

#define ENUM_2_STRING(enum_value) {LaunchMode::enum_value, #enum_value}

class Node
{
public:
    std::string filename;
    std::string component;
    std::string command;
    std::string arguments;
    prd::Environment environment;

    std::string secpol_type;
    std::string user_group;
    LaunchMode mode{LaunchMode::NORMAL};

    Node(LaunchMode _mode)
        : mode(_mode) {}
    
    void reset()
    {
        filename.clear();
        component.clear();
        command.clear();
        arguments.clear();
        environment.reset();
        user_group.clear();
        secpol_type.clear();
        mode = LaunchMode::NORMAL;
    }
    static std::string get_launch_mode_helper(LaunchMode mode)
    {
        static std::map<LaunchMode, std::string> s_launch_mode_map{
            ENUM_2_STRING(NORMAL),
            ENUM_2_STRING(RECOVERY)
        };
        if (s_launch_mode_map.count(mode) > 0) {
            return s_launch_mode_map[mode];
        } else {
            return "unknown";
        }
    }    
};
#endif